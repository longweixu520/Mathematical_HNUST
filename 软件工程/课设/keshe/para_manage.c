#define _CRT_SECURE_NO_WARNINGS

//===参数管理相关函数===
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <gmssl/aes.h>
#include <gmssl/rand.h>
#include <gmssl/error.h>

#include "include/filling.h"
#include "include/format.h"
#include "include/verification.h"


// 获取算法信息
AlgorithmInfo* getAlgorithmInfo(AlgorithmType type) {
    if (type >= 0 && type < ALG_COUNT) {
        return &g_algorithmInfos[type];
    }
    return NULL;
}

// 获取密码模式信息
CipherModeInfo* getCipherModeInfo(CipherMode mode) {
    if (mode >= 0 && mode < COUNT) {
        return &g_cipherModeInfos[mode];
    }
    return NULL;
}

// 获取密钥长度信息
KeyLengthInfo* getKeyLengthInfo(KeyLength length) {
    if (length >= 0 && length < KEYLEN_COUNT) {
        return &g_keyLengthInfos[length];
    }
    return NULL;
}

// 添加新的算法类型(示例函数)
bool addAlgorithmType(AlgorithmType type, const char* name, bool supported) {
    if (type < 0 || type >= ALG_COUNT) {
        return false; // 无效的算法类型
    }

    strcpy(g_algorithmInfos[type].name, name);
    g_algorithmInfos[type].supported = supported;
    return true;
}

// 添加新的密码模式(示例函数)
bool addCipherMode(CipherMode mode, const char* name, bool supported) {
    if (mode < 0 || mode >= COUNT) {
        return false; // 无效的密码模式
    }

    strcpy(g_cipherModeInfos[mode].name, name);
    g_cipherModeInfos[mode].supported = supported;
    return true;
}

// 添加新的密钥长度(示例函数)
bool addKeyLength(KeyLength length, const char* name, int bit_length, bool supported) {
    if (length < 0 || length >= KEYLEN_COUNT) {
        return false; // 无效的密钥长度
    }

    strcpy(g_keyLengthInfos[length].name, name);
    g_keyLengthInfos[length].bit_length = bit_length;
    g_keyLengthInfos[length].supported = supported;
    return true;
}

// 创建Params结构体
Params createParams(AlgorithmType alg, KeyLength keylen, CipherMode mode, size_t iv_len,
    size_t counter_len, size_t tag_len, BlockSize fb_size, bool padding_flag) {
    Params p;
    p.key_length = keylen;
    p.mode = mode;
    p.iv_length = iv_len;
    p.counter_length = counter_len;
    p.tag_length = tag_len;
    p.feedback_size = fb_size;
    p.ispadding = padding_flag;

    // 根据算法设置块长度
    if (alg == ALG_AES || alg == ALG_SM4) {
        p.blocklength = 128;
    }
    else if (alg == ALG_DES || alg == ALG_3DES) {
        p.blocklength = 64;
    }
    else if (alg == ALG_ZUC) {
        p.blocklength = 0;  // ZUC是流密码，块长度为0
        p.ispadding = false; // 流密码不需要填充
        p.iv_length = (keylen == KEYLEN_AES_128) ? 16 : 25; // 根据密钥长度设置IV长度
    }
    else {
        p.blocklength = 0;  // 默认值为0表示无效
    }

    return p;
}

// 初始化ParamsItem
void initParamsItem(ParamsItem* item) {
    if (!item) return;
    item->length = 0;
    item->listsize = MAX_PARAMS;
    item->params = (Params*)malloc(item->listsize * sizeof(Params));
    if (!item->params) {
        fprintf(stderr, "Memory allocation failed for ParamsItem\n");
        exit(EXIT_FAILURE);
    }
    memset(item->params, 0, item->listsize * sizeof(Params));
}

// 释放ParamsItem内存
void freeParamsItem(ParamsItem* item) {
    if (!item) return;
    if (item->params) {
        free(item->params);
        item->params = NULL;
    }
    item->length = 0;
    item->listsize = 0;
}

// 向ParamsItem添加参数
bool addParamsItem(ParamsItem* item, Params param) {
    if (!item) return false;

    if (item->length >= item->listsize) {
        int new_listsize = item->listsize * 2;
        Params* new_params = (Params*)realloc(item->params, new_listsize * sizeof(Params));
        if (!new_params) {
            fprintf(stderr, "Memory reallocation failed\n");
            return false;
        }
        item->params = new_params;
        item->listsize = new_listsize;
    }

    item->params[item->length++] = param;
    return true;
}

