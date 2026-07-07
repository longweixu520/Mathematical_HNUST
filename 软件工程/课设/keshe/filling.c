// 数据格式检测与转换工具 - 使用GmSSL库
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <gmssl/base64.h>
#include <gmssl/hex.h>
#include <gmssl/rand.h>
#include "include/filling.h"
#include "include/verification.h"

#define MAX_BLOCK_SIZE 64
#define BLOCK_SIZE 16

// ========== 填充模式实现 ==========
int no_pad(uint8_t* data, size_t data_len, size_t block_size) {
    if (data_len % block_size != 0) {
        return -1;
    }
    return (int)data_len;
}

bool no_unpad(const uint8_t* data, size_t* data_len, size_t block_size) {
    return (*data_len % block_size == 0);
}

int zero_pad(uint8_t* data, size_t data_len, size_t block_size) {
    if (block_size == 0 || block_size > MAX_BLOCK_SIZE) return -1;
    size_t pad_len = block_size - (data_len % block_size);
    if (pad_len == block_size) pad_len = 0;
    memset(data + data_len, 0, pad_len);
    return (int)(data_len + pad_len);
}

bool zero_unpad(const uint8_t* data, size_t* data_len, size_t block_size) {
    if (block_size == 0 || *data_len % block_size != 0) return false;
    size_t pad_len = 0;
    while (pad_len < *data_len && data[*data_len - 1 - pad_len] == 0) {
        pad_len++;
    }
    *data_len -= pad_len;
    return true;
}

int pkcs7_pad(uint8_t* data, size_t data_len, size_t block_size) {
    if (block_size == 0 || block_size > 255) return -1;
    uint8_t pad_byte = block_size - (data_len % block_size);
    if (pad_byte == 0) pad_byte = block_size;
    memset(data + data_len, pad_byte, pad_byte);
    return (int)(data_len + pad_byte);
}

bool pkcs7_unpad(const uint8_t* data, size_t* data_len, size_t block_size) {
    if (*data_len == 0 || *data_len % block_size != 0) return false;
    uint8_t pad_byte = data[*data_len - 1];
    if (pad_byte == 0 || pad_byte > block_size) return false;
    for (size_t i = *data_len - pad_byte; i < *data_len; i++) {
        if (data[i] != pad_byte) return false;
    }
    *data_len -= pad_byte;
    return true;
}

int iso10126_pad(uint8_t* data, size_t data_len, size_t block_size) {
    if (block_size == 0 || block_size > MAX_BLOCK_SIZE) return -1;
    size_t pad_len = block_size - (data_len % block_size);
    if (pad_len == 0) pad_len = block_size;
    if (pad_len > 1) {
        if (rand_bytes(data + data_len, pad_len - 1) != 1) {
            return -1;
        }
    }
    data[data_len + pad_len - 1] = (uint8_t)pad_len;
    return (int)(data_len + pad_len);
}

bool iso10126_unpad(const uint8_t* data, size_t* data_len, size_t block_size) {
    if (*data_len == 0 || *data_len % block_size != 0) return false;
    uint8_t pad_len = data[*data_len - 1];
    if (pad_len == 0 || pad_len > block_size) return false;
    *data_len -= pad_len;
    return true;
}

int iso7816_pad(uint8_t* data, size_t data_len, size_t block_size) {
    if (block_size == 0 || block_size > MAX_BLOCK_SIZE) return -1;
    size_t pad_len = block_size - (data_len % block_size);
    data[data_len] = 0x80;
    memset(data + data_len + 1, 0x00, pad_len - 1);
    return (int)(data_len + pad_len);
}

bool iso7816_unpad(const uint8_t* data, size_t* data_len, size_t block_size) {
    if (*data_len == 0 || *data_len % block_size != 0) return false;
    size_t i = *data_len - 1;
    while (i > 0 && data[i] == 0x00) i--;
    if (data[i] != 0x80) return false;
    *data_len = i;
    return true;
}

