#include<iostream>
#include <set>
#include <string>
#include <vector>
#include<queue>
#include<map>
#include<climits>
using namespace std;

#define INFINITY INT_MAX
#define MAX_VERTEX_NUM 50
#define OK 1
#define OVERFLOW -1
#define ERROR 0
#define true 1
#define false 0
#define MAXSIZE 100
#define STAKINCREMENT 10

// 定义类型
typedef int Status;
typedef int InfoType;
typedef string VertexType; // 顶点名称类型
typedef int QElemType;

// 邻接表
// 边节点结构
typedef struct ArcNode {
    int adjvex; // 该弧指向的顶点位置
    struct ArcNode* nextarc; // 指向下一条弧的指针
    InfoType* info; // 该弧的相关信息的指针——权值
} ArcNode;

// 顶点结构
typedef struct VNode {
    VertexType data; // 顶点信息
    ArcNode* firstarc; // 指向第一条依附该点的弧的指针
} VNode, AdjList[MAX_VERTEX_NUM];

// 整个图结构
typedef struct {
    AdjList vertices;
    int vexnum, arcnum; // 图的当前顶点数和弧数
    int kind; // 图的种类标志
} ALGraph;

// 全局访问标志
bool visited[MAX_VERTEX_NUM] = { false };
vector<string> allCycles; // 动态数组，存储所有哈密顿回路（字符串形式）

// 找找顶点在邻接表中顶点下标
int LocateVex_AL(ALGraph& G, VertexType& e) {
    for (int k = 0; k < G.vexnum; k++) {
        if (G.vertices[k].data == e)
            return k;
    }
    return OVERFLOW;
}

// 创建无向图邻接表
Status CreatUDN_AL(ALGraph& G, bool withWeight) {
    cout << "请输入顶点数和边数：" << endl;
    while (!(cin >> G.vexnum >> G.arcnum)) {
        cout << "输入格式不对，请输入整数类型！" << endl;
        cin.clear(); //清除错误状态
        cin.ignore(INT_MAX, '\n');//丢弃这一行
        cout << "请重新输入顶点数和边数：" << endl;
    }
    if (G.vexnum > MAX_VERTEX_NUM || G.vexnum <= 0) {
        cout << "错误：顶点个数必须在 1 到 " << MAX_VERTEX_NUM << " 之间！" << endl;
        return ERROR;
    }
    //输入顶点
    cout << "请输入" << G.vexnum << "个城市名称: " << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << "第 " << i + 1 << " 个城市（顶点）: ";
        cin >> G.vertices[i].data;
        G.vertices[i].firstarc = NULL;
    }
    // 输入边
    while (true) {
        cout << (withWeight ? "请输入每条边（格式: 顶点1 顶点2 路径长度）：" : "请输入每条边（格式: 顶点1 顶点2）：") << endl;
        int edgeCount = 0;
        bool edgeInputError = false;
        while (edgeCount < G.arcnum) {
            VertexType v1, v2;
            InfoType w = 1;  // 默认权值为1（无权图） 
            // 输入边两个顶点和权值
            if (!(cin >> v1 >> v2)) {
                cout << "输入格式不对，请输入两个合法的顶点！" << endl;
                cin.clear(); cin.ignore(INT_MAX, '\n');
                edgeInputError = true; break;
            }
            if (withWeight) {
                if (!(cin >> w)) {
                    cout << "权值输入错误，请重新输入！" << endl;
                    cin.clear(); cin.ignore(INT_MAX, '\n');
                    edgeInputError = true; break;
                }
            }
            int m = LocateVex_AL(G, v1);
            int n = LocateVex_AL(G, v2);
            if (m == OVERFLOW || n == OVERFLOW) {
                cout << "错误：输入的顶点不存在！请重新输入！" << endl;
                edgeInputError = true; break;
            }

            // 检查边是否已存在（双向检查）
            bool edgeExists = false;
            ArcNode* p = G.vertices[m].firstarc;
            while (p != NULL) {
                if (p->adjvex == n) {
                    edgeExists = true;
                    break;
                }
                p = p->nextarc;
            }

            if (!edgeExists) {
                // 添加v1→v2边（头插法）
                ArcNode* p1 = new ArcNode;
                p1->adjvex = n;
                p1->info = new InfoType(w);
                p1->nextarc = G.vertices[m].firstarc;
                G.vertices[m].firstarc = p1;

                // 添加v2→v1边（头插法）
                ArcNode* p2 = new ArcNode;
                p2->adjvex = m;
                p2->info = new InfoType(w);
                p2->nextarc = G.vertices[n].firstarc;
                G.vertices[n].firstarc = p2;

                edgeCount++;
            }
            else {
                cout << "警告：边 " << v1 << "-" << v2 << " 已存在，跳过添加！" << endl;
                // 仍然计入已添加边数，避免无限循环
                //edgeCount++;
            }
        }
        if (edgeInputError) {
            // 清除可能残留的错误输入
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            continue;
        }
        break;
    }
    return OK;
}

