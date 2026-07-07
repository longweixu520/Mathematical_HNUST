//1.建立无向图的邻接矩阵存储并输出
//2.建立图的邻接表存储并在此基础上实现图的深度优先遍历和广度优先遍历。
#include<iostream>
#include<stdio.h>
using namespace std;

#define INFINITY INT_MAX
#define MAX_VERTEX_NUM 20
#define OK 1
#define ERROR 0
#define true 1
#define false 0
#define MAXSIZE 100
#define STAKINCREMENT 10

typedef int Status;
typedef int VRType;//顶点关系类型。无权图1、0表示相邻与否；带权图表示权值
typedef char InfoType;//
typedef char VertexType;//
typedef char QElemType;
// 邻接矩阵存储
typedef enum{DG, DN, UDG, UDN }GraphKind;
typedef struct ArcCell {
	VRType adj;
	InfoType* info;//该弧相关信息的指针
}ArcCell,AdjMatrix[MAX_VERTEX_NUM][MAX_VERTEX_NUM];
typedef struct {
	VertexType vexs[MAX_VERTEX_NUM];//顶点向量
	AdjMatrix arcs;//邻接矩阵
	int vexnum, arcnum;//图的当前顶点数和弧数
	GraphKind kind;//图的种类标志
}MGraph;
//邻接表
typedef struct ArcNode {
	int adjvex;//该弧指向的顶点位置
	struct ArcNode* nextarc;//指向下一条弧的指针
	InfoType* info;//该弧的相关信息的指针
}ArcNode;
typedef struct VNode {
	VertexType data;//顶点信息
	ArcNode* firstarc;//指向第一条依附该点的弧的指针
}VNode,AdjList[MAX_VERTEX_NUM];
typedef struct {
	AdjList vertices;
	int vexnum, arcnum;//图的当前顶点数和弧数
	int kind;//图的种类标志
}ALGraph;
//队列
typedef struct {
	QElemType* base;
	int front;
	int rear;
	int stacksize;
} SqQueue;
//Status CreatGraph(MGraph &G) {
//	cout << "请输入图的种类标志";
//	cin>> G.kind;
//	G.vexnum = 0;
//	switch(G.kind){
//	//case DG:return CreatDG(G); //有向图
//	//case DN:return CreatDN(G);//有向网
//	//case UDG:return CreatUDG(G);//无向图
//	case UDN:return CreatUDN(G);//无向网
//	default:return ERROR;
//	}
//}

// 全局访问标志
bool visited[MAX_VERTEX_NUM] = { false };
//找顶点下标
int LocateVex_M(MGraph& G, VertexType& e) {
	for (int k = 0;k < G.vexnum;k++) {
		if (G.vexs[k] == e)
			return k;
	}
	return -1;
}
//创建无向网
Status CreatUDN_M(MGraph& G) {
	cout << "请输入顶点数和边数：" << endl;
	int IncInfo = 0; // 假设无额外信息
	cin >> G.vexnum >> G.arcnum >>IncInfo;//IncInfo为0则各弧不含其他信息
	cout << "请输入构造的顶点向量：" << endl;
	for (int i = 0;i < G.vexnum;++i) {
		cin >> G.vexs[i];//构造顶点向量
	}
	for (int i = 0;i < G.vexnum;++i) {
		for (int j = 0;j < G.vexnum;++j) {
			G.arcs[i][j] = {INFINITY, NULL};//初始化邻接矩阵
		}
	}
	cout << "请输入每条边（格式: 顶点1 顶点2 权值）：" << endl;
	for (int k = 0;k < G.arcnum;++k) {
		VertexType v1, v2;
		int w = 0;//权值
		
		cin >> v1 >> v2 >> w;//输入边的依附顶点和权值
		int i = LocateVex_M(G, v1);
		int j = LocateVex_M(G, v2);
		/*G.arcs[i][j].adj = w;
		if (IncInfo)
			Input(*G.arcs[i][j].info);
		G.arcs[i][j] = G.arcs[i][j];*/
		G.arcs[i][j].adj = w;
		G.arcs[j][i] = G.arcs[i][j]; // 无向图对称
	}
	return OK;
}

