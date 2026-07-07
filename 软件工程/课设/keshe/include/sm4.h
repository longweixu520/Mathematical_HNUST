#ifndef SM4_H
#define SM4_H

#ifdef __cplusplus
extern "C" {
#endif

	// 定义加密模式常量
#define SM4_ENCRYPT 1
#define SM4_DECRYPT 0

// SM4上下文结构体
	typedef struct {
		int mode;                   // 加密或解密模式
		unsigned long sk[32];       // 轮密钥
	} sm4_context;

	// 函数声明

	/**
	 * @brief 设置SM4加密密钥
	 * @param ctx SM4上下文指针
	 * @param key 16字节密钥
	 */
	void sm4_setkey_enc(sm4_context* ctx, unsigned char key[16]);

	/**
	 * @brief 设置SM4解密密钥
	 * @param ctx SM4上下文指针
	 * @param key 16字节密钥
	 */
	void sm4_setkey_dec(sm4_context* ctx, unsigned char key[16]);

	/**
	 * @brief SM4 ECB模式加密/解密
	 * @param ctx SM4上下文指针
	 * @param mode 模式：SM4_ENCRYPT 或 SM4_DECRYPT
	 * @param length 数据长度（必须是16的倍数）
	 * @param input 输入数据
	 * @param output 输出数据
	 */
	void sm4_crypt_ecb(sm4_context* ctx, int mode, int length, unsigned char* input, unsigned char* output);

	/**
	 * @brief SM4 CBC模式加密/解密
	 * @param ctx SM4上下文指针
	 * @param mode 模式：SM4_ENCRYPT 或 SM4_DECRYPT
	 * @param length 数据长度（必须是16的倍数）
	 * @param iv 16字节初始化向量
	 * @param input 输入数据
	 * @param output 输出数据
	 */
	void sm4_crypt_cbc(sm4_context* ctx, int mode, int length, unsigned char iv[16], unsigned char* input, unsigned char* output);

	/**
	 * @brief SM4 CFB模式加密/解密
	 * @param ctx SM4上下文指针
	 * @param mode 模式：SM4_ENCRYPT 或 SM4_DECRYPT
	 * @param length 数据长度
	 * @param iv 16字节初始化向量
	 * @param input 输入数据
	 * @param output 输出数据
	 */
	void sm4_crypt_cfb(sm4_context* ctx, int mode, int length, unsigned char iv[16], unsigned char* input, unsigned char* output);

	/**
	 * @brief SM4 OFB模式加密/解密
	 * @param ctx SM4上下文指针
	 * @param length 数据长度
	 * @param iv 16字节初始化向量
	 * @param input 输入数据
	 * @param output 输出数据
	 */
	void sm4_crypt_ofb(sm4_context* ctx, int length, unsigned char iv[16], unsigned char* input, unsigned char* output);

	/**
	 * @brief SM4 CTR模式加密/解密
	 * @param ctx SM4上下文指针
	 * @param length 数据长度
	 * @param ctr 16字节计数器
	 * @param input 输入数据
	 * @param output 输出数据
	 */
	void sm4_crypt_ctr(sm4_context* ctx, int length, unsigned char ctr[16], unsigned char* input, unsigned char* output);
	void sm4_one_round(unsigned long sk[32],
		unsigned char input[16],
		unsigned char output[16]);

	/**
	 * @brief SM4测试函数（包含交互式测试）
	 * @return 测试结果：0表示成功
	 */
	void sm4_test();

#ifdef __cplusplus
}
#endif

#endif /* SM4_H */