// 输出邻接表
void PrintAdjList(ALGraph G) {
    cout << "邻接表表示：" << endl;
    for (int i = 0; i < G.vexnum; ++i) {
        cout << "[" << i << "] 顶点 " << G.vertices[i].data << " -> ";
        ArcNode* p = G.vertices[i].firstarc;
        while (p) {
            cout << G.vertices[p->adjvex].data << " ";
            p = p->nextarc;
        }
        cout << endl;
    }
}

// 使用深度优先搜索(DFS)结合回溯算法查找所有哈密顿回路
void FindAllHamiltonianCycles(ALGraph G, int start, int current, int path[], int pos) {
    // 将当前顶点加入路径并标记为已访问
    path[pos] = current;
    visited[current] = true;
    // 如果已经访问了所有顶点
    if (pos == G.vexnum - 1) { 
        // 检查是否可以回到起点形成回路
        ArcNode* p = G.vertices[current].firstarc;
        while (p != NULL) {
            if (p->adjvex == start) {// 找到回到起点的边
                // 构造哈密顿回路的字符串表示
                string cycle = G.vertices[start].data;
                for (int i = 0; i < G.vexnum; ++i) {
                    cycle += " " + G.vertices[path[i]].data;// 起点
                }
                cycle += " " + G.vertices[start].data;// 回到起点
                allCycles.push_back(cycle);
            }
            p = p->nextarc;
        }
        // 回溯-取消当前顶点的访问标记
        visited[current] = false;
        return;
    }
    // 递归访问当前顶点的所有未访问邻接顶点
    ArcNode* p = G.vertices[current].firstarc;
    while (p != NULL) {
        int next = p->adjvex;
        if (!visited[next]) {
            FindAllHamiltonianCycles(G, start, next, path, pos + 1);
        }
        p = p->nextarc;
    }
    // 回溯-取消当前顶点的访问标记
    visited[current] = false;
}

