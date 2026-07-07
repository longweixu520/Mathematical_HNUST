#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXSTRLEN 255
#define OK 1
#define ERROR 0
#define OVERFLOW -2

typedef unsigned char SString[MAXSTRLEN + 1];
typedef enum { ATOM, LIST } ElemTag;
typedef struct GLNode {
    ElemTag tag;
    union {
        char atom[MAXSTRLEN + 1];  // 用于存储原子
        struct { struct GLNode* hp, * tp; } ptr;  // 指针，用于存储子表
    };
} GLNode, * GList;

void RemoveSpaces(char* str) {
    if (!str) return;
    char* p = str, * q = str;
    while (*p) {
        if (!isspace((unsigned char)*p)) *q++ = *p;
        p++;
    }
    *q = '\0';
}

void InitGlist(GList* L) {
    *L = NULL;
}

int StrCompare(SString S1, SString S2) {
    if (S1[0] != S2[0]) return S1[0] - S2[0];
    for (int i = 1; i <= S1[0]; i++)
        if (S1[i] != S2[i]) return S1[i] - S2[i];
    return 0;
}

int StrLength(SString S) {
    return S[0];
}

int Strempty(SString S) {
    return S[0] == 0;
}

int SubString(SString Sub, SString S, int pos, int len) {
    if (pos < 1 || pos > S[0] || len < 0 || len > S[0] - pos + 1)
        return ERROR;
    Sub[0] = len;
    for (int i = 1; i <= len; i++)
        Sub[i] = S[pos + i - 1];
    return OK;
}

void Sever(SString sub, SString hsub) {
    int n = sub[0];
    int level = 0;
    int i = 1;

    // 找到第一个独立的子串
    while (i <= n) {
        if (sub[i] == '(') level++;
        else if (sub[i] == ')') level--;
        if (level == 0 && sub[i] == ',') break; // 在括号匹配的情况下遇到逗号
        i++;
    }

    if (i <= n) {
        // 分割字符串
        SubString(hsub, sub, 1, i - 1); // 提取 hsub
        SubString(sub, sub, i + 1, n - i); // 提取剩余的 sub
    }
    else {
        // 如果没有逗号，整个字符串是 hsub，剩余的 sub 为空
        SubString(hsub, sub, 1, n);
        Strempty(sub); // 清空 sub
    }
}

char test(SString s) {
    if (s[0] == 0) return 'N';
    if (s[0] == 2 && s[1] == '(' && s[2] == ')') return 'N';

    int i = 1;
    while (i <= s[0]) {
        if (s[i] == '(' || s[i] == ')' || s[i] == ',') return 'O';
        if (!isalnum((unsigned char)s[i])) return 'O';
        i++;
    }
    return 'E';
}

GList CreateAtomNode(SString s) {
    GList node = (GList)malloc(sizeof(GLNode));
    if (!node) exit(OVERFLOW);
    node->tag = ATOM;
    int len = s[0];
    if (len > MAXSTRLEN) return NULL;

    strncpy(node->atom, (const char*)s + 1, len);
    node->atom[len] = '\0';
    return node;
}

void FreeGList(GList L) {
    if (!L) return;
    if (L->tag == LIST) {
        FreeGList(L->ptr.hp);
        FreeGList(L->ptr.tp);
    }
    free(L);
}

int CreateGList(GList* L, SString S) {
    if (S[0] == 0) return ERROR;
    char type = test(S);

    if (type == 'N') {
        *L = NULL;
        return OK;
    }
    else if (type == 'E') {
        *L = CreateAtomNode(S);
        return (*L != NULL) ? OK : OVERFLOW;
    }
    else {
        *L = (GList)malloc(sizeof(GLNode));
        if (!*L) exit(OVERFLOW);
        (*L)->tag = LIST;

        SString sub;
        if (S[1] == '(' && S[S[0]] == ')') {
            // 去掉外层括号
            SubString(sub, S, 2, S[0] - 2);
        }
        else {
            // 如果没有外层括号，直接使用原字符串
            SubString(sub, S, 1, S[0]);
        }

        GList tail = *L;
        while (!Strempty(sub)) {
            SString hsub;
            Sever(sub, hsub);

            GList new_node = (GList)malloc(sizeof(GLNode));
            if (!new_node) exit(OVERFLOW);
            new_node->tag = LIST;
            new_node->ptr.tp = NULL;

            char htype = test(hsub);
            if (htype == 'O') {
                SString content;
                SubString(content, hsub, 2, hsub[0] - 2); // 去掉括号
                if (CreateGList(&new_node->ptr.hp, content) != OK) {
                    return ERROR;
                }
            }
            else if (htype == 'E') {
                int atom_len = hsub[0];
                if (atom_len > MAXSTRLEN) return ERROR;
                strncpy(new_node->atom, (const char*)hsub + 1, atom_len);
                new_node->atom[atom_len] = '\0';
                new_node->tag = ATOM;
            }
            else {
                return ERROR;
            }

            tail->ptr.tp = new_node;
            tail = new_node;
        }
        return OK;
    }
}

void printGList(GList L, int depth) {
    if (!L) {
        printf("%*s()\n", depth * 2, "");
        return;
    }
    if (L->tag == ATOM) {
        printf("%*s%s\n", depth * 2, "", L->atom);
        return;
    }
    printf("%*s(\n", depth * 2, "");
    printGList(L->ptr.hp, depth + 1);
    printf("%*s)\n", depth * 2, "");
}

GList GetTail(GList L) {
    if (!L || L->tag != LIST) return NULL;
    return L->ptr.tp;
}

GList GetHead(GList L) {
    if (!L || L->tag != LIST) return NULL;
    return L->ptr.hp;
}

int main() {
    GList L;
    InitGlist(&L);

    SString input = "(( ),(e1),(abe,(e2,c,dd)))";
    printf("输入字符串: \"%s\"\n", input);

    RemoveSpaces(input);
    printf("处理后字符串: \"%s\"\n", input);

    if (CreateGList(&L, input) != OK) {
        printf("创建广义表失败！\n");
        return ERROR;
    }

    printf("\n广义表结构:\n");
    printGList(L, 0);

    GList head = GetHead(L);
    GList tail = GetTail(L);

    printf("\n表头（第一个元素）:\n");
    printGList(head, 0);

    printf("\n表尾（后续元素）:\n");
    printGList(tail, 0);

    if (tail && tail->tag == LIST) {
        GList tail_head = GetHead(tail);
        GList tail_tail = GetTail(tail);

        printf("\n表尾的第二个元素:\n");
        printGList(tail_head, 0);

        printf("\n表尾的第三个元素:\n");
        printGList(tail_tail, 0);

        if (tail_tail && tail_tail->tag == LIST) {
            GList sub_head = GetHead(tail_tail);
            GList sub_tail = GetTail(tail_tail);

            printf("\n第三个元素的原子部分:\n");
            printGList(sub_head, 0);

            printf("\n第三个元素的子表:\n");
            printGList(sub_tail, 0);
        }
    }

    FreeGList(L);
    return OK;
}