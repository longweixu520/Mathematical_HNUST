#define _CRT_SECURE_NO_WARNINGS

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <stdint.h> 
#include "include/des.h"

/* ===== DES置换表和S盒定义 ===== */
static const uint8_t IP[64] = {
    58, 50, 42, 34, 26, 18, 10, 2,
    60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,
    64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17, 9, 1,
    59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,
    63, 55, 47, 39, 31, 23, 15, 7
};

static const uint8_t IP_INV[64] = {
    40, 8, 48, 16, 56, 24, 64, 32,
    39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,
    37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,
    35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,
    33, 1, 41, 9, 49, 17, 57, 25
};

// 密钥置换表1 (PC-1)
static const uint8_t PC1[56] = {
    57, 49, 41, 33, 25, 17, 9,
    1,  58, 50, 42, 34, 26, 18,
    10, 2,  59, 51, 43, 35, 27,
    19, 11, 3,  60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
    7,  62, 54, 46, 38, 30, 22,
    14, 6,  61, 53, 45, 37, 29,
    21, 13, 5,  28, 20, 12, 4
};

// 密钥置换表2 (PC-2)
static const uint8_t PC2[48] = {
    14, 17, 11, 24, 1,  5,
    3,  28, 15, 6,  21, 10,
    23, 19, 12, 4,  26, 8,
    16, 7,  27, 20, 13, 2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

// 每轮的循环左移位数
const int LEFT_SHIFTS[16] = {
    1, 1, 2, 2, 2, 2, 2, 2,
    1, 2, 2, 2, 2, 2, 2, 1
};

// 扩展置换表 (E)
static const uint8_t E[48] = {
    32, 1,  2,  3,  4,  5,
    4,  5,  6,  7,  8,  9,
    8,  9,  10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32, 1
};

// P置换表
static const uint8_t P[32] = {
    16, 7,  20, 21,
    29, 12, 28, 17,
    1,  15, 23, 26,
    5,  18, 31, 10,
    2,  8,  24, 14,
    32, 27, 3,  9,
    19, 13, 30, 6,
    22, 11, 4,  25
};

// 8个S盒 (每个S盒是4x16的矩阵)
static const uint8_t S_BOX[8][4][16] = {
    // S1
    {
        {14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7},
        {0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8},
        {4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0},
        {15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13}
    },
    // S2
    {
        {15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10},
        {3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5},
        {0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15},
        {13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9}
    },
    // S3
    {
        {10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8},
        {13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1},
        {13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7},
        {1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12}
    },
    // S4
    {
        {7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15},
        {13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9},
        {10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4},
        {3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14}
    },
    // S5
    {
        {2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9},
        {14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6},
        {4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14},
        {11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3}
    },
    // S6
    {
        {12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11},
        {10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8},
        {9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6},
        {4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13}
    },
    // S7
    {
        {4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1},
        {13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6},
        {1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2},
        {6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12}
    },
    // S8
    {
        {13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7},
        {1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2},
        {7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8},
        {2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}
    }
};



/* ===== 辅助函数 ===== */
void des_print_hex(const char* label, const uint8_t* data, int len) {
    printf("%s: ", label);
    for (int i = 0; i < len; i++) {
        printf("%02X ", data[i]);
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

static void xor_block(const uint8_t* a, const uint8_t* b, uint8_t* out, int len) {
    for (int i = 0; i < len; i++) {
        out[i] = a[i] ^ b[i];
    }
}

// 子密钥生成
void generate_subkeys(const uint8_t key[8], uint8_t subkeys[16][6]) {
    uint8_t permuted_key[7] = { 0 };
    for (int i = 0; i < 56; i++) {
        int bit = (key[(PC1[i] - 1) / 8] >> (7 - ((PC1[i] - 1) % 8))) & 0x01;
        permuted_key[i / 8] |= bit << (7 - (i % 8));
    }

    uint32_t C = 0, D = 0;
    for (int i = 0; i < 28; i++) {
        C <<= 1;
        C |= (permuted_key[i / 8] >> (7 - (i % 8))) & 0x01;
    }
    for (int i = 28; i < 56; i++) {
        D <<= 1;
        D |= (permuted_key[i / 8] >> (7 - (i % 8))) & 0x01;
    }

    for (int round = 0; round < 16; round++) {
        int shifts = LEFT_SHIFTS[round];
        C = ((C << shifts) | (C >> (28 - shifts))) & 0x0FFFFFFF;
        D = ((D << shifts) | (D >> (28 - shifts))) & 0x0FFFFFFF;
        uint64_t CD = ((uint64_t)C << 28) | D;

        memset(subkeys[round], 0, 6);
        for (int i = 0; i < 48; i++) {
            int bit_index = PC2[i] - 1;
            int bit = (CD >> (55 - bit_index)) & 0x01;
            subkeys[round][i / 8] |= bit << (7 - (i % 8));
        }
    }
}

// 打印子密钥的函数
void print_subkey(const uint8_t key[8], uint8_t subkeys[16][6]) {

    printf("\n=== 子密钥生成 ===\n");
    generate_subkeys(key, subkeys);
    // 打印所有子密钥
    for (int i = 0; i < 16; i++) {
        printf("Round %2d：", i + 1);
        des_print_hex("子密钥", subkeys[i], 6);
    }

    printf("\n");
}


void feistel(uint8_t half_block[4], const uint8_t subkey[6], uint8_t output[4]) {
    uint8_t expanded[6] = { 0 };

    // Expansion (E 表)
    for (int i = 0; i < 48; i++) {
        int bit = (half_block[(E[i] - 1) / 8] >> (7 - ((E[i] - 1) % 8))) & 0x01;
        expanded[i / 8] |= bit << (7 - (i % 8));
    }

    // 与子密钥异或
    for (int i = 0; i < 6; i++)
        expanded[i] ^= subkey[i];

//  S盒替换（安全的位切片方法）
    uint8_t sbox_out[4] = { 0 };
    for (int i = 0; i < 8; i++) {
        uint8_t six_bits = 0;
        for (int j = 0; j < 6; j++) {
            int bit_index = i * 6 + j;
            int byte_index = bit_index / 8;
            int bit_in_byte = 7 - (bit_index % 8);
            six_bits <<= 1;
            six_bits |= (expanded[byte_index] >> bit_in_byte) & 0x01;
        }

        int row = ((six_bits & 0x20) >> 4) | (six_bits & 0x01);
        int col = (six_bits >> 1) & 0x0F;
        uint8_t val = S_BOX[i][row][col];

        if (i % 2 == 0)
            sbox_out[i / 2] = val << 4;
        else
            sbox_out[i / 2] |= val;
    }

    // P 置换
    memset(output, 0, 4);
    for (int i = 0; i < 32; i++) {
        int pos = P[i] - 1;
        int byte = pos / 8;
        int bit = pos % 8;
        uint8_t val = (sbox_out[byte] >> (7 - bit)) & 0x01;
        output[i / 8] |= val << (7 - (i % 8));
    }
}


/* ===== 核心加密函数 ===== */
void des_encrypt_block(const uint8_t key[DES_KEY_SIZE],
    const uint8_t block[DES_BLOCK_SIZE],
    uint8_t out[DES_BLOCK_SIZE]) {
    uint8_t temp[DES_BLOCK_SIZE] = { 0 };
    uint8_t subkeys[16][6] = { 0 };

    // 生成子密钥
    generate_subkeys(key, subkeys);

    // 初始置换
    permute(block, temp, IP, 64);

    // 16轮Feistel网络
    uint8_t left[4], right[4];
    memcpy(left, temp, 4);
    memcpy(right, temp + 4, 4);


    /* des_print_hex("L0", left, 4);
     des_print_hex("R0", right, 4);*/


    for (int i = 0; i < 16; i++) {
        uint8_t f_out[4] = { 0 };
        feistel(right, subkeys[i], f_out);               // f(R_i, K_i)

        uint8_t new_right[4];
        for (int j = 0; j < 4; j++)
            new_right[j] = left[j] ^ f_out[j];           // R_{i+1} = L_i ^ f_out
        // L_{i+1} = R_i
        memcpy(left, right, 4);
        memcpy(right, new_right, 4);
 
    }

    // 合并并逆初始置换：注意 DES 要把 (R16 || L16) 作为输入做 IP^-1
    uint8_t preout[DES_BLOCK_SIZE];
    memcpy(preout, right, 4);
    memcpy(preout + 4, left, 4);
    permute(preout, out, IP_INV, 64);
    //调试
    des_print_hex("最终密文", out, 8);
}

void des_decrypt_block(const uint8_t key[DES_KEY_SIZE],
    const uint8_t block[DES_BLOCK_SIZE],
    uint8_t out[DES_BLOCK_SIZE]) {
    uint8_t temp[DES_BLOCK_SIZE] = { 0 };
    uint8_t subkeys[16][6] = { 0 };

    // 生成子密钥
    generate_subkeys(key, subkeys);

    // 初始置换
    permute(block, temp, IP, 64);

    // 16轮Feistel网络（子密钥逆序使用）
    uint8_t left[4], right[4];
    memcpy(left, temp, 4);
    memcpy(right, temp + 4, 4);

    for (int i = 15; i >= 0; i--) {
        uint8_t f_out[4] = { 0 };
        feistel(right, subkeys[i], f_out);

        uint8_t new_right[4];
        for (int j = 0; j < 4; j++)
            new_right[j] = left[j] ^ f_out[j];

        memcpy(left, right, 4);
        memcpy(right, new_right, 4);

    }

    // 合并并逆初始置换
    uint8_t preout[DES_BLOCK_SIZE];
    memcpy(preout, right, 4);
    memcpy(preout + 4, left, 4);
    permute(preout, out, IP_INV, 64);
    des_print_hex("解密结果", out, 8);

}

/* ===== 工作模式实现 ===== */


int des_ctr_encrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* plaintext, int plaintext_len,
    uint8_t* ciphertext) {
    uint8_t counter[DES_BLOCK_SIZE];
    uint8_t encrypted_counter[DES_BLOCK_SIZE];
    memcpy(counter, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < plaintext_len; i += DES_BLOCK_SIZE) {
        des_encrypt_block(key, counter, encrypted_counter);

        int bytes = (plaintext_len - i) > DES_BLOCK_SIZE ? DES_BLOCK_SIZE : (plaintext_len - i);
        xor_block(&plaintext[i], encrypted_counter, &ciphertext[i], bytes);

        // 计数器递增
        for (int j = DES_BLOCK_SIZE - 1; j >= 0; j--) {
            if (++counter[j] != 0) break;
        }
    }
    return plaintext_len;
}
// ECB模式加密
int des_ecb_encrypt(const uint8_t* key, const uint8_t* plaintext,
    int plaintext_len, uint8_t* ciphertext) {
    for (int i = 0; i < plaintext_len; i += DES_BLOCK_SIZE) {
        des_encrypt_block(key, plaintext + i, ciphertext + i);
    }
    return plaintext_len;
}

// ECB模式解密
int des_ecb_decrypt(const uint8_t* key, const uint8_t* ciphertext,
    int ciphertext_len, uint8_t* plaintext) {
    for (int i = 0; i < ciphertext_len; i += DES_BLOCK_SIZE) {
        des_decrypt_block(key, ciphertext + i, plaintext + i);
    }
    return ciphertext_len;
}
// CBC模式加密
int des_cbc_encrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* plaintext, int plaintext_len,
    uint8_t* ciphertext) {
    uint8_t prev_block[DES_BLOCK_SIZE];
    memcpy(prev_block, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < plaintext_len; i += DES_BLOCK_SIZE) {
        uint8_t block[DES_BLOCK_SIZE];
        xor_block(plaintext + i, prev_block, block, DES_BLOCK_SIZE);
        des_encrypt_block(key, block, ciphertext + i);
        memcpy(prev_block, ciphertext + i, DES_BLOCK_SIZE);
    }
    return plaintext_len;
}

// CBC模式解密
int des_cbc_decrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* ciphertext, int ciphertext_len,
    uint8_t* plaintext) {
    uint8_t prev_block[DES_BLOCK_SIZE];
    memcpy(prev_block, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < ciphertext_len; i += DES_BLOCK_SIZE) {
        uint8_t block[DES_BLOCK_SIZE];
        des_decrypt_block(key, ciphertext + i, block);
        xor_block(block, prev_block, plaintext + i, DES_BLOCK_SIZE);
        memcpy(prev_block, ciphertext + i, DES_BLOCK_SIZE);
    }
    return ciphertext_len;
}
// CFB模式加密
int des_cfb_encrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* plaintext, int plaintext_len,
    uint8_t* ciphertext, int feedback_size) {
    uint8_t shift_register[DES_BLOCK_SIZE];
    memcpy(shift_register, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < plaintext_len; i += feedback_size / 8) {
        uint8_t encrypted[DES_BLOCK_SIZE];
        des_encrypt_block(key, shift_register, encrypted);

        int bytes = (plaintext_len - i) > (feedback_size / 8) ?
            (feedback_size / 8) : (plaintext_len - i);
        xor_block(plaintext + i, encrypted, ciphertext + i, bytes);

        // 更新移位寄存器
        memmove(shift_register, shift_register + bytes, DES_BLOCK_SIZE - bytes);
        memcpy(shift_register + DES_BLOCK_SIZE - bytes, ciphertext + i, bytes);
    }
    return plaintext_len;
}

