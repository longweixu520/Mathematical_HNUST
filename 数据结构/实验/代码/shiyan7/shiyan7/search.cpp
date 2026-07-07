//1、请用C语言编写程序，实现在元素集合{1，3，9，12，32，41，45，62，75，77，82，95，100}上进行折半查找。
//2、选取哈稀函数H(k) = (3k)MOD 11，用线性探测再散列法处理冲突。
//  试在0 - 10的散列地址空间中对关键字序列（22, 41, 53, 46, 30, 13, 01, 67）造哈希表哈希查找方法。

#include<stdio.h>
#include<stdlib.h>

#define OK 1
#define ERROR 0
#define NULLKEY -1
#define EQ(a, b) ((a) == (b))  // 等于
#define LT(a, b) ((a) < (b))   // 小于
#define GT(a, b) ((a) > (b))   // 大于
typedef int KeyType;
typedef int Status;
//顺序结构实现
typedef struct {
	KeyType key;// 存储关键字
}ElemType;
typedef struct {
	ElemType* elem;
	int length;
}SSTable;
//哈希表结构
int hashsize[] = { 11, 19, 29, 37, 47, 59, 67 };//素数序列
typedef struct {
	ElemType* elem;
	int count;// 当前数据元素个数
	int sizeindex;// 当前哈希表大小
}HashTable;

// 顺序查找表
Status CreateSSTable(SSTable* ST, KeyType keys[], int n) {
	ST->elem = (ElemType*)malloc((n + 1) * sizeof(ElemType));
	if (!ST->elem) return ERROR;
	ST->length = n;
	ST->elem[0].key = NULLKEY;// 0号位置作为哨兵
	for (int i = 1; i <= n; i++) {
		ST->elem[i].key = keys[i - 1];// 1号位置开始存数据
	}
	return OK;
}

//折半查找
Status Search_Bin(SSTable ST[], KeyType key) {
	int low, high, mid;
	low = 1;
	high = ST->length;

	while (low <= high) {
		mid = (low + high) / 2;
		if (EQ(key, ST->elem[mid].key))
			return mid;  // 找到待查元素，返回位置
		else if (LT(key, ST->elem[mid].key))
			high = mid - 1;
		else
			low = mid + 1;
	}
	return 0;  // 查找失败
}

// 哈希函数
int Hash(KeyType K) {
	return (3 * K) % 11;
}
// 线性探测再散列
void collision(int* p, int c) {
	*p = (*p + 1) % 11; // 线性探测
}
// 初始化哈希表
Status InitHashTable(HashTable* H) {
	H->sizeindex = 11;  // 地址空间0-10
	H->count = 0;
	H->elem = (ElemType*)malloc(H->sizeindex * sizeof(ElemType));
	if (!H->elem) return ERROR;

	for (int i = 0; i < H->sizeindex; i++) {
		H->elem[i].key = NULLKEY;  // 初始化为空
	}
	return OK;
}
Status SearchHash(HashTable H, KeyType K, int* p, int* c) {
	*c = 0;
	*p = Hash(K);//求得哈希地址

	while (H.elem[*p].key != NULLKEY && !EQ(K, H.elem[*p].key)) {
		collision(p, *c);//求得下一探查地址p
		(*c)++;
		if (*c >= H.sizeindex) return ERROR; // 全表探查
	}
	if (EQ(H.elem[*p].key, K))
		return OK;
	else
		return ERROR;
}
// 哈希表插入
Status InsertHash(HashTable* H, KeyType k) {
	int c = 0;
	int p = Hash(k);  // 计算哈希地址

	while (H->elem[p].key != NULLKEY && !EQ(H->elem[p].key, k)) {
		collision(&p, c);  // 处理冲突
		c++;
		if (c > H->sizeindex) return ERROR;  // 表满
	}

	if (EQ(H->elem[p].key, k))
		return ERROR;  // 关键字已存在
	else {
		H->elem[p].key = k;  // 插入关键字
		H->count++;
		return OK;
	}
}

//Status InsertHash(HashTable& H, ElemType e) {
//	KeyType k;
//	int c = 0;
//	int p = Hash(k);
//	if (SearchHash(H, e.key, &p, &c)) {
//		return -1;
//	}
//	else if (c < hashsize[H.sizeindex] / 2) {
//		H.elem[p] = e;//插入e
//		++H.count;
//		return OK;
//	}
//	else {
//		RecreateHashTable(H);
//		return ERROR;
//	}
//}
//
//
// 打印哈希表
void PrintHashTable(HashTable H) {
	printf("哈希表内容(0-10地址空间):\n");
	for (int i = 0; i < H.sizeindex; i++) {
		if (H.elem[i].key != NULLKEY)
			printf("  地址 %d: 关键字 %d\n", i, H.elem[i].key);
		else
			printf("  地址 %d: 空\n", i);
	}
}
int main() {
	// 1. 折半查找
	printf("1. 折半查找:\n");
	KeyType keys[] = { 1, 3, 9, 12, 32, 41, 45, 62, 75, 77, 82, 95, 100 };
	int n = sizeof(keys) / sizeof(keys[0]);
	SSTable ST;
	if (!CreateSSTable(&ST, keys, n)) {
		printf("顺序表创建失败!\n");
		return 1;
	}
	printf("有序集合为：{1，3，9，12，32，41，45，62，75，77，82，95，100}\n请输入要查找的关键字：");
	KeyType search_key, search_key2;
	scanf_s("%d",&search_key);
	int pos = Search_Bin(&ST, search_key);
	if (pos)
		printf("关键字 %d 在集合中的位置是: %d\n", search_key, pos);
	else
		printf("未找到关键字 %d\n", search_key);

	// 2. 哈希表
	printf("\n2. 哈希表相关操作:\n");
	KeyType hash_keys[] = { 22, 41, 53, 46, 30, 13, 1, 67 };
	int m = sizeof(hash_keys) / sizeof(hash_keys[0]);
	HashTable H;
	if (!InitHashTable(&H)) {
		printf("哈希表初始化失败!\n");
		return 1;
	}
	printf("关键字序列为：（22, 41, 53, 46, 30, 13, 01, 67）\n");
	// 插入关键字到哈希表
	for (int i = 0; i < m; i++) {
		if (!InsertHash(&H, hash_keys[i])) {
			printf("插入关键字 %d 失败!\n", hash_keys[i]);
		}
	}
	printf("哈希表构建结果:\n");
	PrintHashTable(H);
	printf("\n请输入要查找的关键字：");
	// 哈希查找测试
	scanf_s("%d", &search_key2);
	int p, c;
	Status result = SearchHash(H, search_key2, &p, &c);
	printf("查找关键字 %d: ", search_key2);
	if (result == OK)
		printf("找到，哈希地址为：%d，探查次数：%d\n", p, c + 1);
	else
		printf("未找到\n");

	// 释放内存
	free(ST.elem);
	free(H.elem);

	return 0;
}