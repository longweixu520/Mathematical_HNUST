#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <gmssl/aes.h>
#include "include/verification.h"
#include "include/para_manage.h"
#include "include/filling.h"
#include "include/format.h"
#include "include/des.h"
#include "include/tdes.h"
#include "include/sm4.h"
#include "include/zuc.h"

#define MAX_PLAINTEXT_BYTES 1024
#define MAX_CIPHERTEXT_BYTES 1024
#define MAX_KEY_BYTES 64
#define MAX_IV_BYTES 32
#define MAX_TAG_BYTES 16

typedef struct {
    uint8_t plaintext[MAX_PLAINTEXT_BYTES];
    size_t plaintext_len;
    uint8_t ciphertext[MAX_CIPHERTEXT_BYTES];
    size_t ciphertext_len;
    uint8_t key[MAX_KEY_BYTES];
    size_t key_len;
    uint8_t iv[MAX_IV_BYTES];
    size_t iv_len;
} BinaryInput;

static const PaddingScheme g_padding_candidates[] = {
    pad_PKCS7,
    pad_ANSI_X923,
    pad_ISO10126,
    pad_ISO7816,
    pad_ZEROS
};

const char* get_padding_display_name(PaddingScheme scheme) {
    switch (scheme) {
    case pad_NONE: return "无填充";
    case pad_ZEROS: return "Zero Padding";
    case pad_PKCS7: return "PKCS#7";
    case pad_ANSI_X923: return "ANSI X.923";
    case pad_ISO10126: return "ISO 10126";
    case pad_ISO7816: return "ISO/IEC 7816-4";
    default: return "未知填充";
    }
}

static size_t get_required_iv_len(const Params* param, AlgorithmType alg) {
    if (!param) return 0;
    if (alg == ALG_ZUC) {
        return 0;
    }
    if (param->mode == CTR) {
        return param->counter_length ? param->counter_length : param->iv_length;
    }
    return param->iv_length;
}

static size_t get_expected_key_len_bytes(KeyLength keylen) {
    KeyLengthInfo* info = getKeyLengthInfo(keylen);
    if (!info || info->bit_length == 0) {
        return 0;
    }
    return (size_t)(info->bit_length / 8);
}

static int prepare_input_binary(const InputData* input, BinaryInput* binary) {
    if (!input || !binary) {
        return -1;
    }
    memset(binary, 0, sizeof(BinaryInput));

    size_t len = 0;
    if (hex2bytes(input->plaintext, binary->plaintext, &len) != 0) {
        return -2;
    }
    binary->plaintext_len = len;

    if (hex2bytes(input->ciphertext, binary->ciphertext, &len) != 0) {
        return -3;
    }
    binary->ciphertext_len = len;

    if (hex2bytes(input->key, binary->key, &len) != 0) {
        return -4;
    }
    binary->key_len = len;

    if (input->iv[0] != '\0') {
        if (hex2bytes(input->iv, binary->iv, &len) != 0) {
            return -5;
        }
        binary->iv_len = len;
    }
    else {
        binary->iv_len = 0;
    }

    return 0;
}

static void store_hex_truncated(const uint8_t* src, size_t len, char* dest, size_t dest_size) {
    if (!dest || dest_size == 0) {
        return;
    }
    dest[0] = '\0';
    if (!src || len == 0) {
        return;
    }
    size_t full_chars = len * 2;
    char* tmp = (char*)malloc(full_chars + 1);
    if (!tmp) {
        return;
    }
    bytes2hex(src, len, tmp);
    if (full_chars < dest_size) {
        memcpy(dest, tmp, full_chars + 1);
    }
    else {
        size_t copy_len = dest_size - 1;
        memcpy(dest, tmp, copy_len);
        dest[copy_len] = '\0';
    }
    free(tmp);
}

