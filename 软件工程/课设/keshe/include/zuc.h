#pragma once
#ifndef ZUC_H
#define ZUC_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void zuc128_encrypt(const uint8_t* key16,
    const uint8_t* iv16,
    const uint8_t* plain,
    int len,
    uint8_t* cipher);

void zuc256_encrypt(const uint8_t* key,
    const uint8_t* iv,
    int ivLen,
    const uint8_t* plain,
    int len,
    uint8_t* cipher);

void zuc_test(void);

#ifdef __cplusplus
}
#endif

#endif /* ZUC_H */

