#include<iostream>
#include <cstring>
#include"sstring.h"
using namespace std;
#define OK 1
#define ERROR 0
#define TRUE 1
#define FALSE 0
typedef int Status;
typedef char* AtomType;
//建立广义表的链式存储结构
typedef enum { ATOM, LIST }ElemTag;
typedef struct GLNode {
	ElemTag tag;
	union {
		AtomType atom;
		struct {
			struct GLNode* hp, * tp;
		}ptr;
	};
	GLNode() = default;
}*GList;

//多行输入 & 去空格
char* read_input() {
	char buffer[1000];
	char* input = new char[10000];
	input[0] = '\0';
	cout << "请输入广义表，支持多行，结束请输Ctrl+Z：" << endl;
	while (fgets(buffer, sizeof(buffer), stdin)) {
		string(input, buffer);
	}

	// 去除空格
	char* cleaned = new char[strlen(input) + 1];
	int j = 0;
	for (int i = 0; input[i]; ++i) {
		if (input[i] != ' ' && input[i] != '\n' && input[i] != '\t') {
			cleaned[j++] = input[i];
		}
	}
	cleaned[j] = '\0';
	delete[] input;
	return cleaned;
}

//始化广义表
Status initGList(GList& L) {
	L = NULL; // 将头指针设置为 NULL，表示空表
	return OK;
}
// 判断串的类型--当s分别为空串、原子串和其他形式串时，分别返回‘N’，‘E’和‘O’（代表Null, Element 和 Other)
char test(SString s) {
	if (s[0] == 0) return 'N'; // 空串
	if (s[1] != '(' && s[1] != ')') return 'E'; // 原子串
	return 'O'; // 其他形式串
}
//获取子串第一项--s表示一个由逗号隔开的广义表和原子的混合序列，h 为变量参数，返回时为表示序列第一项的字符串。如果s为空串，则h也赋为空串。
Status hsub(SString& s, SString& h) {
	int n = StrLength(s);
	SString ch;
	int i = 0, k = 0;
	do {
		++i;
		SubString(ch, s, i, 1);
		if (*ch == '(') ++k;
		else if (*ch == ')')--k;
	} while (i < n && (*ch != ',' || k != 0));
	if (i < n) {
		SubString(h, s, 1, i - 1);
		SubString(s, s, i + 1, n - i);
	}
	else {
		StrCopy(h, s);
		ClearString(s);
	}
	return OK;
}
//创建广义表
Status CreateGList(GList& L, SString S) {
	SString emp;StrAssign(emp, "()");
	GList q;
	SString gsub;
	if (!StrCompare(S, emp))	L = NULL;
	else {
		//if (test(S) == 'N') exit(OVERFLOW);
		//else if (test(S) == 'E') {
		//	L = new GLNode; // 分配内存
		//	L->tag = ATOM;
		//	L->atom = (char*)S;
		char type = test(S);
		if (type == 'N') {	
			cout << "1";
			L = NULL;
		}
		else if (type == 'E') {
			cout << "1";
			L = new GLNode;
			L->tag = ATOM;
			int len = S[0];  // 获取原子字符串长度
			L->atom = new char[len + 1];
			for (int i = 0; i < len; ++i) {
				L->atom[i] = S[i + 1];  // 复制字符内容
			}
			L->atom[len] = '\0';  // 添加终止符
		}
		else {
			cout << "1";
			L = new GLNode;  // 同样为列表节点分配内存
			L->tag = LIST;
			GList p = L;
			SString sub;
			SubString(sub, S, 2, StrLength(S) - 2);
			do {
				hsub(sub, gsub);
				CreateGList(p->ptr.hp, gsub);
				q = p;
				if (!StrEmpty(sub)) {
					p = new GLNode;  // 使用new而非malloc
					p->tag = LIST;
					q->ptr.tp = p;
				}
			} while (!StrEmpty(sub));
			q->ptr.tp = NULL;
		}
	}
	return OK;
}

// 广义表求头操作
Status GetHead(GList L, GList& head) {
	if (!L || L->tag == ATOM) return ERROR;
	head = L->ptr.hp;
	return OK;
}//取第一个串
// 广义表求尾操作
Status GetTail(GList L, GList& tail) {
	if (!L || L->tag == ATOM) return ERROR;
	if (!L->ptr.tp) return ERROR;
	tail = (GList)malloc(sizeof(GLNode));
	tail->tag = LIST;
	tail->ptr.hp = L->ptr.tp;
	tail->ptr.tp = NULL;
	return OK;
}//取最后一个串

// 输出广义表
void PrintGList(GList L) {
	if (!L) { cout << "1()"; return; }
	if (L->tag == ATOM) {
		cout << L->atom;
		return;
	}
	cout << "(";
	for (GList p = L; p; p = p->ptr.tp) {
		PrintGList(p->ptr.hp);
		if (p->ptr.tp) cout << ",";
	}
	cout << ")";

}
// 销毁广义表L
void DestroyGList(GList& L) {
	GList q1, q2;
	if (L)
	{
		if (L->tag == LIST) // 删除表结点
		{
			q1 = L->ptr.hp; // q1指向表头
			q2 = L->ptr.tp; // q2指向表尾
			DestroyGList(q1); // 销毁表头
			DestroyGList(q2); // 销毁表尾
		}
		free(L);
		L = NULL;
	}
}
//执行序列
void ExecuteOperations(GList L, string ope) {
	GList current = L;

	for (int i = 0; ope[i] != '\0'; ++i) {
		if (ope[i] == 'h') {
			GList head;
			if (GetHead(current, head) == OK) {
				current = head;
				PrintGList(head);
			}
			else {
				cout << "操作 h 错误！" << endl;
				return;
			}
		}
		else if (ope[i] == 't') {
			GList tail;
			if (GetTail(current, tail) == OK) {
				current = tail;
				PrintGList(tail);
			}
			else {
				cout << "操作 t 错误！" << endl;
				return;
			}
		}
	}
	cout << "执行操作序列后结果: ";
	PrintGList(current);
	cout << endl;
}

// 主函数
//int main() {
//	SString input; GList L;
//	initGList(L);
//	cout << "请输入广义表：";
//	char* chars = new char[1000];
//	cin.getline(chars, 1000);
//	StrAssign(input, chars);
//	CreateGList(L, input);
//	PrintGList(L);
//	cout << "初始广义表为: ";
//	PrintGList(L);
//	cout << endl;
//	string ope;
//	cout << "请输入操作序列(h表示head，t表示tail）：";
//	cin >> ope;
//	cout << "\n执行操作" << ope << ": ";
//	ExecuteOperations(L, ope);
//	delete[] chars;
//	return 0;
//}
int main() {
	SString input;
	GList L;
	initGList(L);
	char* chars = new char[1000];
	cout << "请输入广义表（如：(a,b,c)）：";
	cin.getline(chars, 1000);
	StrAssign(input, chars);  // 确保StrAssign正确实现
	PrintString(input);
	if (CreateGList(L, input) == OK) {
		cout << "初始广义表为: ";
		PrintGList(L);
		cout << endl;
		string ope;
		cout << "请输入操作序列(h/t): ";
		cin >> ope;
		ExecuteOperations(L, ope);
	}
	else {
		cout << "创建失败" << endl;
	}
	delete[] chars;
	DestroyGList(L);  // 释放内存
	return 0;
}
