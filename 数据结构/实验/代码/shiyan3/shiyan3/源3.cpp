#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include <cstring>
#include "sstring.h"
using namespace std;

#define OK 1
#define ERROR 0
#define MAXSTRLEN 1024  // 定义最大字符串长度

typedef int Status;
//建立广义表的链式存储结构
typedef char* AtomType;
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

//=============== 核心函数实现 ===============
// 判断串的类型--当s分别为空串、原子串和其他形式串时，分别返回‘N’，‘E’和‘O’（代表Null, Element 和 Other)
char test(SString s) {
    if (s[0] == 0) return 'N';// 空串
    if (s[1] != '(' && s[1] != ')') return 'E';// 原子串
    return 'O';// 其他形式串
}

// 分割首项（支持嵌套括号）--获取子串第一项
Status hsub(SString& s, SString& h) {
    int n = StrLength(s);
    SString ch;
    int i = 0, k = 0;
    do {
        ++i;
        SubString(ch, s, i, 1);
        if (*ch == '(') ++k;
        else if (*ch == ')') --k;
    } while (i < n && (*ch != ',' || k != 0));

    if (i < n) {
        SubString(h, s, 1, i - 1);
        SString temp;
        SubString(temp, s, i + 1, n - i);
        StrCopy(s, temp);
    }
    else {
        StrCopy(h, s);
        ClearString(s);
    }
    return OK;
}

//=============== 广义表构建 ===============
Status CreateGList(GList& L, SString S) {
    SString emp;
    StrAssign(emp, "()");

    if (StrCompare(S, emp) == 0) {
        L = NULL;
        return OK;
    }

    char type = test(S);
    if (type == 'N') {
        return ERROR;
    }
    else if (type == 'E') {
        L = new GLNode;
        L->tag = ATOM;
        int len = S[0];
        L->atom = new char[len + 1];
        for (int i = 0; i < len; ++i)
            L->atom[i] = S[i + 1];
        L->atom[len] = '\0';
    }
    else {
        L = new GLNode;
        L->tag = LIST;
        GList p = L;
        SString sub;
        SubString(sub, S, 2, StrLength(S) - 2);

        do {
            SString gsub;
            hsub(sub, gsub);
            CreateGList(p->ptr.hp, gsub);
            if (!StrEmpty(sub)) {
                p->ptr.tp = new GLNode;
                p = p->ptr.tp;
                p->tag = LIST;
            }
        } while (!StrEmpty(sub));
        p->ptr.tp = NULL;
    }
    return OK;
}

//=============== 基本操作 ===============
Status GetHead(GList L, GList& head) {
    if (!L || L->tag != LIST) return ERROR;
    head = L->ptr.hp;
    return OK;
}

Status GetTail(GList L, GList& tail) {
    if (!L || L->tag != LIST) return ERROR;
    tail = L->ptr.tp;
    return OK;
}

//=============== 辅助函数 ===============
// 输入处理
void ReadGLString(SString& S) {
    char buffer[1000], * total = new char[10000];
    total[0] = '\0';
    cout << "请输入广义表（支持多行，Ctrl+Z结束）：" << endl;
    while (fgets(buffer, 999, stdin))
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

//=============== 演示操作 ===============
void ExecuteOps(GList L, const string& ops) {
    GList cur = L;
    for (char op : ops) {
        GList tmp;
        if (op == 'h') {
            if (GetHead(cur, tmp) != OK) {
                cout << "操作h错误！";
                return;
            }
            cur = tmp;
        }
        else if (op == 't') {
            if (GetTail(cur, tmp) != OK) {
                cout << "操作t错误！";
                return;
            }
            cur = tmp;
        }
    }

    cout << "操作结果：";
    if (!cur) cout << "()";
    else if (cur->tag == ATOM) cout << cur->atom;
    else {
        cout << "(";
        GList p = cur;
        while (p) {
            ExecuteOps(p->ptr.hp, "");
            if (p->ptr.tp) cout << ",";
            p = p->ptr.tp;
        }
        cout << ")";
    }
    cout << endl;
}

//=============== 主函数 ===============
int main() {
    SString input;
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
    return 0;
}