// 设置算法参数
bool setAlgorithmParams(ALGList list, int index, AlgorithmType alg, ParamsItem* paramList) {
    if (index < 0 || index >= MAXSIZE) return false;
    list[index].type = alg;
    list[index].paramALG = paramList;
    return true;
}

// 获取模式名称
const char* getModeName(CipherMode mode) {
    switch (mode) {
    case ECB: return "ECB";
    case CBC: return "CBC";
    case CFB: return "CFB";
    case OFB: return "OFB";
    case CTR: return "CTR";
    case GCM: return "GCM";
    default: return "UNKNOWN";
    }
}

// 打印单个参数项
void PrintOneParamsItem(const ParamsItem* item) {
    if (!item) return;
    printf("参数数量: %d\n", item->length);
    for (int i = 0; i < item->length; ++i) {
        const Params* p = &item->params[i];
        printf(" [%d] BLK: %3lu bits, KeyLen: %lu bits, Mode: %-4s, IV: %2lu, CTR: %2lu, TAG: %2lu, FB: %2lu, Padding: %s\n",
            i,
            (unsigned long)p->blocklength,
            (unsigned long)getKeyLengthInfo(p->key_length)->bit_length,
            getModeName(p->mode),
            (unsigned long)p->iv_length,
            (unsigned long)p->counter_length,
            (unsigned long)p->tag_length,
            (unsigned long)p->feedback_size,
            p->ispadding ? "Yes" : "No");
    }
}

// 获取算法名称
const char* getAlgName(AlgorithmType alg) {
    if (alg >= 0 && alg < ALG_COUNT) {
        return g_algorithmInfos[alg].name;
    }
    return "UNKNOWN";
}

// 打印算法列表
void PrintALGList(const ALGList list) {
    for (int i = 0; i < MAXSIZE; ++i) {
        if (list[i].type != ALG_NONE && list[i].paramALG != NULL) {
            printf("=== Algorithm [%d]: %s ===\n", i, getAlgName(list[i].type));
            PrintOneParamsItem(list[i].paramALG);
            printf("\n");
        }
    }
}

// 根据算法名称获取参数项
ParamsItem* getParamsItemByAlgName(const ALGList list, AlgorithmType algName) {
    for (int i = 0; i < MAXSIZE; ++i) {
        if (list[i].type == algName && list[i].paramALG != NULL) {
            return list[i].paramALG;
        }
    }
    return NULL;
}

// 添加算法到ALGList
bool addAlgorithm(ALGList list, AlgorithmType algName, ParamsItem* paramList) {
    if (!list || !paramList) return false;

    for (int i = 0; i < MAXSIZE; ++i) {
        if (list[i].type == algName) {
            freeParamsItem(list[i].paramALG);
            list[i].paramALG = paramList;
            return true;
        }
    }

    for (int i = 0; i < MAXSIZE; ++i) {
        if (list[i].type == ALG_NONE) {
            list[i].type = algName;
            list[i].paramALG = paramList;
            return true;
        }
    }

    fprintf(stderr, "算法列表已满，无法添加新算法\n");
    return false;
}

// 释放ALGList内存
void freeALGList(ALGList list) {
    for (int i = 0; i < MAXSIZE; ++i) {
        if (list[i].paramALG) {
            freeParamsItem(list[i].paramALG);
            list[i].paramALG = NULL;
        }
        list[i].type = ALG_NONE;
    }
}

// 修改saveAlgorithmsToFile函数以处理特殊标记
bool saveAlgorithmsToFile(const ALGList list, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "无法打开文件 %s 进行写入\n", filename);
        return false;
    }

    // 表头
    fprintf(file, "%-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s\n",
        "名称", "分组长度", "密钥长度", "工作模式", "IV", "Counter", "S", "A", "tag", "是否数据填充");

    for (int i = 0; i < MAXSIZE; ++i) {
        if (list[i].type != ALG_NONE && list[i].paramALG != NULL) {
            // 特殊处理ZUC算法
            const char* algName;
            if (list[i].type == -2) {
                algName = "ZUC";
            }
            else {
                algName = getAlgName(list[i].type);
            }

            ParamsItem* params = list[i].paramALG;

            for (int j = 0; j < params->length; ++j) {
                Params* p = &params->params[j];
                fprintf(file, "%-10s %-10d %-10d %-10s %-10lu %-10lu %-10lu %-10lu %-10lu %-10s\n",
                    algName,
                    p->blocklength,
                    p->key_length,
                    getModeName(p->mode),
                    (unsigned long)p->iv_length,
                    (unsigned long)p->counter_length,
                    (unsigned long)p->feedback_size,
                    (unsigned long)p->tag_length,
                    (unsigned long)getKeyLengthInfo(p->key_length)->bit_length,
                    p->ispadding ? "是" : "否");
            }
        }
    }

    fclose(file);
    printf("算法信息已保存到文件: %s\n", filename);
    return true;
}

