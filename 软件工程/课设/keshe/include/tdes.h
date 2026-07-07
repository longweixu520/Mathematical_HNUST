#pragma once
#ifndef TDES_H
#define TDES_H

#include <stdint.h>
#include "verification.h"  // 包含Params等通用定义
#include "des.h"

#define TDES_BLOCK_SIZE DES_BLOCK_SIZE
#define TDES_KEY_SIZE 24   // 3DES使用三个8字节的DES密钥
#define TDES_2KEY_SIZE 16 // 2个密钥


/* ===== 核心函数声明 ===== */
// 3DES加密单块
void tdes_encrypt_block(const uint8_t keys[TDES_KEY_SIZE],const uint8_t block[DES_BLOCK_SIZE],uint8_t out[DES_BLOCK_SIZE], int key_length);

// 3DES解密单块
void tdes_decrypt_block(const uint8_t keys[TDES_KEY_SIZE],const uint8_t block[DES_BLOCK_SIZE],uint8_t out[DES_BLOCK_SIZE], int key_length);

/* ===== 工作模式接口 ===== */
// ECB模式
int tdes_ecb_encrypt(const uint8_t* keys, const uint8_t* plaintext,int plaintext_len, uint8_t* ciphertext);
int tdes_ecb_decrypt(const uint8_t* keys, const uint8_t* ciphertext,int ciphertext_len, uint8_t* plaintext);

// CBC模式
int tdes_cbc_encrypt(const uint8_t* keys, const uint8_t* iv,const uint8_t* plaintext, int plaintext_len,uint8_t* ciphertext);
int tdes_cbc_decrypt(const uint8_t* keys, const uint8_t* iv,const uint8_t* ciphertext, int ciphertext_len,uint8_t* plaintext);

// CFB模式
int tdes_cfb_encrypt(const uint8_t* keys, const uint8_t* iv,const uint8_t* plaintext, int plaintext_len,uint8_t* ciphertext, int feedback_size);
int tdes_cfb_decrypt(const uint8_t* keys, const uint8_t* iv,const uint8_t* ciphertext, int ciphertext_len,uint8_t* plaintext, int feedback_size);

// OFB/CTR模式
int tdes_ofb_encrypt(const uint8_t* keys, const uint8_t* iv,const uint8_t* input, int input_len,uint8_t* output);
int tdes_ctr_encrypt(const uint8_t* keys, const uint8_t* iv,const uint8_t* input, int input_len,uint8_t* output);

/* ===== 主接口 ===== */
int tdes_encrypt(const Params* params, const uint8_t* keys, const uint8_t* iv,const uint8_t* plaintext, int plaintext_len, uint8_t* ciphertext);
int tdes_decrypt(const Params* params, const uint8_t* keys, const uint8_t* iv,const uint8_t* ciphertext, int ciphertext_len, uint8_t* plaintext);

#endif // TDES_H