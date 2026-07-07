#include<iostream>
#include <cstring>
#include"sstring.h"
using namespace std;
#define OK 1
#define ERROR 0
#define TRUE 1
#define FALSE 0
typedef int Status;
//建立广义表的链式存储结构
typedef char* AtomType;//定义原子类型为字符指针
typedef enum { ATOM, LIST } ElemTag;
typedef struct GLNode
{
	ElemTag tag;  //节点类型标记(ATOM或LIST)
	union
	{
		AtomType atom;  //原子节点值
		struct
		{
			struct GLNode* hp;  //表头指针
			struct GLNode* tp;  //表尾指针
		} ptr;
	};
} GLNode, * GList;
//多行输入 & 去空格
char* read_input() {
	char buffer[1000];
	char* input = new char[10000];
	input[0] = '\0';
	cout << "请输入广义表，支持多行，结束请输Ctrl+Z：" <<endl;
	while (fgets(buffer, sizeof(buffer), stdin)) {
		string(input, buffer);
	}

	// 去除空格
	char* cleaned =new char[strlen(input) + 1];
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
	//SString ch;
	SString ch, c1, c2, c3;
	int i = 0, k = 0;
	StrAssign(c1, ","); // c1=′,′
	StrAssign(c2, "("); // c2=′(′
	StrAssign(c3, ")"); // c3=′)′
	SubString(ch, s, 1, 1); // ch为串str的第1个字符
	for (i = 1, k = 0;i <= n && StrCompare(ch, c1) || k != 0;++i) // i小于串长且ch不是’,’
	{ // 搜索最外层的第一个逗号
		SubString(ch, s, i, 1); // ch为串str的第i个字符
		if (!StrCompare(ch, c2)) // ch=′(′
			++k; // 左括号个数+1
		else if (!StrCompare(ch, c3)) // ch=′)′
			--k; // 左括号个数-1
	}
	if (i <= n) // 串str中存在′,′，它是第i-1个字符
	{
		SubString(h, s, 1, i - 2); // hstr返回串str′,′前的字符
		SubString(s, s, i, n - i + 1); // str返回串str′,′后的字符
	}
	else // 串str中不存在′,′
	{
		StrCopy(h, s); // 串hstr就是串str
		ClearString(s); // ′,′后面是空串
	}
	return OK;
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
}
//创建广义表
//Status CreateGList(GList& L, SString S) {
//	SString emp;StrAssign(emp, "()");
//	GList q;
//	SString gsub;
//	if (StrCompare(S, emp))	L = NULL;
//	else {
//		if (test(S) == 'N') exit(OVERFLOW);
//		else if (test(S) == 'E') {
//			L = new GLNode; // 分配内存
//			L->tag = ATOM;
//			L->atom = (char*)S;
//		}
//		else {
//			L = new GLNode;  // 同样为列表节点分配内存
//			L->tag = LIST;
//			GList p = L;
//			SString sub;
//			SubString(sub, S, 2, StrLength(S) - 2);
//			do {
//				hsub(sub, gsub);
//				CreateGList(p->ptr.hp, gsub);
//				q = p;
//				if (!StrEmpty(sub)) {
//					p = new GLNode;  // 使用new而非malloc
//					p->tag = LIST;
//					q->ptr.tp = p;
//				}
//			} while (!StrEmpty(sub));
//			q->ptr.tp = NULL;
//		}
//	}
//	return OK;
//}
Status CreateGList(GList& L, SString S) // 算法5.7
{ // 采用头尾链表存储结构，由广义表的书写形式串S创建广义表L。设emp="()"
	SString sub, gsub, emp;
	GList p, q;
	StrAssign(emp, "()"); // 空串emp="()"
	if (!StrCompare(S, emp)) // S="()"
		L = NULL; // 创建空表
	else // S不是空串
	{
		if (!(L = (GList)malloc(sizeof(GLNode)))) // 建表结点
			exit(OVERFLOW);
		if (StrLength(S) == 1) // S为单原子，只会出现在递归调用中
		{
			L->tag = ATOM;
			//L->atom = (char*)S[1]; // 创建单原子广义表
			L->atom = new char[2];
			L->atom[0] = S[1];
			L->atom[1] = '\0';

		}
		else // S为表
		{
			L->tag = LIST;
			p = L;
			SubString(sub, S, 2, StrLength(S) - 2); // 脱外层括号(去掉第1个字符和最后1个字符)给串sub
			do
			{ // 重复建n个子表
				hsub(sub, gsub); // 从sub中分离出表头串hsub
				CreateGList(p->ptr.hp, gsub);
				q = p;
				if (!StrEmpty(sub)) // 表尾不空
				{
					if (!(p = (GLNode*)malloc(sizeof(GLNode))))
						exit(OVERFLOW);
					p->tag = LIST;
					q->ptr.tp = p;
				}
			} while (!StrEmpty(sub));
			q->ptr.tp = NULL;
		}
	}
	return OK;
}
// 销毁广义表L
void DestroyGList(GList& L){ 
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
// 采用头尾链表存储结构，由广义表L复制得到广义表T。算法5.6
void CopyGList(GList& T, GList L){ 
	if (!L) // 复制空表
		T = NULL;
	else
	{
		T = (GList)malloc(sizeof(GLNode)); // 建表结点
		if (!T)
			exit(OVERFLOW);
		T->tag = L->tag;
		if (L->tag == ATOM)
			T->atom = L->atom; // 复制单原子
		else
		{
			CopyGList(T->ptr.hp, L->ptr.hp); // 递归复制子表
			CopyGList(T->ptr.tp, L->ptr.tp);
		}
	}
}
// 广义表求头操作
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
	tail = L->ptr.tp; // 直接指向尾部
	return OK;
}//取最后一个串
//GList GetHead(GList L)
//{ // 生成广义表L的表头元素，返回指向这个元素的指针
//	GList h, p;
//	if (!L) // 空表无表头
//		return NULL;
//	p = L->ptr.hp; // p指向L的表头元素
//	CopyGList(h, p); // 将表头元素复制给h
//	return h;
//}
//GList GetTail(GList L)
//{ // 将广义表L的表尾生成为广义表，返回指向这个新广义表的指针
//	GList t;
//	if (!L) // 空表无表尾
//		return NULL;
//	CopyGList(t, L->ptr.tp); // 将L的表尾拷给t
//	return t;
//}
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
void Traverse_GL(GList L, void(*v)(AtomType))
{ // 利用递归算法遍历广义表L
	if (L) // L不空
		if (L->tag == ATOM) // L为单原子
			v(L->atom);
		else // L为广义表
		{
			Traverse_GL(L->ptr.hp, v); // 递归遍历L的表头
			Traverse_GL(L->ptr.tp, v); // 递归遍历L的表尾
		}
}
//操作序列
//void ExecuteOperations(GList L, string ope) {
//	GList current = L;
//	for (int i = 0; ope[i] != '\0'; ++i) {
//		if (ope[i] == 'h') {
//			GList head;
//			if (GetHead(current, head) == OK) {
//				current = head;
//			}
//			else {
//				cout << " 操作错误！" << endl;
//			}
//		}
//		else if (ope[i] == 't') {
//			GList tail;
//			if (GetTail(current, tail) == OK) {
//				current = tail;
//			}
//			else {
//				cout << " 操作错误！" << endl;
//			}
//		}
//	}
//	PrintGList(current);
//	cout << endl;
//}
//void ExecuteOperations(GList L, string ope) {
//	GList current = L;
//
//	for (int i = 0; ope[i] != '\0'; ++i) {
//		if (ope[i] == 'h') {
//			GList head = nullptr;
//			if (GetHead(current, head) == OK) {
//				current = head;
//				PrintGList(head);
//			}
//			else {
//				cout << "操作 h 错误！" << endl;
//				return;
//			}
//		}
//		else if (ope[i] == 't') {
//			GList tail;
//			if (GetTail(current, tail) == OK) {
//				current = tail;
//			}
//			else {
//				cout << "操作 t 错误！" << endl;
//				return;
//			}
//		}
//	}
//	cout << "执行操作序列后结果: ";
//	PrintGList(current);
//	cout << endl;
//}
// 修改后的 ExecuteOperations 函数
void ExecuteOperations(GList L, string ope) {
	GList current = L;
	for (char op : ope) {
		if (op == 'h') {
			GList head;
			if (GetHead(current, head) == OK) {
				current = head;
			}
			else {
				cout << "操作 h 错误！" << endl;
				return;
			}
		}
		else if (op == 't') {
			GList tail;
			if (GetTail(current, tail) == OK && tail != NULL) {
				current = tail;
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
//int main() {
//	SString input;
//	GList L;
//	initGList(L);
//
//	char* cleaned_input = read_input();  // 使用多行输入
//	StrAssign(input, cleaned_input);
//	delete[] cleaned_input;
//
//	if (CreateGList(L, input) != OK) {
//		cout << "广义表创建失败！" << endl;
//		return 1;
//	}
//
//	cout << "初始广义表为: ";
//	PrintGList(L);
//	cout << endl;
//
//	string ope;
//	cout << "请输入操作序列(h表示head，t表示tail）：";
//	cin >> ope;
//
//	cout << "执行操作" << ope << ": ";
//	ExecuteOperations(L, ope);
//
//	return 0;
//}
// 测试函数
void test_operations() {
	// 测试用例1: (a,b,c) 执行 "th" 应得到 b
	{
		SString input;
		StrAssign(input, "(a,b,c)");
		GList L;
		initGList(L);
		CreateGList(L, input);
		cout << "测试用例1: 初始表: ";
		PrintGList(L);
		cout << "\n操作序列 \"th\": ";
		ExecuteOperations(L, "th"); // 应输出 b
		DestroyGList(L);
	}

	// 测试用例2: ((a,b),c,d) 执行 "th" 应得到 c
	{
		SString input;
		StrAssign(input, "((a,b),c,d)");
		GList L;
		initGList(L);
		CreateGList(L, input);
		cout << "测试用例2: 初始表: ";
		PrintGList(L);
		cout << "\n操作序列 \"th\": ";
		ExecuteOperations(L, "th"); // 应输出 c
		DestroyGList(L);
	}

	// 测试用例3: (a) 执行 "t" 应报错
	{
		SString input;
		StrAssign(input, "(a)");
		GList L;
		initGList(L);
		CreateGList(L, input);
		cout << "测试用例3: 初始表: ";
		PrintGList(L);
		cout << "\n操作序列 \"t\": ";
		ExecuteOperations(L, "t"); // 应提示错误
		DestroyGList(L);
	}
}

int main() {
	// 运行测试用例
	test_operations();

	// 用户交互模式
	SString input;
	GList L;
	initGList(L);
	char* chars = new char[1000];
	cout << "请输入广义表（支持多行，以空行结束）: ";
	cin.getline(chars, 1000, '\n'); // 读取单行输入
	StrAssign(input, chars);
	if (CreateGList(L, input) == OK) {
		cout << "初始广义表为: ";
		PrintGList(L);
		cout << endl;

		string ope;
		cout << "请输入操作序列(h/t，例如'th'): ";
		cin >> ope;
		ExecuteOperations(L, ope);
	}
	else {
		cout << "广义表创建失败！" << endl;
	}
	delete[] chars;
	DestroyGList(L);
	return 0;
}
