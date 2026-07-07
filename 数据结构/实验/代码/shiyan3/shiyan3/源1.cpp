#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include <cstring>
#include <cctype>
#include"sstring.h"
using namespace std;
#define OK 1
#define ERROR 0
#define MAXSTRLEN 1024  
typedef int Status;
typedef char* AtomType;

typedef enum { ATOM, LIST }ElemTag;
typedef struct GLNode {
	ElemTag tag;
	union {
		AtomType atom;
		struct {
			struct GLNode* hp, * tp;
		}ptr;
	};
}GLNode,*GList;

//多行输入 & 去空格
//char* read_input() {
//	char buffer[MAXSTRLEN];
//	char* input = new char[MAXSTRLEN];
//	input[0] = '\0';
//	cout << "请输入广义表，支持多行，结束请输Ctrl+Z：" << endl;
//	while (fgets(buffer, MAXSTRLEN, stdin)) {
//		strcat(input, buffer);
//	}
//
//	// 去除空格
//	char* cleaned = new char[strlen(input) + 1];
//	int j = 0;
//	for (int i = 0; input[i]; ++i) {
//		if (input[i] != ' ' && input[i] != '\n' && input[i] != '\t') {
//			cleaned[j++] = input[i];
//		}
//	}
//	cleaned[j] = '\0';
//	delete[] input;
//	return cleaned;
//}
void ReadGLString(SString& S) {
	char buffer[MAXSTRLEN], * total = new char[MAXSTRLEN];
	total[0] = '\0';
	cout << "请输入广义表（支持多行，Ctrl+Z结束）：" << endl;
	while (fgets(buffer, MAXSTRLEN, stdin))
		strcat(total, buffer);

	// 清理空格
	char* cleaned = new char[strlen(total) + 1];
	int j = 0;
	for (int i = 0; total[i]; ++i)
		if (!isspace(total[i])) cleaned[j++] = total[i];
	cleaned[j] = '\0';

	StrAssign(S, cleaned);
	delete[] total;
	delete[] cleaned;
}

char test(SString s) {
	if (s[0] == 0) return 'N'; // 空串
	if (s[1] != '(' && s[1] != ')') return 'E'; // 原子串
	return 'O'; // 其他形式串
}
//--s表示一个由逗号隔开的广义表和原子的混合序列，h 为变量参数，返回时为表示序列第一项的字符串。如果s为空串，则h也赋为空串。
Status hsub(SString& s, SString& h) {
	int n = StrLength(s);
	//SString ch;
	int i = 0, k = 0;
	/*do {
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
	return OK;*/
	char ch;
	do {
		ch = s[i++];  

		
		if (ch == '(') {
			k++;
		}
		else if (ch == ')') {
			if (k > 0) k--;  
		}

		// 找到有效分割点时执行分割
		if (ch == ',' && k == 0) {
			// 截取分割点前的子串
			SubString(h, s, 1, i - 2);  // 从第1个字符到i-2（排除逗号）
			// 剩余字符串从当前分割点后开始
			SubString(s, s, i, n - i + 1);
			return OK;
		}
	} while (i < n && (ch != ',' || k != 0));

	// 未找到有效分割点时处理
	StrCopy(h, s);  // 复制整个字符串到hstr
	ClearString(s);    // 清空原字符串
	return OK;
}
// 获取剩余部分
void tsub(SString s, SString& t) {
	int  i = 1,k = 0;
	while (i <= s[0]) {
		if (s[i] == '(') k++;
		else if (s[i] == ')') k--;
		else if (s[i] == ',' && k == 0) {
			i++;
			break;
		}
		i++;
	}
	SubString(t, s, i, s[0] - i + 1);
}
//初初始化广义表
Status initGList(GList& L) {
	L = NULL; // 将头指针设置为 NULL，表示空表
	return OK;
}

