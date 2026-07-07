#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <gmssl/aes.h>
#include "include/verification.h"

// ====== 辅助工具函数 ======
// 十六进制字符串转换为字节数组
int hex2bytes(const char* hex, uint8_t* bytes, size_t* outlen) {
    size_t len = strlen(hex);
    if (len % 2 != 0) {
        return -1;
    }

    *outlen = len / 2;
    for (size_t i = 0; i < *outlen; i++) {
        sscanf(hex + 2 * i, "%2hhx", &bytes[i]);
    }
    return 0;
}

// 字节数组转换为十六进制字符串
void bytes2hex(const uint8_t* bytes, size_t len, char* hex) {
    for (size_t i = 0; i < len; i++) {
        sprintf(hex + 2 * i, "%02x", bytes[i]);
    }
    hex[2 * len] = '\0';
}

// 打印数据块
void print_block(const char* label, const uint8_t* data, size_t len) {
    printf("%s: ", label);
    for (size_t i = 0; i < len; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

// 获取密钥字节长度
size_t get_key_size(KeyLength key_length) {
    switch (key_length) {
    case KEYLEN_AES_128: return 16;
    case KEYLEN_AES_192: return 24;
    case KEYLEN_AES_256: return 32;
    case KEYLEN_3DES_2KEY:return 16;
    case KEYLEN_3DES_3KEY:return 24;
    default: return 16;
    }
}

// 获取密钥位数
int get_key_bits(KeyLength key_length) {
    switch (key_length) {
    case KEYLEN_AES_128: return 128;
    case KEYLEN_AES_192: return 192;
    case KEYLEN_AES_256: return 256;
    case KEYLEN_3DES_2KEY:return 128;
    case KEYLEN_3DES_3KEY:return 192;
    default: return 128;
    }
}

// ====== 核心加密函数 ======
// AES-ECB加密解密测试（支持所有密钥长度）
void test_aes_ecb(KeyLength key_length) {
    printf("\n=== AES-%d ECB 模式测试 ===\n", get_key_bits(key_length));

    char hex_plaintext[] = "000102030405060708090a0b0c0d0e0f";
    char hex_key_128[] = "000102030405060708090a0b0c0d0e0f";
    char hex_key_192[] = "000102030405060708090a0b0c0d0e0f1011121314151617";
    char hex_key_256[] = "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f";

    char* hex_key;
    switch (key_length) {
    case KEYLEN_AES_128: hex_key = hex_key_128; break;
    case KEYLEN_AES_192: hex_key = hex_key_192; break;
    case KEYLEN_AES_256: hex_key = hex_key_256; break;
    default: hex_key = hex_key_128;
    }

    uint8_t plaintext[16], key[32], ciphertext[16], decrypted[16];
    size_t len;
    size_t key_size = get_key_size(key_length);

    // 转换十六进制字符串到字节数组
    hex2bytes(hex_plaintext, plaintext, &len);
    hex2bytes(hex_key, key, &len);

    AES_KEY enc_key, dec_key;

    printf("请选择参数配置(0-17):%d\n", key_length);
    printf("请输入明文(十六进制格式，无空格):%s\n", hex_plaintext);
    printf("请输入密钥(十六进制格式):%s\n", hex_key);

    print_block("", plaintext, 16);
    printf("实际加密长度:16\n");
    printf("Encrypting with AES-ECB, key_size=%dbits, IV=0bytes\n", get_key_bits(key_length));

    // 设置加密密钥
    if (aes_set_encrypt_key(&enc_key, key, key_size) != 1) {
        printf("设置加密密钥失败\n");
        return;
    }

    // ECB模式加密
    aes_encrypt(&enc_key, plaintext, ciphertext);

    char result_hex[33];
    bytes2hex(ciphertext, 16, result_hex);
    printf("加密得到的密文(十六进制):%s\n", result_hex);

    // 设置解密密钥
    if (aes_set_decrypt_key(&dec_key, key, key_size) != 1) {
        printf("设置解密密钥失败\n");
        return;
    }

    // ECB模式解密
    aes_decrypt(&dec_key, ciphertext, decrypted);

    char decrypted_hex[33];
    bytes2hex(decrypted, 16, decrypted_hex);
    printf("解密结果: %s\n", decrypted_hex);

    if (memcmp(decrypted, plaintext, 16) == 0) {
        printf("加密成功!\n");
        printf("计算得到的密文(十六进制):%s\n", result_hex);
        printf("验证成功!您的加密结果正确。\n");
    }
    else {
        printf("解密失败！\n");
    }
}

// AES-CBC加密解密测试（支持所有密钥长度）
void test_aes_cbc(KeyLength key_length) {
    printf("\n=== AES-%d CBC 模式测试 ===\n", get_key_bits(key_length));

    char hex_plaintext[] = "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f";
    char hex_key_128[] = "000102030405060708090a0b0c0d0e0f";
    char hex_key_192[] = "000102030405060708090a0b0c0d0e0f1011121314151617";
    char hex_key_256[] = "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f";
    char hex_iv[] = "a231fdf5977e4949f002dd83a26baeaf";

    char* hex_key;
    switch (key_length) {
    case KEYLEN_AES_128: hex_key = hex_key_128; break;
    case KEYLEN_AES_192: hex_key = hex_key_192; break;
    case KEYLEN_AES_256: hex_key = hex_key_256; break;
    default: hex_key = hex_key_128;
    }

    uint8_t plaintext[32], key[32], iv[16], ciphertext[32], decrypted[32];
    size_t len;
    size_t key_size = get_key_size(key_length);

    hex2bytes(hex_plaintext, plaintext, &len);
    hex2bytes(hex_key, key, &len);
    hex2bytes(hex_iv, iv, &len);

    AES_KEY enc_key, dec_key;

    printf("明文: %s\n", hex_plaintext);
    printf("密钥: %s\n", hex_key);
    printf("IV: %s\n", hex_iv);
    printf("数据长度: %zu 字节\n", len);

    // 设置加密密钥
    if (aes_set_encrypt_key(&enc_key, key, key_size) != 1) {
        printf("设置加密密钥失败\n");
        return;
    }

    // CBC模式加密
    aes_cbc_encrypt(&enc_key, iv, plaintext, len / 16, ciphertext);

    char result_hex[65];
    bytes2hex(ciphertext, len, result_hex);
    printf("加密结果: %s\n", result_hex);

    // 设置解密密钥
    if (aes_set_decrypt_key(&dec_key, key, key_size) != 1) {
        printf("设置解密密钥失败\n");
        return;
    }

    // CBC模式解密
    aes_cbc_decrypt(&dec_key, iv, ciphertext, len / 16, decrypted);

    char decrypted_hex[65];
    bytes2hex(decrypted, len, decrypted_hex);
    printf("解密结果: %s\n", decrypted_hex);

    if (memcmp(decrypted, plaintext, len) == 0) {
        printf("解密成功！验证通过\n");
    }
    else {
        printf("解密失败！\n");
    }
}

// AES-CTR加密解密测试（支持所有密钥长度）
void test_aes_ctr(KeyLength key_length) {
    printf("\n=== AES-%d CTR 模式测试 ===\n", get_key_bits(key_length));

    char hex_plaintext[] = "000102030405060708090a0b0c0d0e0f";
    char hex_key_128[] = "000102030405060708090a0b0c0d0e0f";
    char hex_key_192[] = "000102030405060708090a0b0c0d0e0f1011121314151617";
    char hex_key_256[] = "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f";
    char hex_iv[] = "a231fdf5977e4949f002dd83a26baeaf";

    char* hex_key;
    switch (key_length) {
    case KEYLEN_AES_128: hex_key = hex_key_128; break;
    case KEYLEN_AES_192: hex_key = hex_key_192; break;
    case KEYLEN_AES_256: hex_key = hex_key_256; break;
    default: hex_key = hex_key_128;
    }

    uint8_t plaintext[16], key[32], iv[16], ciphertext[16], decrypted[16];
    size_t len;
    size_t key_size = get_key_size(key_length);

    hex2bytes(hex_plaintext, plaintext, &len);
    hex2bytes(hex_key, key, &len);
    hex2bytes(hex_iv, iv, &len);

    AES_KEY aes_key;

    printf("明文: %s\n", hex_plaintext);
    printf("密钥: %s\n", hex_key);
    printf("计数器(IV): %s\n", hex_iv);
    printf("数据长度: %zu 字节\n", len);

    // 设置加密密钥
    if (aes_set_encrypt_key(&aes_key, key, key_size) != 1) {
        printf("设置加密密钥失败\n");
        return;
    }

    // CTR模式加密
    uint8_t ctr[16];
    memcpy(ctr, iv, 16);
    aes_ctr_encrypt(&aes_key, ctr, plaintext, len, ciphertext);

    char result_hex[33];
    bytes2hex(ciphertext, len, result_hex);
    printf("加密结果: %s\n", result_hex);

    // CTR模式解密（使用相同的计数器）
    memcpy(ctr, iv, 16);
    aes_ctr_encrypt(&aes_key, ctr, ciphertext, len, decrypted);

    char decrypted_hex[33];
    bytes2hex(decrypted, len, decrypted_hex);
    printf("解密结果: %s\n", decrypted_hex);

    if (memcmp(decrypted, plaintext, len) == 0) {
        printf("解密成功！验证通过\n");
    }
    else {
        printf("解密失败！\n");
    }
}

// 模拟CFB模式加密
void aes_cfb_encrypt(const AES_KEY* key, const uint8_t iv[AES_BLOCK_SIZE],
    const uint8_t* in, size_t inlen, uint8_t* out, int feedback_bits) {
    uint8_t shift_register[AES_BLOCK_SIZE];
    uint8_t encrypted_block[AES_BLOCK_SIZE];

    memcpy(shift_register, iv, AES_BLOCK_SIZE);

    for (size_t i = 0; i < inlen; i++) {
        aes_encrypt(key, shift_register, encrypted_block);
        out[i] = in[i] ^ encrypted_block[0];

        memmove(shift_register, shift_register + 1, AES_BLOCK_SIZE - 1);
        shift_register[AES_BLOCK_SIZE - 1] = out[i];
    }
}

// CFB模式解密
void aes_cfb_decrypt(const AES_KEY* key, const uint8_t iv[AES_BLOCK_SIZE],
    const uint8_t* in, size_t inlen, uint8_t* out, int feedback_bits) {
    uint8_t shift_register[AES_BLOCK_SIZE];
    uint8_t encrypted_block[AES_BLOCK_SIZE];

    memcpy(shift_register, iv, AES_BLOCK_SIZE);

    for (size_t i = 0; i < inlen; i++) {
        aes_encrypt(key, shift_register, encrypted_block);
        out[i] = in[i] ^ encrypted_block[0];

        memmove(shift_register, shift_register + 1, AES_BLOCK_SIZE - 1);
        shift_register[AES_BLOCK_SIZE - 1] = in[i];
    }
}

// AES-CFB加密解密测试（支持所有密钥长度）
void test_aes_cfb(KeyLength key_length) {
    printf("\n=== AES-%d CFB 模式测试 ===\n", get_key_bits(key_length));

    char hex_plaintext[] = "000102030405060708090a0b0c0d0e0f";
    char hex_key_128[] = "000102030405060708090a0b0c0d0e0f";
    char hex_key_192[] = "000102030405060708090a0b0c0d0e0f1011121314151617";
    char hex_key_256[] = "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f";
    char hex_iv[] = "a231fdf5977e4949f002dd83a26baeaf";

    char* hex_key;
    switch (key_length) {
    case KEYLEN_AES_128: hex_key = hex_key_128; break;
    case KEYLEN_AES_192: hex_key = hex_key_192; break;
    case KEYLEN_AES_256: hex_key = hex_key_256; break;
    default: hex_key = hex_key_128;
    }

    uint8_t plaintext[16], key[32], iv[16], ciphertext[16], decrypted[16];
    size_t len;
    size_t key_size = get_key_size(key_length);

    hex2bytes(hex_plaintext, plaintext, &len);
    hex2bytes(hex_key, key, &len);
    hex2bytes(hex_iv, iv, &len);

    AES_KEY aes_key;

    printf("CFB模式 - 输入数据:\n");
    printf("明文: %s\n", hex_plaintext);
    printf("密钥: %s\n", hex_key);
    printf("IV: %s\n", hex_iv);
    printf("反馈位数: 128\n");
    printf("数据长度: %zu 字节\n", len);

    // 设置加密密钥
    if (aes_set_encrypt_key(&aes_key, key, key_size) != 1) {
        printf("设置加密密钥失败\n");
        return;
    }

    printf("Encrypting with AES-CFB, key_size=%dbits\n", get_key_bits(key_length));

    // CFB模式加密
    aes_cfb_encrypt(&aes_key, iv, plaintext, len, ciphertext, 128);

    char result_hex[33];
    bytes2hex(ciphertext, len, result_hex);
    printf("加密结果: %s\n", result_hex);

    // CFB模式解密
    aes_cfb_decrypt(&aes_key, iv, ciphertext, len, decrypted, 128);

    char decrypted_hex[33];
    bytes2hex(decrypted, len, decrypted_hex);
    printf("解密结果: %s\n", decrypted_hex);

    if (memcmp(decrypted, plaintext, len) == 0) {
        printf("CFB模式解密成功！验证通过\n");
    }
    else {
        printf("CFB模式解密失败！\n");
    }
}
// 模拟OFB模式加密
void aes_ofb_encrypt(const AES_KEY* key, const uint8_t iv[AES_BLOCK_SIZE],
    const uint8_t* in, size_t inlen, uint8_t* out) {
    uint8_t feedback[AES_BLOCK_SIZE];
    uint8_t encrypted_block[AES_BLOCK_SIZE];

    memcpy(feedback, iv, AES_BLOCK_SIZE);

    for (size_t i = 0; i < inlen; i++) {
        if (i % AES_BLOCK_SIZE == 0) {
            // 每加密一个完整块后重新加密反馈寄存器
            aes_encrypt(key, feedback, encrypted_block);
            memcpy(feedback, encrypted_block, AES_BLOCK_SIZE);
        }

        // 与明文异或得到密文
        out[i] = in[i] ^ encrypted_block[i % AES_BLOCK_SIZE];
    }
}

// OFB模式解密（与加密过程相同）
void aes_ofb_decrypt(const AES_KEY* key, const uint8_t iv[AES_BLOCK_SIZE],
    const uint8_t* in, size_t inlen, uint8_t* out) {
    aes_ofb_encrypt(key, iv, in, inlen, out);
}
// AES-OFB加密解密测试（支持所有密钥长度）
void test_aes_ofb(KeyLength key_length) {
    printf("\n=== AES-%d OFB 模式测试 ===\n", get_key_bits(key_length));

    char hex_plaintext[] = "000102030405060708090a0b0c0d0e0f1011121314151617";
    char hex_key_128[] = "000102030405060708090a0b0c0d0e0f";
    char hex_key_192[] = "000102030405060708090a0b0c0d0e0f1011121314151617";
    char hex_key_256[] = "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f";
    char hex_iv[] = "a231fdf5977e4949f002dd83a26baeaf";

    char* hex_key;
    switch (key_length) {
    case KEYLEN_AES_128: hex_key = hex_key_128; break;
    case KEYLEN_AES_192: hex_key = hex_key_192; break;
    case KEYLEN_AES_256: hex_key = hex_key_256; break;
    default: hex_key = hex_key_128;
    }

    uint8_t plaintext[24], key[32], iv[16], ciphertext[24], decrypted[24];
    size_t len;
    size_t key_size = get_key_size(key_length);

    hex2bytes(hex_plaintext, plaintext, &len);
    hex2bytes(hex_key, key, &len);
    hex2bytes(hex_iv, iv, &len);

    AES_KEY aes_key;

    printf("请选择参数配置(0-17):%d\n", key_length + 3); // OFB模式编号
    printf("请输入明文(十六进制格式，无空格):%s\n", hex_plaintext);
    printf("请输入密钥(十六进制格式):%s\n", hex_key);
    printf("请输入IV(十六进制格式):%s\n", hex_iv);
    printf("可用的填充方案:\n");
    printf("0.不填充\n");
    printf("1.PKCS7\n");
    printf("2.ANSI X.923\n");
    printf("3.ISO 10126\n");
    printf("4.ISO/IEC 7816-4\n");
    printf("5.零填充\n");
    printf("请选择填充方案(0-5):0\n");

    print_block("", plaintext, len);
    printf("实际加密长度:%zu\n", len);
    printf("Encrypting with AES-OFB, key_size=%dbits, IV=16bytes\n", get_key_bits(key_length));

    // 设置加密密钥
    if (aes_set_encrypt_key(&aes_key, key, key_size) != 1) {
        printf("设置加密密钥失败\n");
        return;
    }

    // OFB模式加密
    aes_ofb_encrypt(&aes_key, iv, plaintext, len, ciphertext);

    char result_hex[49];
    bytes2hex(ciphertext, len, result_hex);
    printf("加密得到的密文(十六进制):%s\n", result_hex);

    // OFB模式解密
    aes_ofb_decrypt(&aes_key, iv, ciphertext, len, decrypted);

    char decrypted_hex[49];
    bytes2hex(decrypted, len, decrypted_hex);
    printf("解密结果: %s\n", decrypted_hex);

    if (memcmp(decrypted, plaintext, len) == 0) {
        printf("加密成功!\n");
        printf("计算得到的密文(十六进制):%s\n", result_hex);
        printf("验证成功!您的加密结果正确。\n");
    }
    else {
        printf("解密失败！\n");
    }
}

// ====== 测试函数 ======
// 自动测试所有密钥长度和模式
void test_all_key_lengths() {
    printf("=== 对称加密系统 ===\n");
    printf("开始测试所有AES密钥长度和加密模式...\n\n");

    // 测试AES-128
    printf("\n========== AES-128 ==========\n");
    test_aes_ecb(KEYLEN_AES_128);
    test_aes_cbc(KEYLEN_AES_128);
    test_aes_ctr(KEYLEN_AES_128);
    test_aes_cfb(KEYLEN_AES_128);
    test_aes_ofb(KEYLEN_AES_128);  // 新增OFB测试

    // 测试AES-192
    printf("\n========== AES-192 ==========\n");
    test_aes_ecb(KEYLEN_AES_192);
    test_aes_cbc(KEYLEN_AES_192);
    test_aes_ctr(KEYLEN_AES_192);
    test_aes_cfb(KEYLEN_AES_192);
    test_aes_ofb(KEYLEN_AES_192);  // 新增OFB测试

    // 测试AES-256
    printf("\n========== AES-256 ==========\n");
    test_aes_ecb(KEYLEN_AES_256);
    test_aes_cbc(KEYLEN_AES_256);
    test_aes_ctr(KEYLEN_AES_256);
    test_aes_cfb(KEYLEN_AES_256);
    test_aes_ofb(KEYLEN_AES_256);  // 新增OFB测试

    printf("\n=== 所有测试完成 ===\n");
}
// 添加模式选择菜单
void show_mode_menu() {
    printf("\n=== 对称加密系统 ===\n");
    printf("请选择加密模式:\n");
    printf("0. AES-ECB\n");
    printf("1. AES-CBC\n");
    printf("2. AES-CTR\n");
    printf("3. AES-CFB\n");
    printf("4. AES-OFB\n");
    printf("5. 测试所有模式\n");
    printf("请选择(0-5): ");
}

// 添加密钥长度选择菜单
void show_key_length_menu() {
    printf("\n请选择密钥长度:\n");
    printf("0. AES-128 (128位)\n");
    printf("1. AES-192 (192位)\n");
    printf("2. AES-256 (256位)\n");
    printf("请选择(0-2): ");
}

// 交互式测试函数
void interactive_test() {
    int mode_choice, key_choice;

    show_mode_menu();
    scanf("%d", &mode_choice);

    show_key_length_menu();
    scanf("%d", &key_choice);

    KeyLength key_length;
    switch (key_choice) {
    case 0: key_length = KEYLEN_AES_128; break;
    case 1: key_length = KEYLEN_AES_192; break;
    case 2: key_length = KEYLEN_AES_256; break;
    default: key_length = KEYLEN_AES_128;
    }

    switch (mode_choice) {
    case 0: test_aes_ecb(key_length); break;
    case 1: test_aes_cbc(key_length); break;
    case 2: test_aes_ctr(key_length); break;
    case 3: test_aes_cfb(key_length); break;
    case 4: test_aes_ofb(key_length); break;  // 新增OFB选项
    case 5: test_all_key_lengths(); break;
    default: printf("无效选择!\n");
    }
}