// 从文件加载算法信息
bool loadAlgorithmsFromFile(ALGList list, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "无法打开文件 %s 进行读取\n", filename);
        return false;
    }

    // 清空现有列表
    freeALGList(list);

    char line[512];
    char algName[20];
    int key_length, mode, blocklength, padding;
    size_t iv_length, counter_length, tag_length, feedback_size;

    // 跳过标题行
    while (fgets(line, sizeof(line), file) && line[0] == '#');

    while (fgets(line, sizeof(line), file)) {
        // 跳过注释行
        if (line[0] == '#') continue;

        // 解析行
        if (sscanf(line, "%19[^,],%d,%d,%d,%lu,%lu,%lu,%lu,%d",
            algName, &key_length, &mode, &blocklength,
            &iv_length, &counter_length, &tag_length,
            &feedback_size, &padding) == 9) {

            // 确定算法类型
            AlgorithmType alg = ALG_NONE;
            if (strcmp(algName, "AES") == 0) alg = ALG_AES;
            else if (strcmp(algName, "SM4") == 0) alg = ALG_SM4;
            else if (strcmp(algName, "DES") == 0) alg = ALG_DES;
            else if (strcmp(algName, "TDES") == 0) alg = ALG_3DES;

            if (alg == ALG_NONE) continue;

            // 检查是否已有该算法的参数列表
            ParamsItem* params = getParamsItemByAlgName(list, alg);
            if (!params) {
                // 创建新的参数列表
                params = (ParamsItem*)malloc(sizeof(ParamsItem));
                initParamsItem(params);
                addAlgorithm(list, alg, params);
            }

            // 创建并添加参数
            Params param = {
                .blocklength = blocklength,
                .key_length = (KeyLength)key_length,
                .mode = (CipherMode)mode,
                .iv_length = iv_length,
                .counter_length = counter_length,
                .tag_length = tag_length,
                .feedback_size = feedback_size,
                .ispadding = (padding != 0)
            };

            addParamsItem(params, param);
        }
    }

    fclose(file);
    printf("已从文件 %s 加载算法信息\n", filename);
    return true;
}

// 添加新算法的示例函数
bool addNewAlgorithm(ALGList list, AlgorithmType algType, const char* algName) {
    // 检查算法类型是否有效
    if (algType < 0 || algType >= ALG_COUNT) {
        fprintf(stderr, "无效的算法类型\n");
        return false;
    }

    // 检查算法是否已存在
    for (int i = 0; i < MAXSIZE; ++i) {
        if (list[i].type == algType) {
            fprintf(stderr, "算法 %s 已存在\n", getAlgName(algType));
            return false;
        }
    }

    // 更新算法信息
    addAlgorithmType(algType, algName, true);

    // 创建参数列表
    ParamsItem* params = (ParamsItem*)malloc(sizeof(ParamsItem));
    initParamsItem(params);

    // 添加算法到列表
    return addAlgorithm(list, algType, params);
}

void save_parameters_to_file(ALGList algList) {
    printf("请输入要保存的文件名: ");
    char filename[256];
    scanf("%255s", filename);

    if (saveAlgorithmsToFile(algList, filename)) {
        printf("参数表已成功保存到 %s\n", filename);
    }
    else {
        printf("保存失败\n");
    }
}

void load_parameters_from_file(ALGList algList) {
    printf("请输入要加载的文件名: ");
    char filename[256];
    scanf("%255s", filename);

    if (loadAlgorithmsFromFile(algList, filename)) {
        printf("参数表已成功从 %s 加载\n", filename);
    }
    else {
        printf("加载失败\n");
    }
}

