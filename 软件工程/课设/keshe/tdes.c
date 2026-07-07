#define _CRT_SECURE_NO_WARNINGS

#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <ctype.h>
#include "include/tdes.h"


// ====== 辅助函数 ======
void tdes_xor_block(const uint8_t* a, const uint8_t* b, uint8_t* out, int len) {
    for (int i = 0; i < len; i++) {
        out[i] = a[i] ^ b[i];
    }
}

void tdes_print_hex(const char* label, const uint8_t* data, size_t len) {
    printf("%s: ", label);
    for (size_t i = 0; i < len; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

static void permute(const uint8_t* input, uint8_t* output, const uint8_t* table, int size) {
    memset(output, 0, size / 8);
    for (int i = 0; i < size; i++) {
        int pos = table[i] - 1;
        int byte = pos / 8;
        int bit = pos % 8;
        uint8_t val = (input[byte] >> (7 - bit)) & 0x01;
        output[i / 8] |= (val << (7 - (i % 8)));
    }
}

/* ===== 核心加密函数 ===== */
// 3DES加密块（支持2个密钥和3个密钥）
void tdes_encrypt_block(const uint8_t keys[24], const uint8_t block[DES_BLOCK_SIZE], uint8_t out[DES_BLOCK_SIZE], int key_length) {
    uint8_t temp[DES_BLOCK_SIZE];
    memcpy(temp, block, DES_BLOCK_SIZE);

    if (key_length == TDES_KEY_SIZE) {
        // 3个密钥
        des_encrypt_block(keys, temp, out);
        des_decrypt_block(keys + 8, out, temp);
        des_encrypt_block(keys + 16, temp, out);
    }
    else if (key_length == TDES_2KEY_SIZE) {
        // 2个密钥
        des_encrypt_block(keys, temp, out);
        des_decrypt_block(keys + 8, out, temp);
        des_encrypt_block(keys, temp, out);
    }
}

// 3DES解密块（支持2个密钥和3个密钥）
void tdes_decrypt_block(const uint8_t keys[24], const uint8_t block[DES_BLOCK_SIZE], uint8_t out[DES_BLOCK_SIZE], int key_length) {
    uint8_t temp[DES_BLOCK_SIZE];
    memcpy(temp, block, DES_BLOCK_SIZE);

    if (key_length == TDES_KEY_SIZE) {
        // 3个密钥
        des_decrypt_block(keys + 16, temp, out);
        des_encrypt_block(keys + 8, out, temp);
        des_decrypt_block(keys, temp, out);
    }
    else if (key_length == TDES_2KEY_SIZE) {
        // 2个密钥
        des_decrypt_block(keys, temp, out);
        des_encrypt_block(keys + 8, out, temp);
        des_decrypt_block(keys, temp, out);
    }
}
/* ===== 3DES工作模式实现 ===== */

// ECB模式加密
int tdes_ecb_encrypt(const uint8_t* keys, const uint8_t* plaintext, int plaintext_len, uint8_t* ciphertext, int key_length) {
    for (int i = 0; i < plaintext_len; i += DES_BLOCK_SIZE) {
        tdes_encrypt_block(keys, plaintext + i, ciphertext + i, key_length);
    }
    return plaintext_len;
}

// ECB模式解密
int tdes_ecb_decrypt(const uint8_t* keys, const uint8_t* ciphertext, int ciphertext_len, uint8_t* plaintext, int key_length) {
    for (int i = 0; i < ciphertext_len; i += DES_BLOCK_SIZE) {
        tdes_decrypt_block(keys, ciphertext + i, plaintext + i, key_length);
    }
    return ciphertext_len;
}

// CBC模式加密
int tdes_cbc_encrypt(const uint8_t* keys, const uint8_t* iv, const uint8_t* plaintext, int plaintext_len, uint8_t* ciphertext, int key_length) {
    uint8_t prev_block[DES_BLOCK_SIZE];
    memcpy(prev_block, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < plaintext_len; i += DES_BLOCK_SIZE) {
        uint8_t block[DES_BLOCK_SIZE];
        tdes_xor_block(plaintext + i, prev_block, block, DES_BLOCK_SIZE);
        tdes_encrypt_block(keys, block, ciphertext + i, key_length);
        memcpy(prev_block, ciphertext + i, DES_BLOCK_SIZE);
    }
    return plaintext_len;
}

// CBC模式解密
int tdes_cbc_decrypt(const uint8_t* keys, const uint8_t* iv, const uint8_t* ciphertext, int ciphertext_len, uint8_t* plaintext, int key_length) {
    uint8_t prev_block[DES_BLOCK_SIZE];
    memcpy(prev_block, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < ciphertext_len; i += DES_BLOCK_SIZE) {
        uint8_t block[DES_BLOCK_SIZE];
        tdes_decrypt_block(keys, ciphertext + i, block, key_length);
        tdes_xor_block(block, prev_block, plaintext + i, DES_BLOCK_SIZE);
        memcpy(prev_block, ciphertext + i, DES_BLOCK_SIZE);
    }
    return ciphertext_len;
}

// CFB模式加密
int tdes_cfb_encrypt(const uint8_t* keys, const uint8_t* iv, const uint8_t* plaintext, int plaintext_len, uint8_t* ciphertext, int feedback_size, int key_length) {
    uint8_t shift_register[DES_BLOCK_SIZE];
    memcpy(shift_register, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < plaintext_len; i += feedback_size / 8) {
        uint8_t encrypted[DES_BLOCK_SIZE];
        tdes_encrypt_block(keys, shift_register, encrypted, key_length);

        int bytes = (plaintext_len - i) > (feedback_size / 8) ? (feedback_size / 8) : (plaintext_len - i);
        tdes_xor_block(plaintext + i, encrypted, ciphertext + i, bytes);

        // 更新移位寄存器
        memmove(shift_register, shift_register + bytes, DES_BLOCK_SIZE - bytes);
        memcpy(shift_register + DES_BLOCK_SIZE - bytes, ciphertext + i, bytes);
    }
    return plaintext_len;
}

// CFB模式解密
int tdes_cfb_decrypt(const uint8_t* keys, const uint8_t* iv, const uint8_t* ciphertext, int ciphertext_len, uint8_t* plaintext, int feedback_size, int key_length) {
    uint8_t shift_register[DES_BLOCK_SIZE];
    memcpy(shift_register, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < ciphertext_len; i += feedback_size / 8) {
        uint8_t encrypted[DES_BLOCK_SIZE];
        tdes_encrypt_block(keys, shift_register, encrypted, key_length);

        int bytes = (ciphertext_len - i) > (feedback_size / 8) ? (feedback_size / 8) : (ciphertext_len - i);
        tdes_xor_block(ciphertext + i, encrypted, plaintext + i, bytes);

        // 更新移位寄存器
        memmove(shift_register, shift_register + bytes, DES_BLOCK_SIZE - bytes);
        memcpy(shift_register + DES_BLOCK_SIZE - bytes, ciphertext + i, bytes);
    }
    return ciphertext_len;
}

// OFB模式加密/解密
int tdes_ofb_encrypt(const uint8_t* keys, const uint8_t* iv, const uint8_t* input, int input_len, uint8_t* output, int key_length) {
    uint8_t feedback[DES_BLOCK_SIZE];
    memcpy(feedback, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < input_len; i += DES_BLOCK_SIZE) {
        uint8_t encrypted[DES_BLOCK_SIZE];
        tdes_encrypt_block(keys, feedback, encrypted, key_length);
        memcpy(feedback, encrypted, DES_BLOCK_SIZE);

        int bytes = (input_len - i) > DES_BLOCK_SIZE ? DES_BLOCK_SIZE : (input_len - i);
        tdes_xor_block(input + i, encrypted, output + i, bytes);
    }
    return input_len;
}

// CTR模式加密
int tdes_ctr_encrypt(const uint8_t* keys, const uint8_t* iv, const uint8_t* plaintext, int plaintext_len, uint8_t* ciphertext, int key_length) {
    uint8_t counter[DES_BLOCK_SIZE];
    uint8_t encrypted_counter[DES_BLOCK_SIZE];
    memcpy(counter, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < plaintext_len; i += DES_BLOCK_SIZE) {
        tdes_encrypt_block(keys, counter, encrypted_counter, key_length);

        int bytes = (plaintext_len - i) > DES_BLOCK_SIZE ? DES_BLOCK_SIZE : (plaintext_len - i);
        tdes_xor_block(plaintext + i, encrypted_counter, ciphertext + i, bytes);

        // 计数器递增
        for (int j = DES_BLOCK_SIZE - 1; j >= 0; j--) {
            if (++counter[j] != 0) break;
        }
    }
    return plaintext_len;
}

/* ===== 主加密接口 ===== */
int tdes_encrypt(const Params* params, const uint8_t* keys, const uint8_t* iv, const uint8_t* plaintext, int plaintext_len, uint8_t* ciphertext) {
    if (params->key_length != TDES_KEY_SIZE && params->key_length != TDES_2KEY_SIZE) {
        fprintf(stderr, "错误：密钥长度不匹配3DES要求\n");
        return -1;
    }

    switch (params->mode) {
    case ECB:
        return tdes_ecb_encrypt(keys, plaintext, plaintext_len, ciphertext, params->key_length);
    case CBC:
        return tdes_cbc_encrypt(keys, iv, plaintext, plaintext_len, ciphertext, params->key_length);
    case CFB:
        return tdes_cfb_encrypt(keys, iv, plaintext, plaintext_len, ciphertext, params->feedback_size, params->key_length);
    case OFB:
        return tdes_ofb_encrypt(keys, iv, plaintext, plaintext_len, ciphertext, params->key_length);
    case CTR:
        return tdes_ctr_encrypt(keys, iv, plaintext, plaintext_len, ciphertext, params->key_length);
    default:
        fprintf(stderr, "不支持的3DES模式: %d\n", params->mode);
        return -1;
    }
}

/* ===== 主解密接口 ===== */
int tdes_decrypt(const Params* params, const uint8_t* keys, const uint8_t* iv, const uint8_t* ciphertext, int ciphertext_len, uint8_t* plaintext) {
    if (params->key_length != TDES_KEY_SIZE && params->key_length != TDES_2KEY_SIZE) {
        fprintf(stderr, "错误：密钥长度不匹配3DES要求\n");
        return -1;
    }

    switch (params->mode) {
    case ECB:
        return tdes_ecb_decrypt(keys, ciphertext, ciphertext_len, plaintext, params->key_length);
    case CBC:
        return tdes_cbc_decrypt(keys, iv, ciphertext, ciphertext_len, plaintext, params->key_length);
    case CFB:
        return tdes_cfb_decrypt(keys, iv, ciphertext, ciphertext_len, plaintext, params->feedback_size, params->key_length);
    case OFB:
        return tdes_ofb_encrypt(keys, iv, ciphertext, ciphertext_len, plaintext, params->key_length);
    case CTR:
        return tdes_ctr_encrypt(keys, iv, ciphertext, ciphertext_len, plaintext, params->key_length);
    default:
        fprintf(stderr, "不支持的3DES模式: %d\n", params->mode);
        return -1;
    }
}

/* ===== 主程序 ===== */
void tdes_test() {
    char input[256];
    uint8_t keys[TDES_KEY_SIZE] = { 0 };
    uint8_t iv[DES_BLOCK_SIZE] = { 0 };
    uint8_t plaintext[256] = { 0 };
    uint8_t ciphertext[256] = { 0 };
    uint8_t decrypted[256] = { 0 };
    int plaintext_len, ciphertext_len = 0;
    CipherMode mode;
    int key_length;

    printf("\n=== 3DES加密/解密程序 ===\n");

    // 获取加密模式
    printf("\n选择加密模式:\n");
    printf("0. ECB (电子密码本模式)\n");
    printf("1. CBC (密码分组链接模式)\n");
    printf("2. CFB (密码反馈模式)\n");
    printf("3. OFB (输出反馈模式)\n");
    printf("4. CTR (计数器模式)\n");
    printf("请输入选择(0-4): ");
    fgets(input, sizeof(input), stdin);
    mode = atoi(input);

    if (mode < 0 || mode > 4) {
        printf("错误：无效的模式选择\n");
        return 1;
    }

    // 获取密钥长度
    printf("\n请输入密钥长度(16字节或24字节): ");
    fgets(input, sizeof(input), stdin);
    key_length = atoi(input);

    if (key_length != TDES_KEY_SIZE && key_length != TDES_2KEY_SIZE) {
        printf("错误：密钥长度必须是16字节或24字节\n");
        return 1;
    }

    // 获取密钥
    printf("\n请输入密钥(十六进制格式，如16字节为32个十六进制字符，24字节为48个十六进制字符): ");
    fgets(input, sizeof(input), stdin);
    if (hex_to_bytes(input, keys, key_length) != key_length) {
        printf("错误：密钥格式无效\n");
        return 1;
    }

    // 获取IV（如果需要）
    if (mode != ECB) {
        printf("\n请输入8字节IV(16个十六进制字符，如0000000000000000): ");
        fgets(input, sizeof(input), stdin);
        if (hex_to_bytes(input, iv, DES_BLOCK_SIZE) != DES_BLOCK_SIZE) {
            printf("错误：无效的IV格式或长度\n");
            return 1;
        }
    }

    // 获取明文
    printf("\n请输入明文(十六进制格式): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';
    plaintext_len = hex_to_bytes(input, plaintext, sizeof(plaintext));
    if (plaintext_len <= 0) {
        printf("错误：无效的明文格式\n");
        return 1;
    }

    // 确保长度是8的倍数（3DES要求）
    int padded_len = plaintext_len;
    if (plaintext_len % DES_BLOCK_SIZE != 0) {
        padded_len = (plaintext_len / DES_BLOCK_SIZE + 1) * DES_BLOCK_SIZE;
        uint8_t padding = padded_len - plaintext_len;
        memset(plaintext + plaintext_len, padding, padding);
    }

    // 加密
    switch (mode) {
    case ECB:
        tdes_ecb_encrypt(keys, plaintext, padded_len, ciphertext, key_length);
        break;
    case CBC:
        tdes_cbc_encrypt(keys, iv, plaintext, padded_len, ciphertext, key_length);
        break;
    case CFB:
        tdes_cfb_encrypt(keys, iv, plaintext, padded_len, ciphertext, 8, key_length);
        break;
    case OFB:
        tdes_ofb_encrypt(keys, iv, plaintext, padded_len, ciphertext, key_length);
        break;
    case CTR:
        tdes_ctr_encrypt(keys, iv, plaintext, padded_len, ciphertext, key_length);
        break;
    }

    // 解密
    switch (mode) {
    case ECB:
        tdes_ecb_decrypt(keys, ciphertext, padded_len, decrypted, key_length);
        break;
    case CBC:
        tdes_cbc_decrypt(keys, iv, ciphertext, padded_len, decrypted, key_length);
        break;
    case CFB:
        tdes_cfb_decrypt(keys, iv, ciphertext, padded_len, decrypted, 8, key_length);
        break;
    case OFB:
        tdes_ofb_encrypt(keys, iv, ciphertext, padded_len, decrypted, key_length);
        break;
    case CTR:
        tdes_ctr_encrypt(keys, iv, ciphertext, padded_len, decrypted, key_length);
        break;
    }

    // 显示结果
    printf("\n=== 结果 ===\n");
    print_hex("原始明文", plaintext, plaintext_len);
    print_hex("加密结果", ciphertext, padded_len);
    print_hex("解密结果", decrypted, plaintext_len);

    // 验证解密结果
    if (memcmp(plaintext, decrypted, plaintext_len) == 0) {
        printf("\n验证成功: 解密结果与原始明文匹配\n");
    }
    else {
        printf("\n验证失败: 解密结果与原始明文不匹配\n");
    }

}