//输出邻接矩阵
void PrintAdjMatrix(MGraph G) {
	cout << "邻接矩阵表示：" << endl;
	cout << "   ";
	for (int i = 0; i < G.vexnum; ++i) {
		cout << G.vexs[i] << "  ";
	}
	cout << endl;
	for (int i = 0; i < G.vexnum; ++i) {
		cout << G.vexs[i] << "  ";
		for (int j = 0; j < G.vexnum; ++j) {
			if (G.arcs[i][j].adj == INFINITY)
				cout << "∞  "; // 无边
			else
				cout << G.arcs[i][j].adj << "  ";
		}
		cout << endl;
	}
}
//找顶点下标
int LocateVex_AL(ALGraph& G, VertexType& e) {
	for (int k = 0;k < G.vexnum;k++) {
		if (G.vertices[k].data == e)
			return k;
	}
	return -1;
}
//创建邻接表
Status CreatUDN_AL(ALGraph &G) {
	cout << "请输入顶点数和边数：" << endl;
	int IncInfo = 0; // 假设无额外信息
	cin >> G.vexnum >> G.arcnum >> IncInfo;//IncInfo为0则各弧不含其他信息
	// 输入顶点信息
	cout << "请输入每个顶点：" << endl;
	for (int i = 0; i < G.vexnum; ++i) {
		cin >> G.vertices[i].data;
		G.vertices[i].firstarc = NULL; // 初始化指针
	}
	cout << "请输入每条边（格式: 顶点1 顶点2 权值）：" << endl;
	for (int k = 0; k < G.arcnum; ++k) {
		VertexType v1, v2;
		int w;
		cin >> v1 >> v2 >> w;

		int i = LocateVex_AL(G, v1);
		int j = LocateVex_AL(G, v2);

		// 插入v2到v1的邻接表
		ArcNode* p1 = new ArcNode;
		p1->adjvex = j;
		p1->info = NULL; // 如有附加信息，可处理
		p1->nextarc = G.vertices[i].firstarc;
		G.vertices[i].firstarc = p1;

		// 插入v1到v2的邻接表（因为是无向图）
		ArcNode* p2 = new ArcNode;
		p2->adjvex = i;
		p2->info = NULL;
		p2->nextarc = G.vertices[j].firstarc;
		G.vertices[j].firstarc = p2;
	}
	return OK;
}

//并输出
void PrintAdjList(ALGraph G) {
	cout << "邻接表表示：" << endl;
	for (int i = 0; i < G.vexnum; ++i) {
		cout << i<<":" << G.vertices[i].data << " -> ";
		ArcNode* p = G.vertices[i].firstarc;
		while (p) {
			cout << G.vertices[p->adjvex].data << " ";
			p = p->nextarc;
		}
		cout << endl;
	}
}
void DFS(ALGraph G, int v) {
	cout << G.vertices[v].data << " ";
	visited[v] = true;//访问第v个顶点
	ArcNode* p = G.vertices[v].firstarc;
	while (p != NULL) {
		int w = p->adjvex;
		if (!visited[w])
			DFS(G, w);
		p = p->nextarc;
	}
}
////找到第一个邻接点
//int First_ADJ(ALGraph& G, VertexType& e) {
//	int k;
//	k = LocateVex(G, e);
//	if (k != -1) {
//		for (int j = 0;j < G.vexnum;j++) {
//			if ((G.arcs[k][j]) == 1)
//				return j;
//			return -1;
//		}
//	}
//}
Status InitQueue(SqQueue& Q) {
	Q.base = new QElemType[MAXSIZE];
	if (!Q.base) return ERROR;
	Q.front = Q.rear = 0;
	Q.stacksize = MAXSIZE;
	return OK;
}
//判断队列是否为空
Status QueueEmpty(SqQueue Q) {
	if (Q.front == Q.rear) {
		//cout << "队列为空！";
		return true;
	}
	else
	{
		//cout << "队列非空！";
		return false;
	}
}
// 判断队列是否已满
Status QueueFull(SqQueue Q) {
	return (Q.rear + 1) % Q.stacksize == Q.front;
}
//元素入队
Status EnQueue(SqQueue& Q, QElemType e) {
	if (QueueFull(Q))  return ERROR;
	Q.base[Q.rear] = e;
	Q.rear = (Q.rear + 1) % Q.stacksize;
	return OK;
}
//元素出队
Status DeQueue(SqQueue& Q, QElemType& e) {
	if (Q.front == Q.rear)  return ERROR;
	e = Q.base[Q.front];
	Q.front = (Q.front + 1) % Q.stacksize;
	return OK;
}
void BFS(ALGraph G, int v) {
	cout << G.vertices[v].data << " ";
	visited[v] = true;
	SqQueue Q;
	InitQueue(Q);
	EnQueue(Q, v);
	while (!QueueEmpty(Q)) {
		QElemType u;
		DeQueue(Q, u);//队头元素出队置于u
		ArcNode* p = G.vertices[u].firstarc;
		while (p) {
			int w = p->adjvex;
			if (!visited[w]) {
				cout << G.vertices[w].data <<" ";
				visited[w] = true;
				EnQueue(Q, w);
			}
			p = p->nextarc;
		}
	}
}
int main() {
	MGraph MG;
	ALGraph ALG;
	cout << "1、无向图的邻接矩阵"<<endl;
	CreatUDN_M(MG);               // 创建邻接矩阵
	PrintAdjMatrix(MG);
	cout << "\n2、无向图的邻接表" << endl;
	CreatUDN_AL(ALG);     // 转换为邻接表
	PrintAdjList(ALG);
	cout << "深度优先遍历: ";
	for (int i = 0; i < ALG.vexnum; i++) visited[i] = false;
	DFS(ALG, 0);
	cout << endl;
	cout << "广度优先遍历: ";
	for (int i = 0; i < ALG.vexnum; i++) visited[i] = false;
	BFS(ALG, 0);
	cout << endl;
	return 0;
}
