#pragma once

#include<iostream>
#include <cstring>
using namespace std;
#define OK 1
#define ERROR 0
#define TRUE 1
#define FALSE 0
typedef int Status;
//定长存储
#define MAXSTRLEN 255
typedef unsigned char SString[MAXSTRLEN + 1];
//生成串
Status StrAssign(SString& T, const char* chars) {
	int len = strlen(chars);
	if (len > MAXSTRLEN) return ERROR;
	T[0] = len;
	for (int i = 1; i <= len; ++i) {
		T[i] = chars[i - 1];
	}
	return OK;
}
// 输出串
void PrintString(SString S) {
	for (int i = 1; i <= S[0]; i++) {
		cout << S[i];
	}
	cout << endl;
}
//串的比较
int StrCompare(SString S, SString T) {
	for (int i = 0; i < S[0] && i < T[0]; i++) {
		if (S[i] != T[i]) return S[i] - T[i];
	}
	return S[0] - T[0];
}
//求串长
int StrLength(SString S) {
	return S[0];
}
//取子串
Status SubString(SString& Sub, SString S, int pos, int len) {
	if (pos<1 || pos>S[0] || len<0 || len>S[0] - pos + 1)
		return ERROR;
	for (int i = 1;i <= len;i++) {
		Sub[i] = S[pos + i - 1];
	}
	Sub[0] = len;
	return OK;
}
//串判空
Status StrEmpty(SString S) {
	if (S[0] == 0) {
		return TRUE;  // 字符串为空
	}
	else {
		return FALSE; // 字符串非空
	}
}
//串复制
Status StrCopy(SString& T, SString S) {
	T[0] = S[0];
	for (int i = 1; i <= S[0]; ++i) {
		T[i] = S[i];
	}
	return OK;
}
//串清空
Status ClearString(SString& S) {
	S[0] = 0;
	return OK;
}

