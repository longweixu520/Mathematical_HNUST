#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include "include/verification.h"
#include "include/para_manage.h"


// ��ӡ�˵�
void print_menu() {
    printf("\n=== �����㷨У�鹤�� ===\n");
    printf("1. ����������\n");
    printf("2. ������֤\n");
    printf("3. �˳�\n");
}

void verify_symmetric_encryption(ALGList algList) {
    // �Գ������㷨
    printf("\n�ɼ�����㷨:\n");
    printf("AES��DES��3DES��SM4��ZUC\n");
    printf("������У����㷨����: ");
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
        printf("��Ч���㷨����\n");
        return;
    }

    // ��������
    printf("����������(ʮ�����Ƹ�ʽ���޿ո�): ");
    char plaintextHex[2048];
    scanf("%2047s", plaintextHex);
    getchar();

    size_t plaintext_len = strlen(plaintextHex);
    if (plaintext_len % 2 != 0) {
        printf("���ĳ��ȱ�����ż����ʮ�������ַ�\n");
        return;
    }
    plaintext_len /= 2;

    uint8_t plaintext_bytes[1024];
    size_t converted_len;
    if (hex2bytes(plaintextHex, plaintext_bytes, &converted_len) != 0 || converted_len != plaintext_len) {
        printf("����ת��ʧ��\n");
        return;
    }

    // ������Կ
    printf("��������Կ(ʮ�����Ƹ�ʽ): ");
    char keyHex[128];
    scanf("%127s", keyHex);
    getchar();

    size_t key_hex_len = strlen(keyHex);
    if (key_hex_len % 2 != 0) {
        printf("��Կ���ȱ�����ż����ʮ�������ַ�\n");
        return;
    }
    size_t key_len = key_hex_len / 2;

    uint8_t key[64];
    if (hex2bytes(keyHex, key, &converted_len) != 0 || converted_len != key_len) {
        printf("��Կת��ʧ��\n");
        return;
    }

    // ѯ���û��Ƿ�����IV
    uint8_t user_iv[16] = { 0 };
    size_t user_iv_len = 0;
    char use_iv_choice;
    printf("�Ƿ�����IVֵ��(y/n): ");
    scanf(" %c", &use_iv_choice);
    getchar();

    if (use_iv_choice == 'y' || use_iv_choice == 'Y') {
        printf("������IVֵ(ʮ�����Ƹ�ʽ): ");
        char ivHex[64];
        scanf("%63s", ivHex);
        getchar();

        size_t iv_hex_len = strlen(ivHex);
        if (iv_hex_len % 2 != 0) {
            printf("IV���ȱ�����ż����ʮ�������ַ�\n");
            return;
        }
        user_iv_len = iv_hex_len / 2;

        if (hex2bytes(ivHex, user_iv, &converted_len) != 0 || converted_len != user_iv_len) {
            printf("IVת��ʧ��\n");
            return;
        }
    }

    // �û��ṩ������
    printf("��������������(ʮ�����Ƹ�ʽ): ");
    char userCipherHex[2048];
    scanf("%2047s", userCipherHex);
    getchar();

    size_t userCipher_hex_len = strlen(userCipherHex);
    if (userCipher_hex_len % 2 != 0) {
        printf("���ĳ��ȱ�����ż����ʮ�������ַ�\n");
        return;
    }
    size_t userCipher_len = userCipher_hex_len / 2;

    uint8_t userCipher_bytes[2048];
    if (hex2bytes(userCipherHex, userCipher_bytes, &converted_len) != 0 || converted_len != userCipher_len) {
        printf("����ת��ʧ��\n");
        return;
    }

    printf("\n��ʼ�Զ�ƥ�����в�������...\n");
    printf("����ʹ��ÿ���㷨���ý��м��ܼ��㲢�ȽϽ��...\n\n");

    bool found_match = false;
    int match_count = 0;
    int match_param_indices[100] = { 0 }; // �洢ƥ��Ĳ�����������
    int match_alg_indices[100] = { 0 };   // �洢ƥ����㷨����
    int match_padding_types[100] = { 0 }; // �洢ƥ�����䷽������

    const char* padding_names[] = { "�����", "PKCS#7", "ANSI X.923", "ISO 10126", "ISO/IEC 7816-4", "�����" };

    // ����ALGList�е������㷨����
    for (int algIndex = 0; algIndex < MAXSIZE; algIndex++) {
        if (algList[algIndex].type == ALG_NONE || algList[algIndex].paramALG == NULL) {
            continue;
        }

        // ����㷨�����Ƿ�ƥ��
        if (algList[algIndex].type != algType) {
            continue;
        }

        ParamsItem* params = algList[algIndex].paramALG;
        printf("=== �����㷨: %s ===\n", getAlgName(algList[algIndex].type));

        // �������㷨�����в�������
        for (int paramIndex = 0; paramIndex < params->length; paramIndex++) {
            Params* selectedParam = &params->params[paramIndex];

            // ZUC�㷨��ר����ʾ
            if (algList[algIndex].type == ALG_ZUC) {
                printf("\n--- ZUC ���� %d ---\n", paramIndex);
                printf("��Կ����: %d bits, IV����: %zu bytes\n",
                    getKeyLengthInfo(selectedParam->key_length)->bit_length,
                    selectedParam->iv_length);

                // ZUC����Ҫ��ʾ����ģʽ�����
            }
            else {
                // �����㷨��ԭ����ʾ��ʽ
                printf("\n--- �������� %d ---\n", paramIndex);
                printf("ģʽ: %s, ��Կ����: %d bits, IV����: %zu, ���: %s\n",
                    getModeName(selectedParam->mode),
                    getKeyLengthInfo(selectedParam->key_length)->bit_length,
                    selectedParam->iv_length,
                    selectedParam->ispadding ? "��" : "��");
            }



            /*printf("\n--- �������� %d ---\n", paramIndex);
            printf("ģʽ: %s, ��Կ����: %d bits, IV����: %zu, ���: %s\n",
                getModeName(selectedParam->mode),
                getKeyLengthInfo(selectedParam->key_length)->bit_length,
                selectedParam->iv_length,
                selectedParam->ispadding ? "��" : "��");*/

                // �����Կ�����Ƿ�ƥ��
            int expected_key_len = getKeyLengthInfo(selectedParam->key_length)->bit_length / 8;
            if (key_len != expected_key_len) {
                printf("��Կ���Ȳ�ƥ��(��Ҫ%d�ֽڣ�ʵ��%d�ֽ�)������\n", expected_key_len, key_len);
                continue;
            }

            // ����IV - ֻ�е�������ҪIVʱ�Ŵ���
            uint8_t iv[32] = { 0 };
            size_t iv_len = selectedParam->iv_length;

            bool iv_required = (iv_len > 0);

            if (iv_len) {
                if (iv_len > sizeof(iv)) {
                    printf("IV���ȳ������֧�ֳ��ȣ�����\n");
                    continue;
                }

                if (user_iv_len) {
                    // ʹ���û������IV
                    if (user_iv_len != iv_len) {
                        printf("�û�IV����(%zu)������IV����(%zu)��ƥ�䣬����\n", user_iv_len, iv_len);
                        continue;
                    }
                    memcpy(iv, user_iv, iv_len);
                    printf("ʹ���û������IV: ");
                }
                else {
                    // �û�ѡ������IV����������ҪIV������������
                    printf("������ҪIV���û�δ�ṩ������\n");
                    continue;
                }

                for (size_t i = 0; i < iv_len; i++) {
                    printf("%02x", iv[i]);
                }
                printf("\n");
            }
            else {
                // ���ò���ҪIV����ʹ���û�IVҲ��ʹ��
                printf("���ò���ҪIV\n");
            }

            // ������������׼��

            //BUCHONG



            size_t block_size = selectedParam->blocklength / 8;

            // ȷ����Ҫ���Ե���䷽��
            int padding_options[6] = { 0 }; // 0=�����, 1-5=������䷽��
            int num_padding_options = 0;

            if (selectedParam->ispadding) {
                // ��Ҫ��䣬����������䷽��
                for (int paddingChoice = 1; paddingChoice <= 5; paddingChoice++) {
                    padding_options[num_padding_options++] = paddingChoice;
                }
            }
            else {
                // ����Ҫ��䣬ֻ���������
                padding_options[num_padding_options++] = 0;
            }

            // ��ÿ����䷽�����г���
            for (int padding_idx = 0; padding_idx < num_padding_options; padding_idx++) {
                int paddingChoice = padding_options[padding_idx];
                const char* padding_name = padding_names[paddingChoice];

                printf("  ������䷽��: %s\n", padding_name);

                // ׼�����ݻ�����
                size_t max_padded_len = plaintext_len + (paddingChoice > 0 ? block_size : 0);
                uint8_t* padded_data = (uint8_t*)malloc(max_padded_len);

                if (!padded_data) {
                    printf("�ڴ����ʧ��\n");
                    continue;
                }

                memcpy(padded_data, plaintext_bytes, plaintext_len);
                size_t data_len = plaintext_len;

                // Ӧ�����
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
                        printf("    ��䷽�� %s ʧ��\n", padding_name);
                        free(padded_data);
                        continue;
                    }
                    data_len = new_len;
                    printf("    Ӧ�����ɹ������󳤶�: %zu\n", data_len);
                }

                // ִ�м���
                size_t ciphertext_len = data_len + 32; // ����ռ�
                uint8_t* ciphertext = (uint8_t*)malloc(ciphertext_len);
                uint8_t tag[16] = { 0 };

                if (!ciphertext) {
                    printf("�ڴ����ʧ��\n");
                    free(padded_data);
                    continue;
                }

                int result_len = 0;
                bool encryption_success = true;

                // [���ﱣ��ԭ�еļ��ܴ��벻�䣬����AES��DES��3DES��SM4��ZUC�Ĵ���]
                // ���ڴ��볤�����ƣ�����ʡ�Ծ���ļ���ʵ�ֲ���
                // ʵ�ʴ�����Ӧ�ñ���ԭ�еļ����߼�

                switch (algList[algIndex].type) {
                case ALG_AES: {
                    AES_KEY aes_key;

                    // ����AES��Կ
                    if (aes_set_encrypt_key(&aes_key, key, key_len) != 1) {
                        printf("����AES������Կʧ��\n");
                        encryption_success = false;
                        break;
                    }

                    // ����ģʽѡ��ͬ�ļ��ܺ���
                    switch (selectedParam->mode) {
                    case ECB:
                        if (data_len % AES_BLOCK_SIZE != 0) {
                            printf("ECBģʽ���ݳ��ȱ�����16�ֽڵı���\n");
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
                            printf("CBCģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        aes_cbc_encrypt(&aes_key, iv, padded_data, data_len / AES_BLOCK_SIZE, ciphertext);
                        result_len = data_len;
                        break;

                    case CTR:
                        if (iv_len == 0) {
                            printf("CTRģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        aes_ctr_encrypt(&aes_key, iv, padded_data, data_len, ciphertext);
                        result_len = data_len;
                        break;

                    case GCM:
                        if (iv_len == 0) {
                            printf("GCMģʽ��ҪIV\n");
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
                        printf("��֧�ֵ�AESģʽ\n");
                        encryption_success = false;
                        break;
                    }
                    break;
                }

                case ALG_DES: {
                    // �����Կ����
                    int required_key_len = 8; // DES ��Ҫ 8 �ֽ���Կ

                    if (key_len != required_key_len) {
                        printf("��Կ���Ȳ�ƥ��(��Ҫ%d�ֽڣ�ʵ��%d�ֽ�)\n", required_key_len, key_len);
                        encryption_success = false;
                        break;
                    }

                    // ����ģʽѡ��ͬ�ļ��ܺ���
                    switch (selectedParam->mode) {
                    case ECB:
                        if (data_len % DES_BLOCK_SIZE != 0) {
                            printf("ECBģʽ���ݳ��ȱ�����8�ֽڵı���\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_ecb_encrypt(key, padded_data, data_len, ciphertext);
                        if (result_len < 0) {
                            printf("DES ECB����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    case CBC:
                        if (iv_len == 0) {
                            printf("CBCģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_cbc_encrypt(key, iv, padded_data, data_len, ciphertext);
                        if (result_len < 0) {
                            printf("DES CBC����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    case CFB:
                        if (iv_len == 0) {
                            printf("CFBģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_cfb_encrypt(key, iv, padded_data, data_len,
                            ciphertext, selectedParam->feedback_size);
                        if (result_len < 0) {
                            printf("DES CFB����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    case OFB:
                        if (iv_len == 0) {
                            printf("OFBģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_ofb_encrypt(key, iv, padded_data, data_len, ciphertext);
                        if (result_len < 0) {
                            printf("DES OFB����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    case CTR:
                        if (iv_len == 0) {
                            printf("CTRģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = des_ctr_encrypt(key, iv, padded_data, data_len, ciphertext);
                        if (result_len < 0) {
                            printf("DES CTR����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    default:
                        printf("��֧�ֵ�DESģʽ\n");
                        encryption_success = false;
                        break;
                    }
                    break;
                }

                case ALG_3DES: {
                    // �����Կ����
                    int required_key_len;
                    if (selectedParam->key_length == KEYLEN_3DES_2KEY) {
                        required_key_len = 16; // 2-key 3DES ��Ҫ 16 �ֽ���Կ
                    }
                    else {
                        required_key_len = 24; // 3-key 3DES ��Ҫ 24 �ֽ���Կ
                    }

                    if (key_len != required_key_len) {
                        printf("��Կ���Ȳ�ƥ��(��Ҫ%d�ֽڣ�ʵ��%d�ֽ�)\n", required_key_len, key_len);
                        encryption_success = false;
                        break;
                    }

                    // ����ģʽѡ��ͬ�ļ��ܺ���
                    switch (selectedParam->mode) {
                    case ECB:
                        if (data_len % DES_BLOCK_SIZE != 0) {
                            printf("ECBģʽ���ݳ��ȱ�����8�ֽڵı���\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_ecb_encrypt(key, padded_data, data_len, ciphertext, required_key_len);
                        if (result_len < 0) {
                            printf("3DES ECB����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    case CBC:
                        if (iv_len == 0) {
                            printf("CBCģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_cbc_encrypt(key, iv, padded_data, data_len, ciphertext, required_key_len);
                        if (result_len < 0) {
                            printf("3DES CBC����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    case CFB:
                        if (iv_len == 0) {
                            printf("CFBģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_cfb_encrypt(key, iv, padded_data, data_len,
                            ciphertext, selectedParam->feedback_size, required_key_len);
                        if (result_len < 0) {
                            printf("3DES CFB����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    case OFB:
                        if (iv_len == 0) {
                            printf("OFBģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_ofb_encrypt(key, iv, padded_data, data_len, ciphertext, required_key_len);
                        if (result_len < 0) {
                            printf("3DES OFB����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    case CTR:
                        if (iv_len == 0) {
                            printf("CTRģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        result_len = tdes_ctr_encrypt(key, iv, padded_data, data_len, ciphertext, required_key_len);
                        if (result_len < 0) {
                            printf("3DES CTR����ʧ��\n");
                            encryption_success = false;
                        }
                        break;

                    default:
                        printf("��֧�ֵ�3DESģʽ\n");
                        encryption_success = false;
                        break;
                    }
                    break;
                }
                case ALG_SM4: {
                    sm4_context ctx;

                    // ���ü�����Կ
                    sm4_setkey_enc(&ctx, key);

                    // ����ģʽѡ��ͬ�ļ��ܺ���
                    switch (selectedParam->mode) {
                    case ECB:
                        sm4_crypt_ecb(&ctx, SM4_ENCRYPT, data_len, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    case CBC:
                        if (iv_len == 0) {
                            printf("CBCģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        sm4_crypt_cbc(&ctx, SM4_ENCRYPT, data_len, iv, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    case CFB:
                        if (iv_len == 0) {
                            printf("CFBģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        sm4_crypt_cfb(&ctx, SM4_ENCRYPT, data_len, iv, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    case OFB:
                        if (iv_len == 0) {
                            printf("OFBģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        sm4_crypt_ofb(&ctx, data_len, iv, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    case CTR:
                        if (iv_len == 0) {
                            printf("CTRģʽ��ҪIV\n");
                            encryption_success = false;
                            break;
                        }
                        sm4_crypt_ctr(&ctx, data_len, iv, padded_data, ciphertext);
                        result_len = data_len;
                        break;

                    default:
                        printf("��֧�ֵ�SM4ģʽ\n");
                        encryption_success = false;
                        break;
                    }
                    break;
                }

                            // ���������� ZUC �Ĵ���
                case ALG_ZUC: {
                    printf("����ʹ��ZUC�㷨���м���...\n");

                    // �����Կ����
                    if (key_len != 16 && key_len != 32) {
                        printf("ZUC�㷨ֻ֧��16�ֽ�(ZUC-128)��32�ֽ�(ZUC-256)��Կ\n");
                        encryption_success = false;
                        break;
                    }

                    // ���IV����
                    if (iv_len == 0) {
                        printf("ZUC�㷨��ҪIV\n");
                        encryption_success = false;
                        break;
                    }

                    // ZUC�������룬����Ҫ��䣬ֱ��ʹ��ԭʼ����
                    uint8_t* zuc_plaintext = plaintext_bytes;
                    size_t zuc_data_len = plaintext_len;

                    // ִ��ZUC����
                    if (key_len == 16) {
                        // ZUC-128
                        if (iv_len != 16) {
                            printf("ZUC-128��Ҫ16�ֽ�IV\n");
                            encryption_success = false;
                            break;
                        }
                        zuc128_encrypt(key, iv, zuc_plaintext, zuc_data_len, ciphertext);
                        result_len = zuc_data_len;
                    }
                    else {
                        // ZUC-256
                        if (iv_len != 16 && iv_len != 25) {
                            printf("ZUC-256��Ҫ16�ֽڻ�25�ֽ�IV\n");
                            encryption_success = false;
                            break;
                        }
                        zuc256_encrypt(key, iv, iv_len, zuc_plaintext, zuc_data_len, ciphertext);
                        result_len = zuc_data_len;
                    }

                    printf("ZUC������ɣ��������: %d\n", result_len);
                    break;
                }
                default:
                    encryption_success = false;
                    break;
                }

                if (!encryption_success || result_len <= 0) {
                    printf("    ����ʧ��\n");
                    free(ciphertext);
                    free(padded_data);
                    continue;
                }

                // �Ƚ�����
                bool match = (result_len == (int)userCipher_len);
                if (match) {
                    for (int i = 0; i < result_len; i++) {
                        if (ciphertext[i] != userCipher_bytes[i]) {
                            match = false;
                            break;
                        }
                    }
                }

                // ������ܽ��
                char result_hex[4096] = { 0 };
                bytes2hex(ciphertext, result_len, result_hex);
                printf("    ���ܽ��: %s\n", result_hex);
                printf("    �û�����: %s\n", userCipherHex);

                if (match) {
                    printf("    *** ƥ��ɹ���***\n");

                    // �洢ƥ���������Ϣ
                    match_param_indices[match_count] = paramIndex;
                    match_alg_indices[match_count] = algIndex;
                    match_padding_types[match_count] = paddingChoice;
                    match_count++;
                    found_match = true;

                    // ��¼��䷽����Ϣ������������
                    strncpy(selectedParam->padding_name, padding_name, sizeof(selectedParam->padding_name) - 1);
                    selectedParam->padding_name[sizeof(selectedParam->padding_name) - 1] = '\0';
                }
                else {
                    printf("    ��ƥ��\n");
                }

                free(ciphertext);
                free(padded_data);

                // ����ҵ���ƥ�䣬���Լ��������������ã��������˳�
                // ���������ҵ����п��ܵ�ƥ������
            }
        }
    }

    // ��ʾ����ƥ�����������
    if (found_match) {
        printf("\n=== ƥ�������� ===\n");
        printf("���ҵ� %d ��ƥ��Ĳ�������:\n\n", match_count);

        for (int i = 0; i < match_count; i++) {
            int algIndex = match_alg_indices[i];
            int paramIndex = match_param_indices[i];
            int paddingType = match_padding_types[i];

            ParamsItem* params = algList[algIndex].paramALG;
            Params* selectedParam = &params->params[paramIndex];

            printf("ƥ������ %d:\n", i + 1);
            printf("====================\n");
            if (algList[algIndex].type == ALG_ZUC) {
                // ZUC�㷨��ר����ʾ
                printf("�㷨: ZUC (�������㷨)\n");
                printf("��Կ����: %d bits\n", getKeyLengthInfo(selectedParam->key_length)->bit_length);
                printf("IV����: %zu bytes\n", selectedParam->iv_length);

                // ��ʾZUC�汾��Ϣ
                if (getKeyLengthInfo(selectedParam->key_length)->bit_length == 128) {
                    printf("�㷨�汾: ZUC-128\n");
                }
                else {
                    printf("�㷨�汾: ZUC-256\n");
                }

                printf("������ʽ: ��������Կ������\n");
            }
            else {
                // �����㷨����ʾ
                printf("�㷨: %s\n", getAlgName(algList[algIndex].type));
                printf("����ģʽ: %s\n", getModeName(selectedParam->mode));
                printf("��Կ����: %d bits\n", getKeyLengthInfo(selectedParam->key_length)->bit_length);
                printf("���鳤��: %lu bits\n", selectedParam->blocklength);
                printf("IV����: %zu bytes\n", selectedParam->iv_length);
                printf("���: %s\n", selectedParam->ispadding ? "��" : "��");
                if (selectedParam->ispadding) {
                    printf("���õ���䷽��: %s\n", padding_names[paddingType]);
                }
            }

            printf("\n��������:\n");
            printf("����: %s\n", plaintextHex);
            printf("��Կ: %s\n", keyHex);

            if (selectedParam->iv_length > 0 && user_iv_len > 0) {
                printf("IV: ");
                for (size_t j = 0; j < selectedParam->iv_length; j++) {
                    printf("%02x", user_iv[j]);
                }
                printf(" (�û��ṩ)\n");
            }

            printf("�û�����: %s\n", userCipherHex);
            printf("\n��֤���: ƥ��ɹ�\n");
            printf("====================\n\n");
        }
    }
    else {
        printf("\n������: �����в��������У�û���ҵ�ƥ��ļ��ܽ��\n");
        // ��ʾ����ԭ��ͽ���...
    }
}


void verify_encryption(ALGList algList) {
    printf("\n=== ������֤ ===\n");

    // ѡ���㷨
    printf("��У����㷨���\n");
    printf("1. �Գ������㷨\n");
    printf("2. �����Ӵ��㷨\n");
    printf("3. ��Ϣ�����루MAC���㷨\n");
    printf("��ѡ��У�����(1-3): ");
    int verifyChoice;
    scanf("%d", &verifyChoice);

    if (verifyChoice < 1 || verifyChoice > 3) {
        printf("��Ч��У�����ѡ��\n");
        return;
    }

    switch (verifyChoice) {
    case 1:
        verify_symmetric_encryption(algList);
        break;
    case 2: // �����Ӵ��㷨
        printf("�����Ӵ��㷨���ܴ�����\n");
        break;

    case 3: // ��Ϣ�������㷨
        printf("��Ϣ�������㷨���ܴ�����\n");
        break;
    }
}

void manage_parameters(ALGList algList) {
    int choice;
    do {
        printf("\n=== ���������� ===\n");
        printf("1. �鿴��ǰ������\n");
        printf("2. �������㷨\n");
        printf("3. ɾ���㷨\n");
        printf("4. �����²���\n");
        printf("5. ɾ������\n");
        printf("6. ���浽�ļ�\n");
        printf("0. �������˵�\n");
        printf("��ѡ�����: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
        case 1:
            printf("\n��ǰ������:\n");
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
        case 0:
            return;
        default:
            printf("��Ч��ѡ��\n");
        }
    } while (1);
}

int main() {
    ALGList algList;
    initALGListWithPresets(algList); // ʹ���µ�Ԥ������

    int choice;
    do {
        print_menu();
        printf("��ѡ�����: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
        case 1:
            // ��������������
            manage_parameters(algList);
            break;
        case 2:
            // ������֤����
            verify_encryption(algList);
            break;
        case 3:
            printf("�˳�����\n");
            break;
        default:
            printf("��Ч��ѡ��\n");
        }
    } while (choice != 3);

    // ������Դ
    freeALGList(algList);
    return 0;
}