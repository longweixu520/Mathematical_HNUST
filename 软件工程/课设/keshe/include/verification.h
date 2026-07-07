/**
 * @file verfication.h
 * @brief系统主头文件
 * @details 定义了使用的所有数据结构、枚举类型和常量
 * @date 2024
 */

#pragma once
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "rand.h"
#include "error.h"
//#include <gmssl/sm4.h>
#include <gmssl/aes.h>	
#include <gmssl/sm3.h>
#include <gmssl/sm2.h>
#include <gmssl/sm9.h>
#include <gmssl/zuc.h>

 // 系统常量定义
#define MAXSIZE 100        // 最大算法数量
#define MAX_PARAMS 15      // 最大参数配置数量

	/**
	 * @brief 算法类型枚举
	 * @details 定义了系统中支持的所有加密算法类型
	 */
	typedef enum {
		ALG_NONE = -1,         // 无算法（特殊标记）

		// 对称加密算法
		ALG_AES,              // AES算法
		ALG_SM4,              // SM4算法（国密）
		ALG_DES,              // DES算法
		ALG_3DES,             // 3DES算法
		ALG_ZUC,              // ZUC算法（国密流密码）
		ALG_ZUC256,

		// 哈希算法
		ALG_SM3,              // SM3算法（国密哈希）
		ALG_MD5,              // MD5算法
		ALG_SHA1,             // SHA-1算法
		ALG_SHA224,           // SHA-224算法
		ALG_SHA256,           // SHA-256算法
		ALG_SHA384,           // SHA-384算法
		ALG_SHA512,           // SHA-512算法
		ALG_SHA3_224,         // SHA3-224算法
		ALG_SHA3_256,         // SHA3-256算法
		ALG_SHA3_384,         // SHA3-384算法
		ALG_SHA3_512,         // SHA3-512算法

		// MAC算法
		ALG_CBC_MAC,          // CBC-MAC算法
		ALG_CMAC,             // CMAC算法
		ALG_EMAC,             // EMAC算法
		ALG_ANSI_RETAIL_MAC,  // ANSI Retail MAC算法
		ALG_TR_CBC,           // TR-CBC算法
		ALG_MAC_DES,          // MAC-DES算法
		ALG_LMAC,             // LMAC算法
		ALG_CBCR,             // CBCR算法

		// 非对称算法
		ALG_SM2,              // SM2算法（国密椭圆曲线）
		ALG_SM9,              // SM9算法（国密标识密码）
		ALG_RSA,              // RSA算法

		ALG_COUNT             // 算法总数（用于数组边界）
	} AlgorithmType;

	/**
	 * @brief 算法信息结构体
	 * @details 存储算法的基本信息和支持状态
	 */
	typedef struct {
		char name[20];        // 算法名称
		bool supported;       // 是否支持该算法
	} AlgorithmInfo;

	/**
	 * @brief 密码模式枚举
	 * @details 定义了对称加密中支持的各种工作模式
	 */
	typedef enum {
		ECB,                  // 电子密码本模式
		CBC,                  // 密码块链接模式
		CFB,                  // 密码反馈模式
		OFB,                  // 输出反馈模式
		CTR,                  // 计数器模式
		GCM,                  // Galois/Counter模式（认证加密）
		COUNT                 // 模式总数（用于数组边界）
	} CipherMode;

	/**
	 * @brief 密码模式信息结构体
	 * @details 存储密码模式的基本信息和支持状态
	 */
	typedef struct {
		char name[20];        // 模式名称
		bool supported;       // 是否支持该模式
	} CipherModeInfo;

	/**
	 * @brief 填充方案枚举
	 * @details 定义了数据填充的各种方案
	 */
	typedef enum {
		pad_NONE,             // 无填充
		pad_ZEROS,            // 零填充
		pad_PKCS7,            // PKCS#7填充
		pad_ANSI_X923,        // ANSI X.923填充
		pad_ISO10126,         // ISO 10126填充
		pad_ISO7816           // ISO/IEC 7816-4填充
	} PaddingScheme;

	/**
	 * @brief 密钥长度枚举
	 * @details 定义了对称加密中支持的各种密钥长度
	 */
	typedef enum {
		KEYLEN_NONE = 0,          // 无密钥长度
		KEYLEN_AES_128 = 1,       // AES-128
		KEYLEN_AES_192 = 2,       // AES-192
		KEYLEN_AES_256 = 3,       // AES-256
		KEYLEN_SM4 = 4,           // SM4-128
		KEYLEN_DES = 5,           // DES-56（实际64位但有效56位）
		KEYLEN_3DES_2KEY = 6,     // 2-key 3DES-112
		KEYLEN_3DES_3KEY = 7,     // 3-key 3DES-168
		KEYLEN_ZUC_128 = 8,       // ZUC-128
		KEYLEN_COUNT              // 密钥长度总数（用于数组边界）
	} KeyLength;

	/**
	 * @brief 密钥长度信息结构体
	 * @details 存储密钥长度的基本信息和支持状态
	 */
	typedef struct {
		char name[20];        // 长度名称
		int bit_length;       // 实际比特长度
		bool supported;       // 是否支持该密钥长度
	} KeyLengthInfo;

	/**
	 * @brief 块大小枚举
	 * @details 定义了加密/解密块大小选择（主要用于CFB/OFB模式）
	 */
	typedef enum {
		BLOCK_8 = 8,          // 8位块
		BLOCK_16 = 16,        // 16位块
		BLOCK_32 = 32,        // 32位块
		BLOCK_64 = 64,        // 64位块
		BLOCK_128 = 128       // 128位块
	} BlockSize;

	/**
	 * @brief 对称算法参数结构体
	 * @details 定义了对称加密算法所需的所有参数
	 */
	typedef struct {
		int blocklength;              // 块长度，单位为bit
		KeyLength key_length;         // 密钥长度（使用枚举）
		CipherMode mode;              // 模式（使用枚举）
		size_t iv_length;             // IV长度，单位为字节
		uint8_t* iv;                  // IV/Nonce指针
		size_t counter_length;        // 计数器长度，单位为字节
		size_t tag_length;            // GCM标签长度，单位为字节
		int feedback_size;            // 反馈大小（暂时使用int代替BlockSize枚举）
		bool ispadding;               // 是否需要填充
		PaddingScheme padding;        // 填充方案（暂时注释掉）

		//buchong
		char padding_name[32];         // 填充方案名称
	} Params;

	/**
	 * @brief 参数列表结构体
	 * @details 管理参数配置的列表
	 */
	typedef struct {
		Params* params;       // 参数数组指针
		int length;           // 实际存储的参数数量
		int listsize;         // 列表容量
	} ParamsItem;

	/**
	 * @brief 算法节点结构体
	 * @details 表示一个算法及其对应的参数配置
	 */
	typedef struct AlgorithmNode {
		AlgorithmType type;           // 算法类型（使用枚举）
		ParamsItem* paramALG;         // 指向参数列表的指针
	} AlgorithmNode, ALGList[MAXSIZE];

