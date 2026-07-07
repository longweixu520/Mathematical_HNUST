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
#include "include/format.h"
#include "include/verification.h"

#define MAX_BLOCK_SIZE 64
#define BLOCK_SIZE 16


// ========== 数据格式检测与转换 ==========
int is_string(const unsigned char* data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        if (!isprint(data[i])) {
            return 0;
        }
    }
    return 1;
}

int is_hex(const unsigned char* data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        if (!isxdigit(data[i])) {
            return 0;
        }
    }
    return 1;
}

int is_base64(const unsigned char* data, size_t length) {
    const char* base64_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=";
    for (size_t i = 0; i < length; i++) {
        if (data[i] == '\0') break;
        if (strchr(base64_chars, data[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int base64_decode_gmssl(const char* input, unsigned char* output, size_t* out_len) {
    size_t input_len = strlen(input);
    int result = base64_decode_block(output, (const unsigned char*)input, input_len);
    if (result > 0) {
        *out_len = result;
        return 1;
    }
    return -1;
}

int hex_to_binary_gmssl(const char* hex, unsigned char* binary, size_t* out_len) {
    size_t hex_len = strlen(hex);
    if (hex_len % 2 != 0) return -1;
    return hex_to_bytes(hex, hex_len, binary, out_len);
}

void print_binary(const unsigned char* data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

void print_hex(const uint8_t* data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x ", data[i]);
        if ((i + 1) % 16 == 0) printf("\n");
    }
    printf("\n");
}

void detect_and_process_format(const unsigned char* data, size_t length) {
    if (is_string(data, length)) {
        printf("数据格式为字符串: %s\n", data);
    }
    else if (is_hex(data, length)) {
        printf("数据格式为十六进制: %s\n", data);
        size_t binary_length = length / 2;
        unsigned char* binary = (unsigned char*)malloc(binary_length);
        if (hex_to_binary_gmssl((const char*)data, binary, &binary_length) == 1) {
            printf("转换为二进制: ");
            print_binary(binary, binary_length);
        }
        else {
            printf("十六进制转换失败\n");
        }
        free(binary);
    }
    else if (is_base64(data, length)) {
        printf("数据格式为Base64: %s\n", data);
        size_t binary_length = (length * 3) / 4;
        unsigned char* binary = (unsigned char*)malloc(binary_length);
        if (base64_decode_gmssl((const char*)data, binary, &binary_length) == 1) {
            printf("解码为二进制: ");
            print_binary(binary, binary_length);
        }
        else {
            printf("Base64解码失败\n");
        }
        free(binary);
    }
    else {
        printf("数据格式无法识别，可能是二进制数据或其他格式。\n");
        printf("二进制表示: ");
        print_binary(data, length);
    }
}

char* string_to_binary(const char* str) {
    size_t len = strlen(str);
    char* binary = (char*)malloc(len * 8 + 1);
    binary[0] = '\0';
    for (size_t i = 0; i < len; i++) {
        unsigned char c = str[i];
        for (int j = 7; j >= 0; j--) {
            strcat(binary, (c & (1 << j)) ? "1" : "0");
        }
    }
    return binary;
}

char* string_to_hex(const char* str) {
    size_t len = strlen(str);
    char* hex = (char*)malloc(len * 2 + 1);
    for (size_t i = 0; i < len; i++) {
        sprintf(hex + 2 * i, "%02x", (unsigned char)str[i]);
    }
    hex[len * 2] = '\0';
    return hex;
}

char* binary_to_base64(const unsigned char* data, size_t length) {
    size_t base64_len = ((length + 2) / 3) * 4 + 1;
    char* base64 = (char*)malloc(base64_len);
    int result = base64_encode_block((unsigned char*)base64, data, length);
    if (result > 0) {
        base64[result] = '\0';
        return base64;
    }
    else {
        free(base64);
        return NULL;
    }
}

char* hex_to_base64(const char* hex) {
    size_t hex_len = strlen(hex);
    if (hex_len % 2 != 0) return NULL;
    size_t bin_len = hex_len / 2;
    unsigned char* binary = (unsigned char*)malloc(bin_len);
    size_t out_len = bin_len;
    if (hex_to_bytes(hex, hex_len, binary, &out_len) != 1) {
        free(binary);
        return NULL;
    }
    char* base64 = binary_to_base64(binary, out_len);
    free(binary);
    return base64;
}


void test_padding(const char* name, int (*pad_func)(uint8_t*, size_t, size_t),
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
//    printf("\n====== 数据格式检测与转换 ======\n");
// 
//    printf("\n请输入要检测的数据: ");
//        char input[1024];
//        if (fgets(input, sizeof(input), stdin) == NULL) {
//            printf("读取输入失败\n");
//            return 1;
//        }
//        input[strcspn(input, "\n")] = '\0';
//        size_t length = strlen(input);
//
//        if (length == 0) {
//            printf("输入为空\n");
//            return 1;
//        }
//
//        printf("\n=== 检测结果 ===\n");
//        detect_and_process_format((unsigned char*)input, length);
//
//        printf("\n=== 格式转换演示 ===\n");
//        char* bin_str = string_to_binary(input);
//        printf("字符串转二进制:\n%s\n\n", bin_str);
//        free(bin_str);
//
//        char* hex_str = string_to_hex(input);
//        printf("字符串转十六进制:\n%s\n\n", hex_str);
//
//        if (is_hex((unsigned char*)input, length)) {
//            char* base64_str = hex_to_base64(input);
//            if (base64_str) {
//                printf("十六进制转Base64:\n%s\n\n", base64_str);
//                free(base64_str);
//            }
//        }
//
//        char* direct_base64 = binary_to_base64((unsigned char*)input, length);
//        if (direct_base64) {
//            printf("二进制转Base64:\n%s\n", direct_base64);
//            free(direct_base64);
//        }
//        free(hex_str);
//
//
//    return 0;
//}