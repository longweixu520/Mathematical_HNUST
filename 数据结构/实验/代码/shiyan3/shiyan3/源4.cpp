#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cctype>
#include "sstring.h"
using namespace std;
#define OK 1
#define ERROR 0
#define MAXSTRLEN 1024 // 定义最大字符串长度
typedef int Status;
typedef char* AtomType;
//建立广义表的链式存储结构
typedef enum { ATOM, LIST } ElemTag;
typedef struct GLNode {
    ElemTag tag;
    union {
        AtomType atom;
        struct {
            struct GLNode* hp, * tp;
        } ptr;
    };
} GLNode, * GList;
// 读取多行+滤掉空格
char* ReadGLString() {
    char buffer[MAXSTRLEN], * total = new char[MAXSTRLEN];
    total[0] = '\0';
    cout << "请输入广义表（支持多行，Ctrl+Z结束）：" << endl;
    while (fgets(buffer, MAXSTRLEN, stdin))
        strcat(total, buffer);
    //处理空格
    char* cleaned = new char[strlen(total) + 1];
    int j = 0;
    for (int i = 0; total[i]; ++i)
        if (!isspace(total[i])) cleaned[j++] = total[i];
    cleaned[j] = '\0';
    delete[] total;
    return cleaned;
}
// 判断串的类型
char test(SString s) {
    if (s[0] == 0) return 'N';
    if (s[1] != '(' && s[1] != ')') return 'E';
    return 'O';
}
// 获取子串第一项
Status hsub(SString& s, SString& h) {
    int n = StrLength(s);
    if (n == 0) return ERROR;
    int i = 1, k = 0;
    char ch;
    do {
        ch = s[i++]; // 读取当前字符
        if (ch == '(') k++;// 处理括号嵌套
        else if (ch == ')') k--;// 防止不匹配的右括号
        if (ch == ',' && k == 0) {
            // 分割头部
            SubString(h, s, 1, i - 2);
            // 更新剩余部分
            SString temp;
            SubString(temp, s, i, n - i + 1);
            StrCopy(s, temp);
            return OK;
        }
    } while (i <= n && (ch != ',' || k != 0));
    // 处理最后一个元素或只有一个元素的情况
    StrCopy(h, s);
    ClearString(s);
    return OK;
}
//初初始化广义表
Status initGList(GList& L) {
    L = NULL;
    return OK;
}
//创建广义表
Status CreateGList(GList& L, SString S) {
    SString emp;
    StrAssign(emp, "()");
    if (StrCompare(S, emp) == 0) {
        L = NULL;
        return OK;
    }
    // 创建广义表节点
    L = new GLNode;
    if (!L) return OVERFLOW;
    if (test(S) == 'E') {
        L->tag = ATOM;
        L->atom = new char[StrLength(S) + 1];
        for (int i = 1; i <= S[0]; ++i)
            L->atom[i - 1] = S[i];
        L->atom[S[0]] = '\0';// 添加字符串结束符
    }
    else {
        L->tag = LIST;
        GList p = L;
        SString sub, hstr;
        SubString(sub, S, 2, StrLength(S) - 2);  // 去掉最外层括号
        do {
            hsub(sub, hstr);          
            CreateGList(p->ptr.hp, hstr);
            if (!StrEmpty(sub)) {
                p->ptr.tp = new GLNode;
                p = p->ptr.tp;
                p->tag = LIST;
                //p->ptr.hp = NULL; // 添加这一行
                //p->ptr.tp = NULL; // 添加这一行
            }
            else {
                p->ptr.tp = NULL;
            }
        } while (!StrEmpty(sub));
    }
    return OK;
}
// 取表头操作
Status GetHead(GList L, GList& head) {
    if (!L || L->tag == ATOM || !L->ptr.hp) return ERROR;
    head = L->ptr.hp;
    return OK;
}
// 取表尾操作
Status GetTail(GList L, GList& tail) {
    if (!L || L->tag == ATOM) return ERROR;
    tail = L->ptr.tp; // 直接指向原表的尾部链表
    return OK;
}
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
// 销毁广义表L
void DestroyGList(GList& L) {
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
//执行序列
void ExecuteOperations(GList L, string ope) {
    GList current = L;
    cout << "\n操作过程: "<<endl;
    for (int i = 0; ope[i] != '\0'; ++i) {
        if (ope[i] == 'h') {
            GList head;
            if (GetHead(current, head) == OK) {
                current = head;
                cout << "取 h -> ";
                PrintGList(head);
                cout << endl;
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
                cout << "取 t -> ";
                PrintGList(current);
                cout << endl;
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
//测试函数
int main() {
    SString input;
    GList L;
    initGList(L);
    char* s = ReadGLString();
    StrAssign(input, s);
    if (CreateGList(L, input) == OK) {
        cout << "初始广义表为: ";
        PrintGList(L);
        cout << endl;
        string ope;
        cout << "请输入操作序列(h表示取表头，t表示取表尾): ";
        cin >> ope;
        ExecuteOperations(L, ope);
    }
    else {
        cout << "广义表创建失败！" << endl;
    }
    delete[]s;
    DestroyGList(L);
    return 0;
}