// CFB模式解密
int des_cfb_decrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* ciphertext, int ciphertext_len,
    uint8_t* plaintext, int feedback_size) {
    uint8_t shift_register[DES_BLOCK_SIZE];
    memcpy(shift_register, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < ciphertext_len; i += feedback_size / 8) {
        uint8_t encrypted[DES_BLOCK_SIZE];
        des_encrypt_block(key, shift_register, encrypted);

        int bytes = (ciphertext_len - i) > (feedback_size / 8) ?
            (feedback_size / 8) : (ciphertext_len - i);
        xor_block(ciphertext + i, encrypted, plaintext + i, bytes);

        // 更新移位寄存器
        memmove(shift_register, shift_register + bytes, DES_BLOCK_SIZE - bytes);
        memcpy(shift_register + DES_BLOCK_SIZE - bytes, ciphertext + i, bytes);
    }
    return ciphertext_len;
}

// OFB模式加密/解密
int des_ofb_encrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* input, int input_len,
    uint8_t* output) {
    uint8_t feedback[DES_BLOCK_SIZE];
    memcpy(feedback, iv, DES_BLOCK_SIZE);

    for (int i = 0; i < input_len; i += DES_BLOCK_SIZE) {
        uint8_t encrypted[DES_BLOCK_SIZE];
        des_encrypt_block(key, feedback, encrypted);
        memcpy(feedback, encrypted, DES_BLOCK_SIZE);

        int bytes = (input_len - i) > DES_BLOCK_SIZE ?
            DES_BLOCK_SIZE : (input_len - i);
        xor_block(input + i, encrypted, output + i, bytes);
    }
    return input_len;
}
/* ===== 主加密接口 ===== */
int des_encrypt(const Params* params, const uint8_t* key,
    const uint8_t* iv, const uint8_t* plaintext,
    int plaintext_len, uint8_t* ciphertext) {
    if (params->key_length != KEYLEN_DES) {
        fprintf(stderr, "错误：密钥长度不匹配DES要求\n");
        return -1;
    }

    switch (params->mode) {
    case ECB:
        return des_ecb_encrypt(key, plaintext, plaintext_len, ciphertext);
    case CBC:
        return des_cbc_encrypt(key, iv, plaintext, plaintext_len, ciphertext);
    case CFB:
        return des_cfb_encrypt(key, iv, plaintext, plaintext_len,
            ciphertext, params->feedback_size);
    case OFB:
        return des_ofb_encrypt(key, iv, plaintext, plaintext_len, ciphertext);
    case CTR:
        return des_ctr_encrypt(key, iv, plaintext, plaintext_len, ciphertext);
    default:
        fprintf(stderr, "不支持的DES模式: %d\n", params->mode);
        return -1;
    }
}
/* ===== 主解密接口 ===== */
int des_decrypt(const Params* params, const uint8_t* key,
    const uint8_t* iv, const uint8_t* ciphertext,
    int ciphertext_len, uint8_t* plaintext) {
    if (params->key_length != KEYLEN_DES) {
        fprintf(stderr, "错误：密钥长度不匹配DES要求\n");
        return -1;
    }

    switch (params->mode) {
    case ECB:
        return des_ecb_decrypt(key, ciphertext, ciphertext_len, plaintext);
    case CBC:
        return des_cbc_decrypt(key, iv, ciphertext, ciphertext_len, plaintext);
    case CFB:
        return des_cfb_decrypt(key, iv, ciphertext, ciphertext_len,
            plaintext, params->feedback_size);
    case OFB:
        return des_ofb_encrypt(key, iv, ciphertext, ciphertext_len, plaintext);
    case CTR:
        return des_ctr_encrypt(key, iv, ciphertext, ciphertext_len, plaintext);
    default:
        fprintf(stderr, "不支持的DES模式: %d\n", params->mode);
        return -1;
    }
}



void get_user_input(const char* prompt, char* buffer, int max_len) {
    printf("%s", prompt);
    fgets(buffer, max_len, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // 移除换行符
}

int hex_to_bytes(const char* hex, uint8_t* bytes, int max_bytes) {
    // 移除可能存在的空格和换行符
    char cleaned[64];
    int j = 0;
    for (int i = 0; hex[i] != '\0' && j < sizeof(cleaned) - 1; i++) {
        if (isxdigit(hex[i])) {
            cleaned[j++] = tolower(hex[i]);
        }
    }
    cleaned[j] = '\0';

    // 检查长度
    if (j % 2 != 0 || j / 2 > max_bytes) {
        return -1;
    }

    // 转换
    for (int i = 0; i < j / 2; i++) {
        if (sscanf(cleaned + 2 * i, "%2hhx", &bytes[i]) != 1) {
            return -1;
        }
    }
    return j / 2;
}
