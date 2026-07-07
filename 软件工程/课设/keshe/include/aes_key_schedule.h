#pragma once
#pragma once
#ifndef AES_KEY_SCHEDULE_H
#define AES_KEY_SCHEDULE_H

#include <stdint.h>

typedef struct {
    uint32_t rk[60];   /* 最多 15*4 = 60 个 32-bit 字 = 240 字节 */
    int      rounds;   /* 10,12 或 14 */
} AES_RoundKeys;

/* 由主密钥生成轮密钥 */
int AES_key_schedule(const uint8_t* key, int key_bits, AES_RoundKeys* ks);

/* 打印所有轮密钥 */
void AES_print_round_keys(const AES_RoundKeys* ks);

#endif