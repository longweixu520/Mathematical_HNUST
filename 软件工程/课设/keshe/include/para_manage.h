#pragma once
#ifndef PARA_MANAGE_H
#define PARA_MANAGE_H

#include <stdbool.h>
#include <stddef.h>
#include "verification.h"

// 获取算法信息
AlgorithmInfo* getAlgorithmInfo(AlgorithmType type);

// 获取密码模式信息
CipherModeInfo* getCipherModeInfo(CipherMode mode);

// 获取密钥长度信息
KeyLengthInfo* getKeyLengthInfo(KeyLength length);

// 添加新的算法类型(示例函数)
bool addAlgorithmType(AlgorithmType type, const char* name, bool supported);

// 添加新的密码模式(示例函数)
bool addCipherMode(CipherMode mode, const char* name, bool supported);

// 添加新的密钥长度(示例函数)
bool addKeyLength(KeyLength length, const char* name, int bit_length, bool supported);

// 创建Params结构体
Params createParams(AlgorithmType alg, KeyLength keylen, CipherMode mode, size_t iv_len,
    size_t counter_len, size_t tag_len, BlockSize fb_size, bool padding_flag);

// 初始化ParamsItem
void initParamsItem(ParamsItem* item);

// 释放ParamsItem内存
void freeParamsItem(ParamsItem* item);

// 向ParamsItem添加参数
bool addParamsItem(ParamsItem* item, Params param);

// 设置算法参数
bool setAlgorithmParams(ALGList list, int index, AlgorithmType alg, ParamsItem* paramList);

// 获取模式名称
const char* getModeName(CipherMode mode);

// 打印单个参数项
void PrintOneParamsItem(const ParamsItem* item);

// 获取算法名称
const char* getAlgName(AlgorithmType alg);

// 打印算法列表
void PrintALGList(const ALGList list);

// 根据算法名称获取参数项
ParamsItem* getParamsItemByAlgName(const ALGList list, AlgorithmType algName);

// 添加算法到ALGList
bool addAlgorithm(ALGList list, AlgorithmType algName, ParamsItem* paramList);

// 释放ALGList内存
void freeALGList(ALGList list);

// 保存算法信息到文件
bool saveAlgorithmsToFile(const ALGList list, const char* filename);

// 从文件加载算法信息
bool loadAlgorithmsFromFile(ALGList list, const char* filename);

// 添加新算法的示例函数
bool addNewAlgorithm(ALGList list, AlgorithmType algType, const char* algName);

// 保存参数到文件(交互式)
void save_parameters_to_file(ALGList algList);

// 从文件加载参数(交互式)
void load_parameters_from_file(ALGList algList);

// 添加新算法(交互式)
void add_new_algorithm(ALGList algList);

// 删除算法(交互式)
void delete_algorithm(ALGList algList);

// 添加新参数(交互式)
void add_new_parameter(ALGList algList);

// 删除参数(交互式)
void delete_parameter(ALGList algList);

// 使用预设配置初始化算法列表
void initALGListWithPresets(ALGList list);

#endif // PARA_MANAGE_H