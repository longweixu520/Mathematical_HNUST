#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include <gmssl/aes.h>
#include <gmssl/rand.h>
#include <gmssl/error.h>
#include <gmssl/sm3.h>

#include "include/verification.h"
#include "include/des.h"
#include "include/sm4.h"
#include "include/para_manage.h"


// 打印菜单
void print_menu() {
    printf("\n=== 对称密码算法校验工具 ===\n");
    printf("1. 参数表管理\n");
    printf("2. 加密验证\n");
    printf("3. 退出\n");
}

void verify_symmetric_encryption(ALGList algList) {
    // 对称密码算法
    printf("\n可检验的算法:\n");
    printf("AES、DES、3DES、SM4、ZUC\n");
    printf("请输入校验的算法名称: ");
    char algName[20];
    scanf("%19s", algName);
    getchar();

    AlgorithmType algType = ALG_NONE;
    if (strcmp(algName, "AES") == 0) algType = ALG_AES;
    else if (strcmp(algName, "SM4") == 0) algType = ALG_SM4;
    else if (strcmp(algName, "DES") == 0) algType = ALG_DES;
    else if (strcmp(algName, "3DES") == 0) algType = ALG_3DES;
    else if (strcmp(algName, "ZUC") == 0) algType = ALG_ZUC;

    if (algType == ALG_NONE) {
        printf("无效的算法名称\n");
        return;
    }

    // 输入明文
    printf("请输入明文(十六进制格式，无空格): ");
    char plaintextHex[2048];
    scanf("%2047s", plaintextHex);
    getchar();

    size_t plaintext_len = strlen(plaintextHex);
    if (plaintext_len % 2 != 0) {
        printf("明文长度必须是偶数个十六进制字符\n");
        return;
    }
    plaintext_len /= 2;

    uint8_t plaintext_bytes[1024];
    size_t converted_len;
    if (hex2bytes(plaintextHex, plaintext_bytes, &converted_len) != 0 || converted_len != plaintext_len) {
        printf("明文转换失败\n");
        return;
    }

    // 输入密钥
    printf("请输入密钥(十六进制格式): ");
    char keyHex[128];
    scanf("%127s", keyHex);
    getchar();

    size_t key_hex_len = strlen(keyHex);
    if (key_hex_len % 2 != 0) {
        printf("密钥长度必须是偶数个十六进制字符\n");
        return;
    }
    size_t key_len = key_hex_len / 2;

    uint8_t key[64];
    if (hex2bytes(keyHex, key, &converted_len) != 0 || converted_len != key_len) {
        printf("密钥转换失败\n");
        return;
    }

    // 询问用户是否输入IV
    uint8_t user_iv[16] = { 0 };
    size_t user_iv_len = 0;
    char use_iv_choice;
    printf("是否输入IV值？(y/n): ");
    scanf(" %c", &use_iv_choice);
    getchar();

    if (use_iv_choice == 'y' || use_iv_choice == 'Y') {
        printf("请输入IV值(十六进制格式): ");
        char ivHex[64];
        scanf("%63s", ivHex);
        getchar();

        size_t iv_hex_len = strlen(ivHex);
        if (iv_hex_len % 2 != 0) {
            printf("IV长度必须是偶数个十六进制字符\n");
            return;
        }
        user_iv_len = iv_hex_len / 2;

        if (hex2bytes(ivHex, user_iv, &converted_len) != 0 || converted_len != user_iv_len) {
            printf("IV转换失败\n");
            return;
        }
    }

    // 用户提供的密文
    printf("请输入您的密文(十六进制格式): ");
    char userCipherHex[2048];
    scanf("%2047s", userCipherHex);
    getchar();

    size_t userCipher_hex_len = strlen(userCipherHex);
    if (userCipher_hex_len % 2 != 0) {
        printf("密文长度必须是偶数个十六进制字符\n");
        return;
    }
    size_t userCipher_len = userCipher_hex_len / 2;

    uint8_t userCipher_bytes[2048];
    if (hex2bytes(userCipherHex, userCipher_bytes, &converted_len) != 0 || converted_len != userCipher_len) {
        printf("密文转换失败\n");
        return;
    }

    printf("\n开始自动匹配所有参数配置...\n");
    printf("正在使用每个算法配置进行加密计算并比较结果...\n\n");

    bool found_match = false;
    int match_count = 0;
    int match_param_indices[100] = { 0 }; // 存储匹配的参数配置索引
    int match_alg_indices[100] = { 0 };   // 存储匹配的算法索引
    int match_padding_types[100] = { 0 }; // 存储匹配的填充方案类型

    const char* padding_names[] = { "无填充", "PKCS#7", "ANSI X.923", "ISO 10126", "ISO/IEC 7816-4", "零填充" };

    // 遍历ALGList中的所有算法配置
    for (int algIndex = 0; algIndex < MAXSIZE; algIndex++) {
        if (algList[algIndex].type == ALG_NONE || algList[algIndex].paramALG == NULL) {
            continue;
        }

        // 检查算法类型是否匹配
        if (algList[algIndex].type != algType) {
            continue;
        }

        ParamsItem* params = algList[algIndex].paramALG;
        printf("=== 测试算法: %s ===\n", getAlgName(algList[algIndex].type));

        // 遍历该算法的所有参数配置
        for (int paramIndex = 0; paramIndex < params->length; paramIndex++) {
            Params* selectedParam = &params->params[paramIndex];

            // ZUC算法的专门显示
            if (algList[algIndex].type == ALG_ZUC) {
                printf("\n--- ZUC 配置 %d ---\n", paramIndex);
                printf("密钥长度: %d bits, IV长度: %zu bytes\n",
                    getKeyLengthInfo(selectedParam->key_length)->bit_length,
                    selectedParam->iv_length);

                // ZUC不需要显示工作模式和填充
            }
            else {
                // 其他算法的原有显示方式
                printf("\n--- 测试配置 %d ---\n", paramIndex);
                printf("模式: %s, 密钥长度: %d bits, IV长度: %zu, 填充: %s\n",
                    getModeName(selectedParam->mode),
                    getKeyLengthInfo(selectedParam->key_length)->bit_length,
                    selectedParam->iv_length,
                    selectedParam->ispadding ? "是" : "否");
            }



            /*printf("\n--- 测试配置 %d ---\n", paramIndex);
            printf("模式: %s, 密钥长度: %d bits, IV长度: %zu, 填充: %s\n",
                getModeName(selectedParam->mode),
                getKeyLengthInfo(selectedParam->key_length)->bit_length,
                selectedParam->iv_length,
                selectedParam->ispadding ? "是" : "否");*/

                // 检查密钥长度是否匹配
            int expected_key_len = getKeyLengthInfo(selectedParam->key_length)->bit_length / 8;
            if (key_len != expected_key_len) {
                printf("密钥长度不匹配(需要%d字节，实际%d字节)，跳过\n", expected_key_len, key_len);
                continue;
            }

            // 处理IV - 只有当配置需要IV时才处理
            uint8_t iv[32] = { 0 };
            size_t iv_len = selectedParam->iv_length;

            bool iv_required = (iv_len > 0);

            if (iv_len) {
                if (iv_len > sizeof(iv)) {
                    printf("IV长度超过最大支持长度，跳过\n");
                    continue;
                }

                if (user_iv_len) {
                    // 使用用户输入的IV
                    if (user_iv_len != iv_len) {
                        printf("用户IV长度(%zu)与配置IV长度(%zu)不匹配，跳过\n", user_iv_len, iv_len);
                        continue;
                    }
                    memcpy(iv, user_iv, iv_len);
                    printf("使用用户输入的IV: ");
                }
                else {
                    // 用户选择不输入IV，但配置需要IV，跳过此配置
                    printf("配置需要IV但用户未提供，跳过\n");
                    continue;
                }

                for (size_t i = 0; i < iv_len; i++) {
                    printf("%02x", iv[i]);
                }
                printf("\n");
            }
            else {
                // 配置不需要IV，即使有用户IV也不使用
                printf("配置不需要IV\n");
            }

            // 处理填充和数据准备

            //BUCHONG



            size_t block_size = selectedParam->blocklength / 8;

            // 确定需要尝试的填充方案
            int padding_options[6] = { 0 }; // 0=无填充, 1-5=各种填充方案
            int num_padding_options = 0;

            if (selectedParam->ispadding) {
                // 需要填充，尝试所有填充方案
                for (int paddingChoice = 1; paddingChoice <= 5; paddingChoice++) {
                    padding_options[num_padding_options++] = paddingChoice;
                }
            }
            else {
                // 不需要填充，只尝试无填充
                padding_options[num_padding_options++] = 0;
            }

            // 对每个填充方案进行尝试
            for (int padding_idx = 0; padding_idx < num_padding_options; padding_idx++) {
                int paddingChoice = padding_options[padding_idx];
                const char* padding_name = padding_names[paddingChoice];

                printf("  尝试填充方案: %s\n", padding_name);

                // 准备数据缓冲区
                size_t max_padded_len = plaintext_len + (paddingChoice > 0 ? block_size : 0);
                uint8_t* padded_data = (uint8_t*)malloc(max_padded_len);

                if (!padded_data) {
                    printf("内存分配失败\n");
                    continue;
                }

                memcpy(padded_data, plaintext_bytes, plaintext_len);
                size_t data_len = plaintext_len;

                // 应用填充
                if (paddingChoice > 0) {
                    size_t new_len = 0;

                    switch (paddingChoice) {
                    case 1: new_len = pkcs7_pad(padded_data, data_len, block_size); break;
                    case 2: new_len = ansi_x923_pad(padded_data, data_len, block_size); break;
                    case 3: new_len = iso10126_pad(padded_data, data_len, block_size); break;
                    case 4: new_len = iso7816_pad(padded_data, data_len, block_size); break;
                    case 5: new_len = zero_pad(padded_data, data_len, block_size); break;
                    }

                    if (new_len == 0) {
                        printf("    填充方案 %s 失败\n", padding_name);
                        free(padded_data);
                        continue;
                    }
                    data_len = new_len;
                    printf("    应用填充成功，填充后长度: %zu\n", data_len);
                }

                // 执行加密
                size_t ciphertext_len = data_len + 32; // 额外空间
                uint8_t* ciphertext = (uint8_t*)malloc(ciphertext_len);
                uint8_t tag[16] = { 0 };

                if (!ciphertext) {
                    printf("内存分配失败\n");
                    free(padded_data);
                    continue;
                }

                int result_len = 0;
                bool encryption_success = true;

                // [这里保持原有的加密代码不变，包括AES、DES、3DES、SM4、ZUC的处理]
                // 由于代码长度限制，这里省略具体的加密实现部分
                // 实际代码中应该保留原有的加密逻辑

                switch (algList[algIndex].type) {
                case ALG_AES: {
                    AES_KEY aes_key;

                    // 设置AES密钥
                    if (aes_set_encrypt_key(&aes_key, key, key_len) != 1) {
                        printf("设置AES加密密钥失败\n");
                        encryption_success = false;
                        break;
                    }

                    // 根据模式选择不同的加密函数
                    switch (selectedParam->mode) {
                    case ECB:
                        if (data_len % AES_BLOCK_SIZE != 0) {
                            printf("ECB模式数据长度必须是16字节的倍数\n");
                            encryption_success = false;
                            break;
                        }
                        for (size_t i = 0; i < data_len; i += AES_BLOCK_SIZE) {
                            aes_encrypt(&aes_key, padded_data + i, ciphertext + i);
                        }
                        result_len = data_len;
                        break;

                    case CBC:
                        if (iv_len == 0) {
                            printf("CBC模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        aes_cbc_encrypt(&aes_key, iv, padded_data, data_len / AES_BLOCK_SIZE, ciphertext);
                        result_len = data_len;
                        break;

                    case CTR:
                        if (iv_len == 0) {
                            printf("CTR模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        aes_ctr_encrypt(&aes_key, iv, padded_data, data_len, ciphertext);
                        result_len = data_len;
                        break;

                    case GCM:
                        if (iv_len == 0) {
                            printf("GCM模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = aes_gcm_encrypt(&aes_key, iv, iv_len,
                            NULL, 0, padded_data, data_len,
                            ciphertext, 16, tag);
                        if (result_len < 0) {
                            encryption_success = false;
                        }
                        break;

                    default:
                        printf("不支持的AES模式\n");
                        encryption_success = false;
                        break;
                    }
                    break;
                }

                case ALG_DES: {
                    // 检查密钥长度
                    int required_key_len = 8; // DES 需要 8 字节密钥

                    if (key_len != required_key_len) {
                        printf("密钥长度不匹配(需要%d字节，实际%d字节)\n", required_key_len, key_len);
                        encryption_success = false;
                        break;
                    }

                    // 根据模式选择不同的加密函数
                    switch (selectedParam->mode) {
                    case ECB:
                        if (data_len % DES_BLOCK_SIZE != 0) {
                            printf("ECB模式数据长度必须是8字节的倍数\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_ecb_encrypt(key, padded_data, data_len, ciphertext);
                        if (result_len < 0) {
                            printf("DES ECB加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    case CBC:
                        if (iv_len == 0) {
                            printf("CBC模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_cbc_encrypt(key, iv, padded_data, data_len, ciphertext);
                        if (result_len < 0) {
                            printf("DES CBC加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    case CFB:
                        if (iv_len == 0) {
                            printf("CFB模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_cfb_encrypt(key, iv, padded_data, data_len,
                            ciphertext, selectedParam->feedback_size);
                        if (result_len < 0) {
                            printf("DES CFB加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    case OFB:
                        if (iv_len == 0) {
                            printf("OFB模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_ofb_encrypt(key, iv, padded_data, data_len, ciphertext);
                        if (result_len < 0) {
                            printf("DES OFB加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    case CTR:
                        if (iv_len == 0) {
                            printf("CTR模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_ctr_encrypt(key, iv, padded_data, data_len, ciphertext);
                        if (result_len < 0) {
                            printf("DES CTR加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    default:
                        printf("不支持的DES模式\n");
                        encryption_success = false;
                        break;
                    }
                    break;
                }

                case ALG_3DES: {
                    // 检查密钥长度
                    int required_key_len;
                    if (selectedParam->key_length == KEYLEN_3DES_2KEY) {
                        required_key_len = 16; // 2-key 3DES 需要 16 字节密钥
                    }
                    else {
                        required_key_len = 24; // 3-key 3DES 需要 24 字节密钥
                    }

                    if (key_len != required_key_len) {
                        printf("密钥长度不匹配(需要%d字节，实际%d字节)\n", required_key_len, key_len);
                        encryption_success = false;
                        break;
                    }

                    // 根据模式选择不同的加密函数
                    switch (selectedParam->mode) {
                    case ECB:
                        if (data_len % DES_BLOCK_SIZE != 0) {
                            printf("ECB模式数据长度必须是8字节的倍数\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_ecb_encrypt(key, padded_data, data_len, ciphertext, required_key_len);
                        if (result_len < 0) {
                            printf("3DES ECB加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    case CBC:
                        if (iv_len == 0) {
                            printf("CBC模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_cbc_encrypt(key, iv, padded_data, data_len, ciphertext, required_key_len);
                        if (result_len < 0) {
                            printf("3DES CBC加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    case CFB:
                        if (iv_len == 0) {
                            printf("CFB模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_cfb_encrypt(key, iv, padded_data, data_len,
                            ciphertext, selectedParam->feedback_size, required_key_len);
                        if (result_len < 0) {
                            printf("3DES CFB加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    case OFB:
                        if (iv_len == 0) {
                            printf("OFB模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_ofb_encrypt(key, iv, padded_data, data_len, ciphertext, required_key_len);
                        if (result_len < 0) {
                            printf("3DES OFB加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    case CTR:
                        if (iv_len == 0) {
                            printf("CTR模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_ctr_encrypt(key, iv, padded_data, data_len, ciphertext, required_key_len);
                        if (result_len < 0) {
                            printf("3DES CTR加密失败\n");
                            encryption_success = false;
                        }
                        break;

                    default:
                        printf("不支持的3DES模式\n");
                        encryption_success = false;
                        break;
                    }
                    break;
                }
                case ALG_SM4: {
                    sm4_context ctx;

                    // 设置加密密钥
                    sm4_setkey_enc(&ctx, key);

                    // 根据模式选择不同的加密函数
                    switch (selectedParam->mode) {
                    case ECB:
                        sm4_crypt_ecb(&ctx, SM4_ENCRYPT, data_len, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    case CBC:
                        if (iv_len == 0) {
                            printf("CBC模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        sm4_crypt_cbc(&ctx, SM4_ENCRYPT, data_len, iv, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    case CFB:
                        if (iv_len == 0) {
                            printf("CFB模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        sm4_crypt_cfb(&ctx, SM4_ENCRYPT, data_len, iv, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    case OFB:
                        if (iv_len == 0) {
                            printf("OFB模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        sm4_crypt_ofb(&ctx, data_len, iv, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    case CTR:
                        if (iv_len == 0) {
                            printf("CTR模式需要IV\n");
                            encryption_success = false;
                            break;
                        }
                        sm4_crypt_ctr(&ctx, data_len, iv, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    default:
                        printf("不支持的SM4模式\n");
                        encryption_success = false;
                        break;
                    }
                    break;
                }

                            // 在这里添加 ZUC 的处理
                case ALG_ZUC: {
                    printf("正在使用ZUC算法进行加密...\n");

                    // 检查密钥长度
                    if (key_len != 16 && key_len != 32) {
                        printf("ZUC算法只支持16字节(ZUC-128)或32字节(ZUC-256)密钥\n");
                        encryption_success = false;
                        break;
                    }

                    // 检查IV长度
                    if (iv_len == 0) {
                        printf("ZUC算法需要IV\n");
                        encryption_success = false;
                        break;
                    }

                    // ZUC是流密码，不需要填充，直接使用原始数据
                    uint8_t* zuc_plaintext = plaintext_bytes;
                    size_t zuc_data_len = plaintext_len;

                    // 执行ZUC加密
                    if (key_len == 16) {
                        // ZUC-128
                        if (iv_len != 16) {
                            printf("ZUC-128需要16字节IV\n");
                            encryption_success = false;
                            break;
                        }
                        zuc128_encrypt(key, iv, zuc_plaintext, zuc_data_len, ciphertext);
                        result_len = zuc_data_len;
                    }
                    else {
                        // ZUC-256
                        if (iv_len != 16 && iv_len != 25) {
                            printf("ZUC-256需要16字节或25字节IV\n");
                            encryption_success = false;
                            break;
                        }
                        zuc256_encrypt(key, iv, iv_len, zuc_plaintext, zuc_data_len, ciphertext);
                        result_len = zuc_data_len;
                    }

                    printf("ZUC加密完成，结果长度: %d\n", result_len);
                    break;
                }
                default:
                    encryption_success = false;
                    break;
                }

                if (!encryption_success || result_len <= 0) {
                    printf("    加密失败\n");
                    free(ciphertext);
                    free(padded_data);
                    continue;
                }

                // 比较密文
                bool match = (result_len == (int)userCipher_len);
                if (match) {
                    for (int i = 0; i < result_len; i++) {
                        if (ciphertext[i] != userCipher_bytes[i]) {
                            match = false;
                            break;
                        }
                    }
                }

                // 输出加密结果
                char result_hex[4096] = { 0 };
                bytes2hex(ciphertext, result_len, result_hex);
                printf("    加密结果: %s\n", result_hex);
                printf("    用户密文: %s\n", userCipherHex);

                if (match) {
                    printf("    *** 匹配成功！***\n");

                    // 存储匹配的配置信息
                    match_param_indices[match_count] = paramIndex;
                    match_alg_indices[match_count] = algIndex;
                    match_padding_types[match_count] = paddingChoice;
                    match_count++;
                    found_match = true;

                    // 记录填充方案信息到参数配置中
                    strncpy(selectedParam->padding_name, padding_name, sizeof(selectedParam->padding_name) - 1);
                    selectedParam->padding_name[sizeof(selectedParam->padding_name) - 1] = '\0';
                }
                else {
                    printf("    不匹配\n");
                }

                free(ciphertext);
                free(padded_data);

                // 如果找到了匹配，可以继续测试其他配置，不立即退出
                // 这样可以找到所有可能的匹配配置
            }
        }
    }

    // 显示所有匹配的配置详情
    if (found_match) {
        printf("\n=== 匹配结果详情 ===\n");
        printf("共找到 %d 种匹配的参数配置:\n\n", match_count);

        for (int i = 0; i < match_count; i++) {
            int algIndex = match_alg_indices[i];
            int paramIndex = match_param_indices[i];
            int paddingType = match_padding_types[i];

            ParamsItem* params = algList[algIndex].paramALG;
            Params* selectedParam = &params->params[paramIndex];

            printf("匹配配置 %d:\n", i + 1);
            printf("====================\n");
            if (algList[algIndex].type == ALG_ZUC) {
                // ZUC算法的专门显示
                printf("算法: ZUC (流密码算法)\n");
                printf("密钥长度: %d bits\n", getKeyLengthInfo(selectedParam->key_length)->bit_length);
                printf("IV长度: %zu bytes\n", selectedParam->iv_length);

                // 显示ZUC版本信息
                if (getKeyLengthInfo(selectedParam->key_length)->bit_length == 128) {
                    printf("算法版本: ZUC-128\n");
                }
                else {
                    printf("算法版本: ZUC-256\n");
                }

                printf("工作方式: 流密码密钥流生成\n");
            }
            else {
                // 其他算法的显示
                printf("算法: %s\n", getAlgName(algList[algIndex].type));
                printf("工作模式: %s\n", getModeName(selectedParam->mode));
                printf("密钥长度: %d bits\n", getKeyLengthInfo(selectedParam->key_length)->bit_length);
                printf("分组长度: %lu bits\n", selectedParam->blocklength);
                printf("IV长度: %zu bytes\n", selectedParam->iv_length);
                printf("填充: %s\n", selectedParam->ispadding ? "是" : "否");
                if (selectedParam->ispadding) {
                    printf("采用的填充方案: %s\n", padding_names[paddingType]);
                }
            }

            printf("\n输入数据:\n");
            printf("明文: %s\n", plaintextHex);
            printf("密钥: %s\n", keyHex);

            if (selectedParam->iv_length > 0 && user_iv_len > 0) {
                printf("IV: ");
                for (size_t j = 0; j < selectedParam->iv_length; j++) {
                    printf("%02x", user_iv[j]);
                }
                printf(" (用户提供)\n");
            }

            printf("用户密文: %s\n", userCipherHex);
            printf("\n验证结果: 匹配成功\n");
            printf("====================\n\n");
        }
    }
    else {
        printf("\n检验结果: 在所有参数配置中，没有找到匹配的加密结果\n");
        // 显示错误原因和建议...
    }
}

void verify_encryption(ALGList algList) {
    printf("\n=== 加密验证 ===\n");
        verify_symmetric_encryption(algList);
}

void manage_parameters(ALGList algList) {
    int choice;
    do {
        printf("\n=== 参数表管理 ===\n");
        printf("1. 查看当前参数表\n");
        printf("2. 添加新算法\n");
        printf("3. 删除算法\n");
        printf("4. 添加新参数\n");
        printf("5. 删除参数\n");
        printf("6. 保存到文件\n");
        //printf("7. 从文件加载\n");
        printf("0. 返回主菜单\n");
        printf("请选择操作: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
        case 1:
            printf("\n当前参数表:\n");
            PrintALGList(algList);
            break;
        case 2:
            add_new_algorithm(algList);
            break;
        case 3:
            delete_algorithm(algList);
            break;
        case 4:
            add_new_parameter(algList);
            break;
        case 5:
            delete_parameter(algList);
            break;
        case 6:
            save_parameters_to_file(algList);
            break;
            /*case 7:
                load_parameters_from_file(algList);
                break;*/
        case 0:
            return;
        default:
            printf("无效的选择\n");
        }
    } while (1);
}

int main() {
    ALGList algList;
    initALGListWithPresets(algList); // 使用新的预设配置

    int choice;
    do {
        print_menu();
        printf("请选择操作: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
        case 1:
            // 参数表管理功能
            manage_parameters(algList);
            break;
        case 2:
            // 加密验证功能
            verify_encryption(algList);
            break;
        case 3:
            printf("退出程序\n");
            break;
        default:
            printf("无效的选择\n");
        }
    } while (choice != 3);

    // 清理资源
    freeALGList(algList);
    return 0;
}