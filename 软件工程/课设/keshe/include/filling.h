#ifndef FILLING_AND_FORMAT_H
#define FILLING_AND_FORMAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <gmssl/rand.h>
#include "include/verification.h"

#define MAX_BLOCK_SIZE 64
#define BLOCK_SIZE 16

// 填充函数指针类型
typedef int (*pad_func_t)(uint8_t*, size_t, size_t);
typedef bool (*unpad_func_t)(const uint8_t*, size_t*, size_t);

// ========== 填充模式函数声明 ==========
int no_pad(uint8_t* data, size_t data_len, size_t block_size);
bool no_unpad(const uint8_t* data, size_t* data_len, size_t block_size);
int zero_pad(uint8_t* data, size_t data_len, size_t block_size);
bool zero_unpad(const uint8_t* data, size_t* data_len, size_t block_size);
int pkcs7_pad(uint8_t* data, size_t data_len, size_t block_size);
bool pkcs7_unpad(const uint8_t* data, size_t* data_len, size_t block_size);
int iso10126_pad(uint8_t* data, size_t data_len, size_t block_size);
bool iso10126_unpad(const uint8_t* data, size_t* data_len, size_t block_size);
int iso7816_pad(uint8_t* data, size_t data_len, size_t block_size);
bool iso7816_unpad(const uint8_t* data, size_t* data_len, size_t block_size);
int ansi_x923_pad(uint8_t* data, size_t data_len, size_t block_size);
bool ansi_x923_unpad(const uint8_t* data, size_t* data_len, size_t block_size);
//
//// ========== 数据格式检测函数 ==========
//int is_string(const unsigned char* data, size_t length);
//int is_hex(const unsigned char* data, size_t length);
//int is_base64(const unsigned char* data, size_t length);
//int base64_decode_gmssl(const char* input, unsigned char* output, size_t* out_len);
//int hex_to_binary_gmssl(const char* hex, unsigned char* binary, size_t* out_len);
//void print_binary(const unsigned char* data, size_t length);
//void detect_and_process_format(const unsigned char* data, size_t length);
//char* string_to_binary(const char* str);
//char* string_to_hex(const char* str);
//char* binary_to_base64(const unsigned char* data, size_t length);
//char* hex_to_base64(const char* hex);
//void show_help();
//void print_hex(const uint8_t* data, size_t len);

// 获取填充函数
pad_func_t get_pad_function(PaddingScheme scheme);
// 获取去填充函数
unpad_func_t get_unpad_function(PaddingScheme scheme);

//// 数据转换函数
//int hex2bytes(const char* hex, uint8_t* bytes, size_t* outlen);
//void bytes2hex(const uint8_t* bytes, size_t len, char* hex);

#endif // FILLING_AND_FORMAT_H