//全局算法信息数组
static AlgorithmInfo g_algorithmInfos[ALG_COUNT] = {
	{"AES", true},        // ALG_AES
	{"SM4", true},        // ALG_SM4
	{"DES", true},        // ALG_DES
	{"3DES", true},       // ALG_3DES
	{"ZUC", true},        // ALG_ZUC
	{"SM3", true},        // ALG_SM3
	{"MD5", true},        // ALG_MD5
	{"SHA1", true},       // ALG_SHA1
	{"SHA224", true},     // ALG_SHA224
	{"SHA256", true},     // ALG_SHA256
	{"SHA384", true},     // ALG_SHA384
	{"SHA512", true},     // ALG_SHA512
	{"SHA3_224", true},   // ALG_SHA3_224
	{"SHA3_256", true},   // ALG_SHA3_256
	{"SHA3_384", true},   // ALG_SHA3_384
	{"SHA3_512", true},   // ALG_SHA3_512
	{"CBC_MAC", true},    // ALG_CBC_MAC
	{"CMAC", true},       // ALG_CMAC
	{"EMAC", true},       // ALG_EMAC
	{"ANSI_RETAIL_MAC", true}, // ALG_ANSI_RETAIL_MAC
	{"TR_CBC", true},     // ALG_TR_CBC
	{"MAC_DES", true},    // ALG_MAC_DES
	{"LMAC", true},       // ALG_LMAC
	{"CBCR", true},       // ALG_CBCR
	{"SM2", true},        // ALG_SM2
	{"SM9", true},        // ALG_SM9
	{"RSA", true}         // ALG_RSA
};

// 全局密码模式信息数组
static CipherModeInfo g_cipherModeInfos[COUNT] = {
	{"ECB", true},        // ECB模式
	{"CBC", true},        // CBC模式
	{"CFB", true},        // CFB模式
	{"OFB", true},        // OFB模式
	{"CTR", true},        // CTR模式
	{"GCM", true}         // GCM模式
};

// 全局密钥长度信息数组
static KeyLengthInfo g_keyLengthInfos[KEYLEN_COUNT] = {
	{"NONE", 0, false},               // KEYLEN_NONE
	{"AES-128", 128, true},           // KEYLEN_AES_128
	{"AES-192", 192, true},           // KEYLEN_AES_192
	{"AES-256", 256, true},           // KEYLEN_AES_256
	{"SM4", 128, true},               // KEYLEN_SM4
	{"DES", 64, true},                // KEYLEN_DES
	{"3DES-2KEY", 128, true},         // KEYLEN_3DES_2KEY
	{"3DES-3KEY", 192, true},        // KEYLEN_3DES_3KEY
	{"ZUC-128", 128, true}           // KEYLEN_ZUC_128
};

// ===== 函数声明区域 =====
