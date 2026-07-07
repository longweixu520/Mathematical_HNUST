//#include<iostream>
//#include<stdio.h>
//#include <set>
//#include <string>
//#include <sstream>
//#include <vector>
//
//using namespace std;
//#define INFINITY INT_MAX
//#define MAX_VERTEX_NUM 50
//#define OVERFLOW -1
//#define OK 1
//#define ERROR 0
//#define true 1
//#define false 0
//#define MAXSIZE 100
//#define STAKINCREMENT 10
//typedef int Status;
//typedef char InfoType;
//typedef int VertexType;
//typedef int QElemType;
//
//// 邻接表
//typedef struct ArcNode {
//    int adjvex; // 该弧指向的顶点位置
//    struct ArcNode* nextarc; // 指向下一条弧的指针
//    InfoType* info; // 该弧的相关信息的指针
//} ArcNode;
//
//typedef struct VNode {
//    VertexType data; // 顶点信息
//    ArcNode* firstarc; // 指向第一条依附该点的弧的指针
//} VNode, AdjList[MAX_VERTEX_NUM];
//
//typedef struct {
//    AdjList vertices;
//    int vexnum, arcnum; // 图的当前顶点数和弧数
//    int kind; // 图的种类标志
//} ALGraph;
//
//// 全局访问标志
//bool visited[MAX_VERTEX_NUM] = { false };
//vector<string> allCycles; // 存储所有哈密顿回路（字符串形式）
//
//// 找顶点下标
//int LocateVex_AL(ALGraph& G, VertexType& e) {
//    for (int k = 0; k < G.vexnum; k++) {
//        if (G.vertices[k].data == e)
//            return k;
//    }
//    return OVERFLOW;
//}
//
//// 创建邻接表
//Status CreatUDN_AL(ALGraph& G) {
//    cout << "请输入顶点数和边数：" << endl;
//    int IncInfo = 0; // 假设无其他信息，IncInfo为0则各弧不含其他信息
//    cin >> G.vexnum >> G.arcnum;
//    // 输入顶点信息
//    cout << "请输入每个顶点：" << endl;
//    for (int i = 0; i < G.vexnum; ++i) {
//        cin >> G.vertices[i].data;
//        G.vertices[i].firstarc = NULL; // 初始化指针
//    }
//    cout << "请输入每条边（格式: 顶点1 顶点2）：" << endl;
//    for (int k = 0; k < G.arcnum; ++k) {
//        VertexType v1, v2;
//        cin >> v1 >> v2;
//        int i = LocateVex_AL(G, v1);
//        int j = LocateVex_AL(G, v2);
//        // 插入v2到v1的邻接表
//        ArcNode* p1 = new ArcNode;
//        p1->adjvex = j;
//        p1->info = NULL;
//        p1->nextarc = G.vertices[i].firstarc;
//        G.vertices[i].firstarc = p1;
//        // 插入v1到v2的邻接表
//        ArcNode* p2 = new ArcNode;
//        p2->adjvex = i;
//        p2->info = NULL;
//        p2->nextarc = G.vertices[j].firstarc;
//        G.vertices[j].firstarc = p2;
//    }
//    return OK;
//}
//
//// 输出邻接表
//void PrintAdjList(ALGraph G) {
//    cout << "邻接表表示：" << endl;
//    for (int i = 0; i < G.vexnum; ++i) {
//        cout << i << ":" << G.vertices[i].data << " -> ";
//        ArcNode* p = G.vertices[i].firstarc;
//        while (p) {
//            cout << G.vertices[p->adjvex].data << " ";
//            p = p->nextarc;
//        }
//        cout << endl;
//    }
//}
//
//// 找到所有哈密顿回路
//void FindAllHamiltonianCycles(ALGraph G, int start, int current, int path[], int pos) {
//    path[pos] = current; // 记录当前顶点到路径
//    visited[current] = true; // 标记为已访问
//
    //if (pos == G.vexnum - 1) { // 已访问所有顶点（pos从0开始，vexnum-1为最后一个顶点）
    //    // 检查当前顶点是否能回到起点
    //    ArcNode* p = G.vertices[current].firstarc;
    //    while (p != NULL) {
    //        if (p->adjvex == start) { // 找到回路
    //            // 生成回路字符串（包含起点和终点）
    //            stringstream ss;
    //            ss << G.vertices[start].data << " "; // 起点
    //            for (int i = 0; i < G.vexnum; ++i) {
    //                ss << G.vertices[path[i]].data << " ";
    //            }
    //            ss << G.vertices[start].data; // 终点（回到起点）
    //            allCycles.push_back(ss.str());
    //        }
    //        p = p->nextarc;
    //    }
    //    visited[current] = false; // 回溯前取消标记
    //    return;
    //}
//
//    // 遍历当前顶点的所有邻接顶点
//    ArcNode* p = G.vertices[current].firstarc;
//    while (p != NULL) {
//        int next = p->adjvex;
//        if (!visited[next]) { // 未访问过的顶点
//            FindAllHamiltonianCycles(G, start, next, path, pos + 1); // 递归探索下一个顶点
//        }
//        p = p->nextarc;
//    }
//
//    visited[current] = false; // 回溯：取消当前顶点的访问标记
//    path[pos] = -1; // 清空当前路径位置
//}
//
//// 包装函数：初始化并调用递归函数
//void GetAllHamiltonianCycles(ALGraph G, int startVertex) {
//    allCycles.clear(); // 清空历史记录
//    int path[MAX_VERTEX_NUM] = { -1 }; // 路径数组（存储顶点下标）
//    memset(visited, false, sizeof(visited)); // 重置访问标记
//
//    visited[startVertex] = true; // 标记起点为已访问
//    path[0] = startVertex; // 路径起点为startVertex
//
//    FindAllHamiltonianCycles(G, startVertex, startVertex, path, 0); // 从起点开始递归
//
//    // 输出所有回路
//    if (allCycles.empty()) {
//        cout << "未找到以顶点 " << G.vertices[startVertex].data << " 为起点的哈密顿回路" << endl;
//    }
//    else {
//        cout << "找到 " << allCycles.size() << " 条哈密顿回路：" << endl;
//        for (const string& cycle : allCycles) {
//            cout << "- " << cycle << endl;
//        }
//    }
//}
//
//int main() {
//    ALGraph G;
//    CreatUDN_AL(G);
//    //PrintAdjList(G);
//
//    //for (int i = 0; i < G.vexnum; ++i) {
//    //    cout << "\n从顶点 " << G.vertices[i].data << " 出发：" << endl;
//    //    GetAllHamiltonianCycles(G, i); // 从每个顶点出发调用包装函数
//    //}
//    // 循环输入起点顶点，支持多次查询
//    while (true) {
//        cout << "\n请输入起点顶点（输入 '0' 退出）: ";
//        VertexType startVertex;
//        cin >> startVertex;
//
//        // 退出条件
//        if (startVertex == '0') {
//            cout << "退出程序" << endl;
//            break;
//        }
//
//        // 查找顶点下标
//        int startIndex = LocateVex_AL(G, startVertex);
//        if (startIndex == OVERFLOW) {
//            cout << "错误：顶点不存在！请重新输入" << endl;
//            continue;
//        }
//
//        //从每个顶点出发调用包装函数
//        GetAllHamiltonianCycles(G, startVertex);
//    }
//    return 0;
//}