Status CreateGList(GList& L, SString S) {
	SString emp;
	StrAssign(emp, "()");
	/*SString gsub;*/
	if (StrCompare(S, emp) == 0)
	{
		L = NULL;return OK;
	}
	//else {
	//	if (test(S) == 'N')
	//	{
	//		cout << "1";
	//		exit(OVERFLOW);
	//	}
	//	else if (test(S) == 'E') {
	//		cout << "3";
	//		L = new GLNode; // 分配内存
	//		L->tag = ATOM;
	//		L->atom = (char*)S;
	//	}
	//	else {
	//		cout << "2";
	//		L = new GLNode;  // 同样为列表节点分配内存
	//		L->tag = LIST;
	//		GList p = L;
	//		SString sub;
	//		SubString(sub, S, 2, StrLength(S) - 2);
	//		do {
	//			hsub(sub, gsub);
	//			CreateGList(p->ptr.hp, gsub);
	//			q = p;
	//			if (!StrEmpty(sub)) {
	//				if (!(p = new GLNode)) {
	//					exit(OVERFLOW);
	//				}
	//				p->tag = LIST;
	//				q->ptr.tp = p;
	//			}
	//		} while (!StrEmpty(sub));
	//		q->ptr.tp = NULL;
	//	}
	//}
	 
	L = new GLNode;
	if (!L) return OVERFLOW;

	if (test(S) == 'E')
	{
		L->tag = ATOM;
		/*L->atom = (char *)S;*/
		L->atom = new char[StrLength(S) + 1];
		for (int i = 1; i <= S[0]; ++i) {
			L->atom[i - 1] = S[i];  // 拷贝字符
		}
		L->atom[S[0]] = '\0';  


	}
	else {
		L->tag = LIST;
		GList p = L;
		SString sub, gsub;
		SubString(sub, S, 2, StrLength(S) - 2);
		do {
			hsub(sub, gsub);
			p->ptr.hp = NULL;
			CreateGList(p->ptr.hp, gsub);
			//GList q = p;
			if (!StrEmpty(sub)) {
				/*if (!(p = new GLNode)) {
					exit(OVERFLOW);
				}*/
				p->ptr.tp = new GLNode;
				p = p->ptr.tp;
				p->tag = LIST;
			}
			else {
				p->ptr.tp = NULL;
			}
		} while (!StrEmpty(sub));
		//p->ptr.tp = NULL;
	}

	return OK;
}


Status GetHead(GList L, GList& head) {
	if (!L || L->tag == ATOM) return ERROR;
	head = L->ptr.hp;
	return OK;
}//取第一个串
// 广义表求尾操作
Status GetTail(GList L, GList& tail) {
	/*if (!L || L->tag == ATOM) return ERROR;
	if (!L->ptr.tp) return ERROR;
	tail = (GList)malloc(sizeof(GLNode));
	tail->tag = LIST;
	tail->ptr.hp = L->ptr.tp;
	tail->ptr.tp = NULL;
	return OK;*/
	if (!L || L->tag == ATOM) return ERROR;
	if (!L->ptr.tp) {
		tail = NULL; // 返回空表不是错误
		return OK;
	}
	tail = new GLNode;
	tail->tag = LIST;
	tail->ptr.hp = L->ptr.tp;
	tail->ptr.tp = NULL;
	return OK;
}//取最后一个串

// 输出广义表
void PrintGList(GList L) {
	if (!L) { cout << "()"; return; }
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
void DestroyGList(GList& L) {
	//GList q1, q2;
	//if (L)
	//{
	//	if (L->tag == LIST) // 删除表结点
	//	{
	//		q1 = L->ptr.hp; // q1指向表头
	//		q2 = L->ptr.tp; // q2指向表尾
	//		DestroyGList(q1); // 销毁表头
	//		DestroyGList(q2); // 销毁表尾
	//	}
	//	free(L);
	//	L = NULL;
	//}
	if (L) {
		if (L->tag == LIST) {
			DestroyGList(L->ptr.hp);
			DestroyGList(L->ptr.tp);
		}
		else {
			delete[] L->atom;
		}
		delete L;
		L = NULL;
	}
}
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
				//PrintGList(tail);
			}
			else {
				cout << "操作 t 错误！" << endl;
				return;
			}
		}
	}
	cout << "\n执行操作序列后结果: ";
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
	//char* chars = new char[1000];
	//cout << "请输入广义表(可以多行输入，以Ctrl+Z结束)：";
	
	/*cin.getline(chars, 1000);
	StrAssign(input, chars); */ // 确保StrAssign正确实现
	//char*input = read_input();
	//PrintString(input);
	ReadGLString(input);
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
		cout << "广义表创建失败！" << endl;
	}
	//delete[] chars;
	DestroyGList(L);  // 释放内存
	return 0;
	/*SString input;
	ReadGLString(input);

	GList L;
	if (CreateGList(L, input) != OK) {
		cout << "广义表创建失败！" << endl;
		return 1;
	}

	string ops;
	cout << "请输入操作序列（h/t）：";
	cin >> ops;

	ExecuteOps(L, ops);
	return 0;*/
}