#include<iostream>
#include <string>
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
	if (len > MAXSTRLEN)	return ERROR;
	T[0] = len;
	for (int i = 1; i <= len; ++i) {	T[i] = chars[i - 1];  }
	return OK;
}
//取子串
Status SubString(SString& Sub, SString S, int pos, int len) {
	if (pos<1 || pos>S[0] || len<0 || len>S[0] - pos + 1)	return ERROR;
	for (int i = 1;i <= len;i++) {	Sub[i] = S[pos + i - 1];  }
	Sub[0] = len;
	return OK;
}
//模式匹配
//BF
int Index_BF(SString S, SString T, int pos) {
	int i = pos,j = 1;
	while (i <= S[0] && j <= T[0]) {
		if (S[i] == T[j]) {	++i;++j; }
		else {	i = i - j + 2;j = 1; }
	}
	if (j > T[0]) return i - T[0];
	else return 0;
}
//KMP
void get_next(SString T, int next[]) {
	int i = 1, j = 0;
	next[1] = 0;
	while (i < T[0]) {
		if (j == 0 || T[i] == T[j]) {
			++i;++j;
			next[i] = j;
		}
		else j = next[j];
	}
}
int Index_KMP(SString S, SString T, int pos) {
	int i = pos,j = 1;
	int *next= new int[T[0] + 1];
	get_next(T, next);
	while (i <= S[0] && j <= T[0]) {
		if (j == 0 || S[i] == T[j]) { ++i;++j; }
		else j = next[j];
	}
	delete[] next;
	if (j > T[0]) return i - T[0];
	else return 0;
}
Status Concat(SString& T, SString S1, SString S2) {
	int uncut;
	if (S1[0] + S2[0] <= MAXSTRLEN) {
		for (int i = 1;i <= S1[0];i++) {
			T[i] = S1[i];
		}
		for (int j = 1; j <= S2[0]; j++) {
			T[S1[0] + j] = S2[j];
		}
		T[0] = S1[0] + S2[0];
		uncut = TRUE;
	}
	else if (S1[0] < MAXSTRLEN) {
		for (int i = 1;i <= S1[0];i++) {
			T[i] = S1[i];
		}
		for (int i = 1; i <= MAXSTRLEN - S1[0]; i++) {
			T[S1[0] + i] = S2[i];
		}
		T[0] = MAXSTRLEN;
		uncut = FALSE;
	}
	else {
		for (int i = 0;i <= MAXSTRLEN;i++) {
			T[i] = S1[i];
		}
		uncut = FALSE;
	}
	return uncut;
}
//从s串中删除一个子串t，子串由起始位置start和长度len决定。
Status DeleteString( SString &S, int start, int len) {
	if (start<1 || start>S[0] || len<0 || len>S[0] - start + 1)		return ERROR;
	SString Sub1,Sub2;
	int i = 1;
	// 取子串前的部分
	SubString(Sub1, S, 1, start - 1);
	// 取子串后的部分
	SubString(Sub2, S, start + len, S[0] - (start + len - 1));
	// 连接前后两部分
	Concat(S, Sub1, Sub2);
	return OK;
}
// 输出串
void PrintString(SString S) {
	for (int i = 1; i <= S[0]; i++) {	cout << S[i]; }
	cout << endl;
}
int main(){
	SString S, T;
	char s_input[MAXSTRLEN + 1], t_input[MAXSTRLEN + 1];
	int pos, start, len;
	cout << "请输入主串S：";
	cin >> s_input;
	StrAssign(S, s_input);
	cout << "请输入子串T：";
	cin >> t_input;
	StrAssign(T, t_input);
	cout << "请输入匹配起始位置pos：";
	cin >> pos;
	if(Index_BF(S, T, pos))
		cout << "BF匹配：子串出现在位置：" <<Index_BF(S, T, pos)<< endl;
	else
		cout << "BF匹配：未找到子串" << endl;
	if (Index_KMP(S, T, pos))
		cout << "KMP匹配：子串出现在位置：" << Index_KMP(S, T, pos) << endl;
	else
		cout << "KMP匹配：未找到子串" << endl;
	cout << "请输入要删除子串的起始位置start和长度len：";
	cin >> start >> len;
	if (DeleteString(S, start, len)) {
		cout << "删除后的主串为：";
		PrintString(S);
	}
	else {	cout << "删除子串失败，参数非法！" << endl;}
	return 0;
}