int ansi_x923_pad(uint8_t* data, size_t data_len, size_t block_size) {
    if (block_size == 0 || block_size > MAX_BLOCK_SIZE) return -1;
    size_t pad_len = block_size - (data_len % block_size);
    if (pad_len == 0) pad_len = block_size;
    memset(data + data_len, 0x00, pad_len - 1);
    data[data_len + pad_len - 1] = (uint8_t)pad_len;
    return (int)(data_len + pad_len);
}

bool ansi_x923_unpad(const uint8_t* data, size_t* data_len, size_t block_size) {
    if (*data_len == 0 || *data_len % block_size != 0) return false;
    uint8_t pad_len = data[*data_len - 1];
    if (pad_len == 0 || pad_len > block_size) return false;
    for (size_t i = *data_len - pad_len; i < *data_len - 1; i++) {
        if (data[i] != 0x00) return false;
    }
    *data_len -= pad_len;
    return true;
}

// 获取填充函数
pad_func_t get_pad_function(PaddingScheme scheme) {
    switch (scheme) {
    case pad_NONE: return no_pad;
    case pad_ZEROS: return zero_pad;
    case pad_PKCS7: return pkcs7_pad;
    case pad_ISO10126: return iso10126_pad;
    case pad_ISO7816: return iso7816_pad;
    case pad_ANSI_X923: return ansi_x923_pad;
    default: return no_pad;
    }
}

// 获取去填充函数
unpad_func_t get_unpad_function(PaddingScheme scheme) {
    switch (scheme) {
    case pad_NONE: return no_unpad;
    case pad_ZEROS: return zero_unpad;
    case pad_PKCS7: return pkcs7_unpad;
    case pad_ISO10126: return iso10126_unpad;
    case pad_ISO7816: return iso7816_unpad;
    case pad_ANSI_X923: return ansi_x923_unpad;
    default: return no_unpad;
    }
}



void test_filling(const char* name, int (*pad_func)(uint8_t*, size_t, size_t),
    bool (*unpad_func)(const uint8_t*, size_t*, size_t),
    const uint8_t* raw_data, size_t data_len) {
    printf("\n***** 测试 %s 填充 *****\n", name);
    uint8_t buffer[128] = { 0 };
    size_t block_size = BLOCK_SIZE;
    memcpy(buffer, raw_data, data_len);

    printf("原始数据，%zu 字节：\n", data_len);
    print_hex(buffer, data_len);

    int padded_len = pad_func(buffer, data_len, block_size);
    if (padded_len < 0) {
        printf("填充失败\n\n");
        return;
    }

    printf("填充后 %d 字节：\n", padded_len);
    print_hex(buffer, padded_len);

    size_t unpadded_len = padded_len;
    if (!unpad_func(buffer, &unpadded_len, block_size)) {
        printf("去填充失败\n\n");
        return;
    }

    printf("去填充后 %zu 字节：\n", unpadded_len);
    print_hex(buffer, unpadded_len);

    bool match = (unpadded_len == data_len && memcmp(buffer, raw_data, data_len) == 0);
    printf("数据是否与原始一致：%s\n\n", match ? "是" : "否");
}

//int main() {
//    printf("\n=== 加密填充模式测试 ===\n");
//        uint8_t raw_data[] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99 };
//        size_t data_len = sizeof(raw_data);
//
//        test_filling("No Padding", no_pad, no_unpad, raw_data, data_len);
//        test_filling("Zero Padding", zero_pad, zero_unpad, raw_data, data_len);
//        test_filling("PKCS#7", pkcs7_pad, pkcs7_unpad, raw_data, data_len);
//        test_filling("ISO 10126", iso10126_pad, iso10126_unpad, raw_data, data_len);
//        test_filling("ISO/IEC 7816-4", iso7816_pad, iso7816_unpad, raw_data, data_len);
//        test_filling("ANSI X9.23", ansi_x923_pad, ansi_x923_unpad, raw_data, data_len);
//
//    return 0;
//}