static uint8_t* build_padded_buffer(const Params* param,
    PaddingScheme scheme,
    const uint8_t* plaintext,
    size_t plaintext_len,
    size_t* padded_len) {
    size_t block_size = param->blocklength ? (size_t)(param->blocklength / 8) : 0;
    if (block_size == 0 || scheme == pad_NONE) {
        uint8_t* buffer = (uint8_t*)malloc(plaintext_len);
        if (!buffer) return NULL;
        memcpy(buffer, plaintext, plaintext_len);
        *padded_len = plaintext_len;
        if (block_size > 0 && scheme == pad_NONE && (plaintext_len % block_size != 0)) {
            free(buffer);
            return NULL;
        }
        return buffer;
    }

    size_t max_len = plaintext_len + block_size;
    uint8_t* buffer = (uint8_t*)malloc(max_len);
    if (!buffer) {
        return NULL;
    }
    memcpy(buffer, plaintext, plaintext_len);

    pad_func_t pad = get_pad_function(scheme);
    int new_len = pad(buffer, plaintext_len, block_size);
    if (new_len <= 0) {
        free(buffer);
        return NULL;
    }
    *padded_len = (size_t)new_len;
    return buffer;
}

static bool encrypt_aes_block(const Params* param,
    const uint8_t* data,
    size_t data_len,
    const uint8_t* key,
    size_t key_len,
    const uint8_t* iv,
    size_t iv_len,
    uint8_t* output,
    size_t* out_len) {
    AES_KEY aes_key;
    if (aes_set_encrypt_key(&aes_key, key, (int)key_len) != 1) {
        return false;
    }

    uint8_t iv_buf[MAX_IV_BYTES] = { 0 };
    if (iv_len > 0) {
        memcpy(iv_buf, iv, iv_len);
    }

    switch (param->mode) {
    case ECB:
        if (data_len % AES_BLOCK_SIZE != 0) {
            return false;
        }
        for (size_t i = 0; i < data_len; i += AES_BLOCK_SIZE) {
            aes_encrypt(&aes_key, data + i, output + i);
        }
        *out_len = data_len;
        return true;
    case CBC:
        if (iv_len == 0) return false;
        aes_cbc_encrypt(&aes_key, iv_buf, data, data_len / AES_BLOCK_SIZE, output);
        *out_len = data_len;
        return true;
    case CTR:
        if (iv_len == 0) return false;
        aes_ctr_encrypt(&aes_key, iv_buf, data, data_len, output);
        *out_len = data_len;
        return true;
    case GCM: {
        if (iv_len == 0) return false;
        uint8_t tag[MAX_TAG_BYTES] = { 0 };
        int ret = aes_gcm_encrypt(&aes_key, iv_buf, iv_len, NULL, 0,
            data, data_len, output, MAX_TAG_BYTES, tag);
        if (ret < 0) return false;
        *out_len = (size_t)ret;
        return true;
    }
    default:
        return false;
    }
}

static bool encrypt_des_block(AlgorithmType alg,
    const Params* param,
    const uint8_t* data,
    size_t data_len,
    const uint8_t* key,
    size_t key_len,
    const uint8_t* iv,
    size_t iv_len,
    uint8_t* output,
    size_t* out_len) {
    uint8_t iv_buf[MAX_IV_BYTES] = { 0 };
    if (iv_len > 0) {
        memcpy(iv_buf, iv, iv_len);
    }
    int feedback = param->feedback_size;
    int result = -1;

    if (alg == ALG_DES) {
        switch (param->mode) {
        case ECB:
            if (data_len % DES_BLOCK_SIZE != 0) return false;
            result = des_ecb_encrypt(key, data, (int)data_len, output);
            break;
        case CBC:
            if (iv_len == 0) return false;
            result = des_cbc_encrypt(key, iv_buf, data, (int)data_len, output);
            break;
        case CFB:
            if (iv_len == 0) return false;
            result = des_cfb_encrypt(key, iv_buf, data, (int)data_len, output, feedback);
            break;
        case OFB:
            if (iv_len == 0) return false;
            result = des_ofb_encrypt(key, iv_buf, data, (int)data_len, output);
            break;
        case CTR:
            if (iv_len == 0) return false;
            result = des_ctr_encrypt(key, iv_buf, data, (int)data_len, output);
            break;
        default:
            return false;
        }
    }
    else {
        int required_key_len = (param->key_length == KEYLEN_3DES_2KEY) ? TDES_2KEY_SIZE : TDES_KEY_SIZE;
        if ((int)key_len != required_key_len) {
            return false;
        }
        switch (param->mode) {
        case ECB:
            if (data_len % DES_BLOCK_SIZE != 0) return false;
            result = tdes_ecb_encrypt(key, data, (int)data_len, output, required_key_len);
            break;
        case CBC:
            if (iv_len == 0) return false;
            result = tdes_cbc_encrypt(key, iv_buf, data, (int)data_len, output, required_key_len);
            break;
        case CFB:
            if (iv_len == 0) return false;
            result = tdes_cfb_encrypt(key, iv_buf, data, (int)data_len, output, feedback, required_key_len);
            break;
        case OFB:
            if (iv_len == 0) return false;
            result = tdes_ofb_encrypt(key, iv_buf, data, (int)data_len, output, required_key_len);
            break;
        case CTR:
            if (iv_len == 0) return false;
            result = tdes_ctr_encrypt(key, iv_buf, data, (int)data_len, output, required_key_len);
            break;
        default:
            return false;
        }
    }

    if (result < 0) {
        return false;
    }
    *out_len = (size_t)result;
    return true;
}