void add_new_algorithm(ALGList algList) {
    printf("请输入要添加的算法名称: ");
    char algName[20];
    scanf("%19s", algName);

    // 查找空位置
    int index = -1;
    for (int i = 0; i < MAXSIZE; ++i) {
        if (algList[i].type == ALG_NONE) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("算法列表已满，无法添加\n");
        return;
    }

    // 创建参数列表
    ParamsItem* params = (ParamsItem*)malloc(sizeof(ParamsItem));
    initParamsItem(params);

    // 设置算法类型
    if (strcmp(algName, "AES") == 0) {
        algList[index].type = ALG_AES;
    }
    else if (strcmp(algName, "SM4") == 0) {
        algList[index].type = ALG_SM4;
    }
    else if (strcmp(algName, "DES") == 0) {
        algList[index].type = ALG_DES;
    }
    else if (strcmp(algName, "3DES") == 0) {
        algList[index].type = ALG_3DES;
    }
    else {
        // 自定义算法
        algList[index].type = -2; // 特殊标记
    }

    algList[index].paramALG = params;
    printf("算法 %s 已成功添加\n", algName);
}

void delete_algorithm(ALGList algList) {
    printf("请输入要删除的算法名称: ");
    char algName[20];
    scanf("%19s", algName);

    AlgorithmType algType = ALG_NONE;
    if (strcmp(algName, "AES") == 0) algType = ALG_AES;
    else if (strcmp(algName, "SM4") == 0) algType = ALG_SM4;
    else if (strcmp(algName, "DES") == 0) algType = ALG_DES;
    else if (strcmp(algName, "3DES") == 0) algType = ALG_3DES;
    else algType = -2; // 自定义算法

    bool found = false;
    for (int i = 0; i < MAXSIZE; ++i) {
        if (algList[i].type == algType) {
            freeParamsItem(algList[i].paramALG);
            algList[i].type = ALG_NONE;
            algList[i].paramALG = NULL;
            found = true;
            break;
        }
    }

    if (found) {
        printf("算法 %s 已成功删除\n", algName);
    }
    else {
        printf("未找到算法 %s\n", algName);
    }
}

void add_new_parameter(ALGList algList) {
    printf("请输入要添加参数的算法名称: ");
    char algName[20];
    scanf("%19s", algName);

    AlgorithmType algType = ALG_NONE;
    if (strcmp(algName, "AES") == 0) algType = ALG_AES;
    else if (strcmp(algName, "SM4") == 0) algType = ALG_SM4;
    else if (strcmp(algName, "DES") == 0) algType = ALG_DES;
    else if (strcmp(algName, "3DES") == 0) algType = ALG_3DES;
    else algType = -2; // 自定义算法

    // 查找算法
    ParamsItem* params = NULL;
    for (int i = 0; i < MAXSIZE; ++i) {
        if (algList[i].type == algType) {
            params = algList[i].paramALG;
            break;
        }
    }

    if (!params) {
        printf("未找到算法 %s\n", algName);
        return;
    }

    // 输入参数配置
    int bitLen, modeInt, blkLen, padInt;
    size_t ivLen, ctrLen, tagLen, fbSize;
    char modeStr[10];

    printf("请输入密钥长度（bit，例如 128/192/256）: ");
    scanf("%d", &bitLen);

    printf("请输入工作模式（ECB/CBC/CFB/OFB/CTR/GCM）: ");
    scanf("%s", modeStr);

    // 转换字符串模式为 CipherMode 枚举
    CipherMode mode = ECB;
    if (strcmp(modeStr, "CBC") == 0) mode = CBC;
    else if (strcmp(modeStr, "CFB") == 0) mode = CFB;
    else if (strcmp(modeStr, "OFB") == 0) mode = OFB;
    else if (strcmp(modeStr, "CTR") == 0) mode = CTR;
    else if (strcmp(modeStr, "GCM") == 0) mode = GCM;

    printf("请输入 IV 长度（字节）: ");
    scanf("%lu", &ivLen);
    printf("请输入 Counter 长度（字节）: ");
    scanf("%lu", &ctrLen);
    printf("请输入 Tag 长度（字节）: ");
    scanf("%lu", &tagLen);
    printf("请输入 Feedback 块大小（bit）: ");
    scanf("%lu", &fbSize);
    printf("是否使用填充（1 是 / 0 否）: ");
    scanf("%d", &padInt);

    // 将密钥长度转为 KeyLength 枚举（尝试匹配）
    KeyLength keyLenEnum = KEYLEN_NONE;
    for (int i = 0; i < KEYLEN_COUNT; ++i) {
        if (getKeyLengthInfo((KeyLength)i)->bit_length == bitLen) {
            keyLenEnum = (KeyLength)i;
            break;
        }
    }

    // 创建参数项
    Params param = createParams(
        algType,
        keyLenEnum,
        mode,
        ivLen,
        ctrLen,
        tagLen,
        (BlockSize)fbSize,
        padInt != 0
    );

    addParamsItem(params, param);
    printf("已成功为算法 %s 添加新参数配置\n", algName);
}

