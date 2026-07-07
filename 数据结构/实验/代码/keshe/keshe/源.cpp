//#include<iostream>
//#include <set>
//#include <string>
//#include <sstream>
//#include <vector>
//using namespace std;
//// ���峣��
//#define INFINITY INT_MAX
//#define MAX_VERTEX_NUM 50
//#define OVERFLOW -1
//#define OK 1
//#define ERROR 0
//#define true 1
//#define false 0
//#define MAXSIZE 100
//#define STAKINCREMENT 10
//// ��������
//typedef int Status;
//typedef char InfoType;
//typedef int VertexType;
//typedef int QElemType;
//
//// �ڽӱ�
//typedef struct ArcNode {
//    int adjvex; // �û�ָ��Ķ���λ��
//    struct ArcNode* nextarc; // ָ����һ������ָ��
//    InfoType* info; // �û��������Ϣ��ָ��
//} ArcNode;
//typedef struct VNode {
//    VertexType data; // ������Ϣ
//    ArcNode* firstarc; // ָ���һ�������õ�Ļ���ָ��
//} VNode, AdjList[MAX_VERTEX_NUM];
//typedef struct {
//    AdjList vertices;
//    int vexnum, arcnum; // ͼ�ĵ�ǰ�������ͻ���
//    int kind; // ͼ�������־
//} ALGraph;
//
//// ȫ�ַ��ʱ�־
//bool visited[MAX_VERTEX_NUM] = { false };
//vector<string> allCycles; // �洢���й��ܶٻ�·���ַ�����ʽ��
//
//// �Ҷ����±�
//int LocateVex_AL(ALGraph& G, VertexType& e) {
//    for (int k = 0; k < G.vexnum; k++) {
//        if (G.vertices[k].data == e)
//            return k;
//    }
//    return OVERFLOW;
//}
//
//// �����ڽӱ�
//Status CreatUDN_AL(ALGraph& G) {
//    cout << "�����붥�����ͱ�����" << endl;
//    int IncInfo = 0; // ������������Ϣ��IncInfoΪ0���������������Ϣ
//    cin >> G.vexnum >> G.arcnum;
//    // ���붥����Ϣ
//    cout << "������ÿ�����㣺" << endl;
//    for (int i = 0; i < G.vexnum; ++i) {
//        cin >> G.vertices[i].data;
//        G.vertices[i].firstarc = NULL; // ��ʼ��ָ��
//    }
//    cout << "������ÿ���ߣ���ʽ: ����1 ����2����" << endl;
//    for (int k = 0; k < G.arcnum; ++k) {
//        VertexType v1, v2;
//        cin >> v1 >> v2;
//        int i = LocateVex_AL(G, v1);
//        int j = LocateVex_AL(G, v2);
//        // ����v2��v1���ڽӱ�
//        ArcNode* p1 = new ArcNode;
//        p1->adjvex = j;
//        p1->info = NULL;
//        p1->nextarc = G.vertices[i].firstarc;
//        G.vertices[i].firstarc = p1;
//        // ����v1��v2���ڽӱ�
//        ArcNode* p2 = new ArcNode;
//        p2->adjvex = i;
//        p2->info = NULL;
//        p2->nextarc = G.vertices[j].firstarc;
//        G.vertices[j].firstarc = p2;
//    }
//    return OK;
//}
//
//// ����ڽӱ�
//void PrintAdjList(ALGraph G) {
//    cout << "�ڽӱ��ʾ��" << endl;
//    for (int i = 0; i < G.vexnum; ++i) {
//        cout << "[" << i << "] ���� " << G.vertices[i].data << " -> ";
//
//        ArcNode* p = G.vertices[i].firstarc;
//        while (p) {
//            cout << G.vertices[p->adjvex].data << " ";
//            p = p->nextarc;
//        }
//        cout << endl;
//    }
//}
//
//// ʹ�������������(DFS)��ϻ����㷨�������й��ܶٻ�·
//void FindAllHamiltonianCycles(ALGraph G, int start, int current, int path[], int pos) {
//    // ����ǰ�������·�������Ϊ�ѷ���
//    path[pos] = current;
//    visited[current] = true;
//    // ����Ѿ����������ж���
//    if (pos == G.vexnum - 1) {
//        // ����Ƿ���Իص�����γɻ�·
//        ArcNode* p = G.vertices[current].firstarc;
//        while (p != NULL) {
//            if (p->adjvex == start) {  // �ҵ��ص����ı�
//                // ������ܶٻ�·���ַ�����ʾ
//                stringstream ss;
//                ss << G.vertices[start].data;  // ���
//                for (int i = 0; i < G.vexnum; ++i) {
//                    ss << " " << G.vertices[path[i]].data;
//                }
//                ss << " " << G.vertices[start].data;  // �ص����
//                allCycles.push_back(ss.str());
//            }
//            p = p->nextarc;
//        }
//        // ���ݣ�ȡ����ǰ����ķ��ʱ��
//        visited[current] = false;
//        return;
//    }
//    // �ݹ���ʵ�ǰ���������δ�����ڽӶ���
//    ArcNode* p = G.vertices[current].firstarc;
//    while (p != NULL) {
//        int next = p->adjvex;
//        if (!visited[next]) {
//            FindAllHamiltonianCycles(G, start, next, path, pos + 1);
//        }
//        p = p->nextarc;
//    }
//    // ���ݣ�ȡ����ǰ����ķ��ʱ��
//    visited[current] = false;
//}
//
//// ��װ��������ʼ�������õݹ麯���������й��ܶٻ�·
//void GetAllHamiltonianCycles(ALGraph G, int startVertex) {
//    allCycles.clear(); // ���֮ǰ�ҵ��Ļ�·
//    int path[MAX_VERTEX_NUM]; // �洢��ǰ·��
//    memset(path, -1, sizeof(path)); // ��ʼ��·������
//    memset(visited, false, sizeof(visited)); // ���÷��ʱ��
//    // ������Ϊ�ѷ��ʣ����������·��
//    visited[startVertex] = true;
//    path[0] = startVertex;
//    // ����㿪ʼ�ݹ���ҹ��ܶٻ�·
//    FindAllHamiltonianCycles(G, startVertex, startVertex, path, 0);
//    // ������ҽ��
//    if (allCycles.empty()) {
//        cout << "δ�ҵ��Զ��� " << G.vertices[startVertex].data << " Ϊ���Ĺ��ܶٻ�·" << endl;
//    }
//    else {
//        cout << "�ҵ� " << allCycles.size() << " �����ܶٻ�·��" << endl;
//        for (const string& cycle : allCycles) {
//            cout << "-" << cycle << endl;
//        }
//    }
//}
//
//int main() {
//    ALGraph G;
//    CreatUDN_AL(G);
//    // ����ڽӱ�鿴ͼ�Ľṹ
//    PrintAdjList(G);
//
//    while (true) {
//        cout << "\n��������㶥�㣨���� 0 �˳���: ";
//        VertexType startVertex;
//        cin >> startVertex;
//        // �˳�����
//        if (startVertex == 0) {
//            cout << "�˳�����" << endl;
//            break;
//        }
//        // ���Ҷ����±�
//        int startIndex = LocateVex_AL(G, startVertex);
//        if (startIndex == OVERFLOW) {
//            cout << "���󣺶��㲻���ڣ�����������" << endl;
//            continue;
//        }
//        // ��ָ����������������й��ܶٻ�·
//        GetAllHamiltonianCycles(G, startIndex);
//    }
//    return 0;
//}