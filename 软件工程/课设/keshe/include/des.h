#pragma once
#ifndef DES_H
#define DES_H

#include <stdint.h>
#include "verification.h"

/* ===== DES常量定义 ===== */
#define DES_BLOCK_SIZE 8  // 64-bit
#define DES_KEY_SIZE 8     // 64-bit (56-bit有效)


/* ===== DES加密/解密函数 ===== */
void des_encrypt_block(const uint8_t key[DES_KEY_SIZE],
    const uint8_t block[DES_BLOCK_SIZE],
    uint8_t out[DES_BLOCK_SIZE]);

void des_decrypt_block(const uint8_t key[DES_KEY_SIZE],
    const uint8_t block[DES_BLOCK_SIZE],
    uint8_t out[DES_BLOCK_SIZE]);

/* ===== 工作模式函数 ===== */
int des_ecb_encrypt(const uint8_t* key, const uint8_t* plaintext,
    int plaintext_len, uint8_t* ciphertext);

int des_ecb_decrypt(const uint8_t* key, const uint8_t* ciphertext,
    int ciphertext_len, uint8_t* plaintext);

int des_cbc_encrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* plaintext, int plaintext_len,
    uint8_t* ciphertext);

int des_cbc_decrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* ciphertext, int ciphertext_len,
    uint8_t* plaintext);

int des_cfb_encrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* plaintext, int plaintext_len,
    uint8_t* ciphertext, int feedback_size);

int des_cfb_decrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* ciphertext, int ciphertext_len,
    uint8_t* plaintext, int feedback_size);

int des_ofb_encrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* input, int input_len,
    uint8_t* output);

int des_ctr_encrypt(const uint8_t* key, const uint8_t* iv,
    const uint8_t* plaintext, int plaintext_len,
    uint8_t* ciphertext);

/* ===== 主加密/解密接口 ===== */
int des_encrypt(const Params* params, const uint8_t* key,
    const uint8_t* iv, const uint8_t* plaintext,
    int plaintext_len, uint8_t* ciphertext);

int des_decrypt(const Params* params, const uint8_t* key,
    const uint8_t* iv, const uint8_t* ciphertext,
    int ciphertext_len, uint8_t* plaintext);

/* ===== 辅助函数 ===== */
void des_print_hex(const char* label, const uint8_t* data, int len);
void print_subkey(const uint8_t key[8], uint8_t subkeys[16][6]);
void generate_subkeys(const uint8_t key[8], uint8_t subkeys[16][6]);
void feistel(uint8_t half_block[4], const uint8_t subkey[6], uint8_t output[4]);
void get_user_input(const char* prompt, char* buffer, int max_len);
int hex_to_bytes(const char* hex, uint8_t* bytes, int max_bytes);

#endif // DES_H