void delete_parameter(ALGList algList) {
    printf("请输入要删除参数的算法名称: ");
    char algName[20];
    scanf("%19s", algName);

    AlgorithmType algType = ALG_NONE;
    if (strcmp(algName, "AES") == 0) algType = ALG_AES;
    else if (strcmp(algName, "SM4") == 0) algType = ALG_SM4;
    else if (strcmp(algName, "DES") == 0) algType = ALG_DES;
    else if (strcmp(algName, "3DES") == 0) algType = ALG_3DES;
    else algType = -2; // 自定义算法

    // 查找算法
    ParamsItem* params = NULL;
    int algIndex = -1;
    for (int i = 0; i < MAXSIZE; ++i) {
        if (algList[i].type == algType) {
            params = algList[i].paramALG;
            algIndex = i;
            break;
        }
    }

    if (!params || params->length == 0) {
        printf("未找到算法 %s 或其参数列表为空\n", algName);
        return;
    }

    printf("\n当前参数配置:\n");
    PrintOneParamsItem(params);

    printf("请输入要删除的参数索引(0-%d): ", params->length - 1);
    int paramIndex;
    scanf("%d", &paramIndex);

    if (paramIndex < 0 || paramIndex >= params->length) {
        printf("无效的参数索引\n");
        return;
    }

    // 移动参数以覆盖要删除的参数
    for (int i = paramIndex; i < params->length - 1; i++) {
        params->params[i] = params->params[i + 1];
    }
    params->length--;

    printf("已成功删除算法 %s 的第 %d 个参数配置\n", algName, paramIndex);
}

