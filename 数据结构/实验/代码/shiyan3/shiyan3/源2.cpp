#include <iostream>
#include <string>
#include <cctype>

using namespace std;

enum ElemTag { ATOM, LIST };

struct GLNode {
    ElemTag tag;
    union {
        string atom;
        struct {
            GLNode* hp;
            GLNode* tp;
        };
    };

    // 构造原子
    GLNode(string val) : tag(ATOM), atom(val) {}

    // 构造子表节点
    GLNode(GLNode* h = nullptr, GLNode* t = nullptr) : tag(LIST), hp(h), tp(t) {}
};

using GList = GLNode*;

// 移除空格
string removeSpaces(const string& s) {
    string res;
    for (char c : s) if (!isspace(c)) res += c;
    return res;
}

// 测试类型
char test(const string& s) {
    if (s.empty()) return 'N';
    if (s[0] != '(') return 'E';
    return 'O';
}

// 分割首项（支持嵌套括号）
void hsub(const string& s, string& h, string& rest) {
    int level = 0;
    size_t i = 0;
    for (; i < s.size(); ++i) {
        if (s[i] == '(') level++;
        else if (s[i] == ')') level--;
        else if (s[i] == ',' && level == 0) break;
    }
    h = s.substr(0, i);
    rest = (i < s.size()) ? s.substr(i + 1) : "";
}

// 解析原子串
string parseAtom(const string& s, size_t& i) {
    string atom;
    while (i < s.size() && isalnum(s[i])) {
        atom += s[i++];
    }
    return atom;
}

// 创建广义表
GList CreateGList(const string& s) {
    if (s.empty()) return nullptr;
    if (s[0] != '(') return new GLNode(s); // 原子节点

    string content = s.substr(1, s.size() - 2); // 去除外围括号
    string first, rest;
    hsub(content, first, rest);
    GList head = CreateGList(first);
    GList tail = CreateGList(rest.empty() ? "" : "(" + rest + ")");
    return new GLNode(head, tail);
}

// 打印广义表
void PrintGList(GList L) {
    if (!L) {
        cout << "()";
        return;
    }
    if (L->tag == ATOM) {
        cout << L->atom;
    }
    else {
        cout << "(";
        GLNode* cur = L;
        while (cur) {
            PrintGList(cur->hp);
            cur = cur->tp;
            if (cur) cout << ",";
        }
        cout << ")";
    }
}

// 取表头
GList Head(GList L) {
    if (!L || L->tag != LIST) return nullptr;
    return L->hp;
}

// 取表尾
GList Tail(GList L) {
    if (!L || L->tag != LIST) return nullptr;
    return L->tp;
}

// 主程序
int main() {
    string inputLine, totalInput;
    cout << "请输入广义表（多行，输入结束后 Ctrl+D / Ctrl+Z）：" << endl;
    while (getline(cin, inputLine)) totalInput += inputLine;

    string cleaned = removeSpaces(totalInput);
    GList L = CreateGList(cleaned);

    cin.clear(); // 清除 EOF 标志
    string ops;
    cout << "请输入操作序列（例如 tth）：" << endl;
    getline(cin, ops);

    GList cur = L;
    for (char c : ops) {
        if (c == 'h') cur = Head(cur);
        else if (c == 't') cur = Tail(cur);
    }

    cout << "操作结果为：";
    PrintGList(cur);
    cout << endl;

    return 0;
}