static bool encrypt_sm4_block(const Params* param,
    const uint8_t* data,
    size_t data_len,
    const uint8_t* key,
    const uint8_t* iv,
    size_t iv_len,
    uint8_t* output,
    size_t* out_len) {
    sm4_context ctx;
    sm4_setkey_enc(&ctx, (unsigned char*)key);

    uint8_t iv_buf[MAX_IV_BYTES] = { 0 };
    if (iv_len > 0) {
        memcpy(iv_buf, iv, iv_len);
    }

    switch (param->mode) {
    case ECB:
        sm4_crypt_ecb(&ctx, SM4_ENCRYPT, (int)data_len, (unsigned char*)data, output);
        *out_len = data_len;
        return true;
    case CBC:
        if (iv_len == 0) return false;
        sm4_crypt_cbc(&ctx, SM4_ENCRYPT, (int)data_len, iv_buf, (unsigned char*)data, output);
        *out_len = data_len;
        return true;
    case CFB:
        if (iv_len == 0) return false;
        sm4_crypt_cfb(&ctx, SM4_ENCRYPT, (int)data_len, iv_buf, (unsigned char*)data, output);
        *out_len = data_len;
        return true;
    case OFB:
        if (iv_len == 0) return false;
        sm4_crypt_ofb(&ctx, (int)data_len, iv_buf, (unsigned char*)data, output);
        *out_len = data_len;
        return true;
    case CTR:
        if (iv_len == 0) return false;
        sm4_crypt_ctr(&ctx, (int)data_len, iv_buf, (unsigned char*)data, output);
        *out_len = data_len;
        return true;
    default:
        return false;
    }
}

static bool encrypt_zuc(const Params* param,
    const uint8_t* data,
    size_t data_len,
    const uint8_t* key,
    size_t key_len,
    const uint8_t* iv,
    size_t iv_len,
    uint8_t* output,
    size_t* out_len) {
    size_t expected_key = (param->key_length == KEYLEN_AES_256) ? 32 : 16;
    if (key_len != expected_key) {
        return false;
    }

    if (expected_key == 16) {
        if (iv_len != 16) return false;
        zuc128_encrypt(key, iv, data, (int)data_len, output);
    }
    else {
        if (iv_len != 16 && iv_len != 25) return false;
        zuc256_encrypt(key, iv, (int)iv_len, data, (int)data_len, output);
    }
    *out_len = data_len;
    return true;
}

static bool encrypt_with_algorithm(AlgorithmType alg,
    const Params* param,
    const uint8_t* data,
    size_t data_len,
    const uint8_t* key,
    size_t key_len,
    const uint8_t* iv,
    size_t iv_len,
    uint8_t* output,
    size_t* out_len) {
    switch (alg) {
    case ALG_AES:
        return encrypt_aes_block(param, data, data_len, key, key_len, iv, iv_len, output, out_len);
    case ALG_DES:
    case ALG_3DES:
        return encrypt_des_block(alg, param, data, data_len, key, key_len, iv, iv_len, output, out_len);
    case ALG_SM4:
        return encrypt_sm4_block(param, data, data_len, key, iv, iv_len, output, out_len);
    case ALG_ZUC:
        return encrypt_zuc(param, data, data_len, key, key_len, iv, iv_len, output, out_len);
    default:
        return false;
    }
}