void initALGListWithPresets(ALGList list) {
    for (int i = 0; i < MAXSIZE; ++i) {
        list[i].type = ALG_NONE;
        list[i].paramALG = NULL;
    }

    // ==================== AES 参数配置 ====================
    ParamsItem* aesParams = (ParamsItem*)malloc(sizeof(ParamsItem));
    initParamsItem(aesParams);

    // AES-128 (密钥长度枚举值1)
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, ECB, 0, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, ECB, 0, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, CBC, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, CBC, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, CFB, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, CFB, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, OFB, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, OFB, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, CTR, 0, 16, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, CTR, 0, 16, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_128, GCM, 0, 0, 0, BLOCK_128, false));

    // AES-192 (密钥长度枚举值2)
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, ECB, 0, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, ECB, 0, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, CBC, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, CBC, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, CFB, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, CFB, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, OFB, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, OFB, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, CTR, 0, 16, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, CTR, 0, 16, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_192, GCM, 0, 0, 0, BLOCK_128, false));

    // AES-256 (密钥长度枚举值3)
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, ECB, 0, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, ECB, 0, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, CBC, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, CBC, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, CFB, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, CFB, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, OFB, 16, 0, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, OFB, 16, 0, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, CTR, 0, 16, 0, BLOCK_128, false));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, CTR, 0, 16, 0, BLOCK_128, true));
    addParamsItem(aesParams, createParams(ALG_AES, KEYLEN_AES_256, GCM, 0, 0, 0, BLOCK_128, false));

    setAlgorithmParams(list, ALG_AES, ALG_AES, aesParams);

    // ==================== SM4 参数配置 ====================
    ParamsItem* sm4Params = (ParamsItem*)malloc(sizeof(ParamsItem));
    initParamsItem(sm4Params);

    // SM4-128 (密钥长度枚举值4)
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, ECB, 0, 0, 0, BLOCK_128, true));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, ECB, 0, 0, 0, BLOCK_128, false));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, CBC, 16, 0, 0, BLOCK_128, true));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, CBC, 16, 0, 0, BLOCK_128, false));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, CFB, 16, 0, 0, BLOCK_128, true));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, CFB, 16, 0, 0, BLOCK_128, false));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, OFB, 16, 0, 0, BLOCK_128, true));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, OFB, 16, 0, 0, BLOCK_128, false));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, CTR, 0, 16, 0, BLOCK_128, false));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, CTR, 0, 16, 0, BLOCK_128, true));
    addParamsItem(sm4Params, createParams(ALG_SM4, KEYLEN_SM4, GCM, 0, 0, 0, BLOCK_128, false));

    setAlgorithmParams(list, ALG_SM4, ALG_SM4, sm4Params);

    // ==================== DES 参数配置 ====================
    ParamsItem* desParams = (ParamsItem*)malloc(sizeof(ParamsItem));
    initParamsItem(desParams);


    //// GCM模式需要认证标签，但您的代码中未实现GCM，建议暂时移除或注释
    // addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, GCM, 12, 0, 16, BLOCK_64, false));
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, ECB, 0, 0, 0, BLOCK_64, true));
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, ECB, 0, 0, 0, BLOCK_64, false));
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, CBC, 8, 0, 0, BLOCK_64, true));
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, CBC, 8, 0, 0, BLOCK_64, false));
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, CFB, 8, 8, 0, BLOCK_64, true));  // CFB需要反馈大小
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, CFB, 8, 8, 0, BLOCK_64, false));
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, OFB, 8, 0, 0, BLOCK_64, true));
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, OFB, 8, 0, 0, BLOCK_64, false));
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, CTR, 8, 8, 0, BLOCK_64, false));  // CTR需要nonce/IV
    addParamsItem(desParams, createParams(ALG_DES, KEYLEN_DES, CTR, 8, 8, 0, BLOCK_64, true));
    setAlgorithmParams(list, ALG_DES, ALG_DES, desParams);

    // ==================== 3DES 参数配置 ====================
    ParamsItem* tdesParams = (ParamsItem*)malloc(sizeof(ParamsItem));
    initParamsItem(tdesParams);

    // 3DES-112 (2-key, 密钥长度枚举值6) - 16字节密钥
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, ECB, 0, 0, 0, BLOCK_64, true));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, ECB, 0, 0, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, CBC, 8, 0, 0, BLOCK_64, true));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, CBC, 8, 0, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, CFB, 8, 8, 0, BLOCK_64, true));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, CFB, 8, 8, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, OFB, 8, 0, 0, BLOCK_64, true));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, OFB, 8, 0, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, CTR, 8, 8, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, CTR, 8, 8, 0, BLOCK_64, true));
    // addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_2KEY, GCM, 12, 0, 16, BLOCK_64, false));

    // 3DES-168 (3-key, 密钥长度枚举值7) - 24字节密钥
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, ECB, 0, 0, 0, BLOCK_64, true));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, ECB, 0, 0, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, CBC, 8, 0, 0, BLOCK_64, true));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, CBC, 8, 0, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, CFB, 8, 8, 0, BLOCK_64, true));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, CFB, 8, 8, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, OFB, 8, 0, 0, BLOCK_64, true));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, OFB, 8, 0, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, CTR, 8, 8, 0, BLOCK_64, false));
    addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, CTR, 8, 8, 0, BLOCK_64, true));
    // addParamsItem(tdesParams, createParams(ALG_3DES, KEYLEN_3DES_3KEY, GCM, 12, 0, 16, BLOCK_64, false));

    setAlgorithmParams(list, ALG_3DES, ALG_3DES, tdesParams);

    // ==================== ZUC 参数配置 ====================

    ParamsItem* zucParams = (ParamsItem*)malloc(sizeof(ParamsItem));
    initParamsItem(zucParams);

    // ZUC-128 (使用ECB作为占位符模式，但实际为流密码)
    addParamsItem(zucParams, createParams(ALG_ZUC, KEYLEN_AES_128, ECB, 0, 0, 0, 0, false));

    // ZUC-256 (使用ECB作为占位符模式，但实际为流密码)
    addParamsItem(zucParams, createParams(ALG_ZUC, KEYLEN_AES_256, ECB, 0, 0, 0, 0, false));

    setAlgorithmParams(list, ALG_ZUC, ALG_ZUC, zucParams);



    /*printf("预设参数配置初始化完成！\n");
    printf("AES配置数: %d\n", aesParams->length);
    printf("SM4配置数: %d\n", sm4Params->length);
    printf("DES配置数: %d\n", desParams->length);
    printf("3DES配置数: %d\n", tdesParams->length);
    printf("ZUC配置数: %d\n", zucParams->length);*/
}