//初始化并调用递归函数查找所有哈密顿回路
void GetAllHamiltonianCycles(ALGraph G, int startVertex) {
    allCycles.clear(); // 清空之前找到的回路
    int path[MAX_VERTEX_NUM]; // 存储当前路径
    // 常规方法初始化 path 数组为 -1
    for (int i = 0; i < MAX_VERTEX_NUM; ++i) {
        path[i] = -1;
    }
    // 重置访问标记为 false
    for (int i = 0; i < MAX_VERTEX_NUM; ++i) {
        visited[i] = false;
    }
    // 标记起点为已访问，并将其加入路径
    visited[startVertex] = true;
    path[0] = startVertex;
    // 从起点开始递归查找哈密顿回路
    FindAllHamiltonianCycles(G, startVertex, startVertex, path, 0);
    // 输出查找结果
    if (allCycles.empty()) {
        cout << "未找到以城市（顶点） " << G.vertices[startVertex].data << " 为起点的回路" << endl;
    }
    else {
        cout << "找到 " << allCycles.size() << " 条哈密顿回路：" << endl;
        for (size_t i = 0; i < allCycles.size(); ++i) {
            cout << "-" << allCycles[i] << endl;
        }
    }
}
// Floyd输出路径
void PrintFloydPath(int P[][MAX_VERTEX_NUM], int i, int j, vector<VertexType>& path, const ALGraph& G) {
    if (i != j && P[i][j] != -1) {
        PrintFloydPath(P, i, P[i][j], path, G);
        path.push_back(G.vertices[P[i][j]].data);
        PrintFloydPath(P, P[i][j], j, path, G);
    }
}
// Floyd算法实现最短路径
void ShortestPath_FLOYD(ALGraph G) {
    int D[MAX_VERTEX_NUM][MAX_VERTEX_NUM];// 距离矩阵
    int P[MAX_VERTEX_NUM][MAX_VERTEX_NUM];// 路径矩阵
    int n = G.vexnum;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            D[i][j] = (i == j) ? 0 : INFINITY;
            P[i][j] = -1;
        }
    // 设置边的初始权值
    for (int i = 0; i < n; ++i) {
        ArcNode* p = G.vertices[i].firstarc;
        while (p) {
            D[i][p->adjvex] = *(p->info);
            P[i][p->adjvex] = -1;
            p = p->nextarc;
        }
    }
    // Floyd
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (D[i][k] != INFINITY && D[k][j] != INFINITY && D[i][j] > D[i][k] + D[k][j]) {
                    D[i][j] = D[i][k] + D[k][j];
                    P[i][j] = k;
                }

    cout << "请输入起点城市和终点城市名称，用空格隔开：";
    VertexType from, to;
    cin >> from >> to;
    int i = LocateVex_AL(G, from);
    int j = LocateVex_AL(G, to);
    if (i == OVERFLOW || j == OVERFLOW) {
        cout << "城市不存在！" << endl;
        return;
    }
    if (D[i][j] == INFINITY) {
        cout << from << " 到 " << to << " 不可达" << endl;
        return;
    }
    // 输出结果
    cout << from << " 到 " << to << " 最短路径长度为：" << D[i][j] << endl;
    cout << "路径为：" << from;
    vector<VertexType> path;
    PrintFloydPath(P, i, j, path, G);
    for (size_t k = 0; k < path.size(); ++k) cout << " -> " << path[k];
    cout << " -> " << to << endl;
}


int main() {
    ALGraph G;
    bool weighted;
    cout << "是否需要输入城市间的路长？(1-是, 0-否): ";
    cin >> weighted;

    while (CreatUDN_AL(G, weighted) != OK) cout << "图创建失败，请重新输入！\n";

    while (true) {
        cout << "\n====== 周游世界游戏操作菜单 ======" << endl;
        cout << "1. 输出邻接表结构" << endl;
        cout << "2. 查找回路" << endl;
        cout << "3. 最短路径" << endl;
        cout << "0. 退出程序" << endl;
        cout << "请输入功能编号：";
        int choice;
        cin >> choice;
        if (choice == 0) {
            cout << "退出程序" << endl;
            break;
        }
        if (choice == 1) {
            PrintAdjList(G);
        }
        else if (choice == 2) {
            cout << "请输入起点城市（城市名称）: ";
            VertexType startVertex;
            cin >> startVertex;
            int startIndex = LocateVex_AL(G, startVertex);
            if (startIndex == OVERFLOW) {
                cout << "城市不存在" << endl;
                continue;
            }
            GetAllHamiltonianCycles(G, startIndex);
        }
        else if (choice == 3) {
            ShortestPath_FLOYD(G);
        }
        else {
            cout << "无效选项，请重新输入!" << endl;
        }
    }
    return 0;
}