static bool verify_param(const ALGList list,
    int alg_index,
    const Params* param,
    const BinaryInput* input,
    VerifyResult* results,
    size_t max_results,
    size_t* match_count) {
    if (*match_count >= max_results) {
        return true;
    }

    size_t required_key_len = get_expected_key_len_bytes(param->key_length);
    if (required_key_len != 0 && input->key_len != required_key_len) {
        return true;
    }

    size_t required_iv_len = get_required_iv_len(param, list[alg_index].type);
    if (required_iv_len > 0 && input->iv_len != required_iv_len) {
        return true;
    }
    if (required_iv_len == 0 && input->iv_len > 0 && param->mode == ECB) {
        // ECB 不需要 IV，但如果用户提供也允许
    }

    PaddingScheme schemes[sizeof(g_padding_candidates) / sizeof(g_padding_candidates[0])];
    size_t scheme_count = 0;
    if (param->blocklength == 0 || !param->ispadding) {
        schemes[0] = pad_NONE;
        scheme_count = 1;
    }
    else {
        memcpy(schemes, g_padding_candidates, sizeof(g_padding_candidates));
        scheme_count = sizeof(g_padding_candidates) / sizeof(g_padding_candidates[0]);
    }

    for (size_t i = 0; i < scheme_count; ++i) {
        PaddingScheme scheme = schemes[i];
        size_t padded_len = 0;
        uint8_t* padded = build_padded_buffer(param, scheme, input->plaintext, input->plaintext_len, &padded_len);
        if (!padded) {
            continue;
        }

        uint8_t* ciphertext = (uint8_t*)malloc(padded_len + MAX_TAG_BYTES);
        if (!ciphertext) {
            free(padded);
            continue;
        }

        size_t generated_len = 0;
        clock_t start = clock();
        bool ok = encrypt_with_algorithm(list[alg_index].type, param, padded, padded_len,
            input->key, input->key_len, input->iv, input->iv_len,
            ciphertext, &generated_len);
        long elapsed = (long)((double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC);

        bool match = ok &&
            generated_len == input->ciphertext_len &&
            memcmp(ciphertext, input->ciphertext, generated_len) == 0;

        if (match && *match_count < max_results) {
            VerifyResult* result = &results[*match_count];
            memset(result, 0, sizeof(VerifyResult));
            result->status = 0;
            result->matched_param = *param;
            result->matched_param.padding = scheme;
            result->matched_param.ispadding = (scheme != pad_NONE);
            strncpy(result->matched_param.padding_name,
                get_padding_display_name(scheme),
                sizeof(result->matched_param.padding_name) - 1);
            store_hex_truncated(ciphertext, generated_len,
                result->gen_ciphertext, sizeof(result->gen_ciphertext));
            strncpy(result->dec_plaintext, input->plaintext,
                sizeof(result->dec_plaintext) - 1);
            result->longresponse_time = elapsed;
            (*match_count)++;
        }

        free(ciphertext);
        free(padded);

        if (*match_count >= max_results) {
            break;
        }
    }
    return true;
}

int verify_symmetric_algorithms(const ALGList list,
    AlgorithmType algType,
    const InputData* input,
    VerifyResult* results,
    size_t max_results) {
    if (!input || !results || max_results == 0) {
        return -1;
    }
    BinaryInput binary;
    int prep = prepare_input_binary(input, &binary);
    if (prep != 0) {
        return prep;
    }

    memset(results, 0, max_results * sizeof(VerifyResult));
    size_t match_count = 0;

    for (int i = 0; i < MAXSIZE; ++i) {
        if (list[i].type != algType || list[i].paramALG == NULL) {
            continue;
        }
        ParamsItem* params = list[i].paramALG;
        for (int p = 0; p < params->length; ++p) {
            verify_param(list, i, &params->params[p], &binary, results, max_results, &match_count);
            if (match_count >= max_results) {
                break;
            }
        }
    }

    return (int)match_count;
}

