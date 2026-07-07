#include<iostream>
#include <set>
#include <string>
#include <sstream>
#include <vector>
using namespace std;
#define INFINITY INT_MAX
#define MAX_VERTEX_NUM 50
#define OVERFLOW -1
#define OK 1
#define ERROR 0
#define true 1
#define false 0
#define MAXSIZE 100
#define STAKINCREMENT 10
// 定义类型
typedef int Status;
typedef char InfoType;
typedef int VertexType;
typedef int QElemType;
// 邻接表
typedef struct ArcNode {
    int adjvex; // 该弧指向的顶点位置
    struct ArcNode* nextarc; // 指向下一条弧的指针
    InfoType* info; // 该弧的相关信息的指针
} ArcNode;//边节点
typedef struct VNode {
    VertexType data; // 顶点信息
    ArcNode* firstarc; // 指向第一条依附该点的弧的指针
} VNode, AdjList[MAX_VERTEX_NUM];//顶点
typedef struct {
    AdjList vertices;
    int vexnum, arcnum; // 图的当前顶点数和弧数
    int kind; // 图的种类标志
} ALGraph;//整个图结构
// 全局访问标志
bool visited[MAX_VERTEX_NUM] = { false };
vector<string> allCycles; // 动态数组，存储所有哈密顿回路（字符串形式）
// 找顶点下标
int LocateVex_AL(ALGraph& G, VertexType& e) {
    for (int k = 0; k < G.vexnum; k++) {
        if (G.vertices[k].data == e)
            return k;
    }
    return OVERFLOW;
}
// 创建邻接表
Status CreatUDN_AL(ALGraph& G) {
    cout << "请输入顶点数和边数：" << endl;
    int IncInfo = 0; // 假设无其他信息，IncInfo为0则各弧不含其他信息
    cin >> G.vexnum >> G.arcnum;
    // 输入顶点信息
    cout << "请输入每个顶点：" << endl;
    for (int i = 0; i < G.vexnum; ++i) {
        cin >> G.vertices[i].data;
        G.vertices[i].firstarc = NULL; // 初始化指针
    }
    cout << "请输入每条边（格式: 顶点1 顶点2）：" << endl;
    for (int k = 0; k < G.arcnum; ++k) {
        VertexType v1, v2;
        cin >> v1 >> v2;
        int i = LocateVex_AL(G, v1);
        int j = LocateVex_AL(G, v2);
        // 插入v2到v1的邻接表
        ArcNode* p1 = new ArcNode;
        p1->adjvex = j;
        p1->info = NULL;
        p1->nextarc = G.vertices[i].firstarc;
        G.vertices[i].firstarc = p1;
        // 插入v1到v2的邻接表
        ArcNode* p2 = new ArcNode;
        p2->adjvex = i;
        p2->info = NULL;
        p2->nextarc = G.vertices[j].firstarc;
        G.vertices[j].firstarc = p2;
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
            if (p->adjvex == start) {  // 找到回到起点的边
                // // 构造哈密顿回路的字符串表示
                // stringstream ss;
                // ss << G.vertices[start].data;  // 起点
                // for (int i = 0; i < G.vexnum; ++i) {
                //     ss << " " << G.vertices[path[i]].data;
                // }
                // ss << " " << G.vertices[start].data;  // 回到起点
                // allCycles.push_back(ss.str());
                string cycle = "";
                cycle += G.vertices[start].data;  // 起点
                for (int i = 0; i < G.vexnum; ++i) {
                    cycle += " ";
                    cycle += G.vertices[path[i]].data;
                }
                cycle += " ";
                cycle += G.vertices[start].data;  // 回到起点
                allCycles.push_back(cycle);
            }
            p = p->nextarc;
        }
        // 回溯：取消当前顶点的访问标记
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
    // 回溯：取消当前顶点的访问标记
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
        cout << "未找到以顶点 " << G.vertices[startVertex].data << " 为起点的哈密顿回路" << endl;
    }
    else {
        cout << "找到 " << allCycles.size() << " 条哈密顿回路：" << endl;
        for (const string& cycle : allCycles) {
            cout << "-" << cycle << endl;
        }
    }
}
int main() {
    ALGraph G;
    CreatUDN_AL(G);
    // 输出邻接表查看图的结构
    PrintAdjList(G);
    while (true) {
        cout << "\n请输入起点顶点（输入 0 退出）: ";
        VertexType startVertex;
        cin >> startVertex;
        // 退出条件
        if (startVertex == 0) {
            cout << "退出程序" << endl;
            break;
        }
        // 查找顶点下标
        int startIndex = LocateVex_AL(G, startVertex);
        if (startIndex == OVERFLOW) {
            cout << "错误：顶点不存在！请重新输入" << endl;
            continue;
        }
        // 从指定顶点出发查找所有哈密顿回路
        GetAllHamiltonianCycles(G, startIndex);
    }
    return 0;
}
