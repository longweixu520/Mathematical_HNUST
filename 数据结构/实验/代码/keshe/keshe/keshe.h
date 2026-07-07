#pragma once
#include<iostream>
#include<stdio.h>
#include <set>
#include <string>
#include <sstream>

using namespace std;
#define INFINITY INT_MAX
#define MAX_VERTEX_NUM 50
#define OVERFLO -1
#define OK 1
#define ERROR 0
#define true 1
#define false 0
#define MAXSIZE 100
#define STAKINCREMENT 10
typedef int Status;
//typedef int VRType;//�����ϵ���͡���Ȩͼ1��0��ʾ������񣻴�	Ȩͼ��ʾȨֵ
typedef char InfoType;
typedef int VertexType;
typedef int QElemType;
//�ڽӱ�
typedef struct ArcNode {
	int adjvex;//�û�ָ��Ķ���λ��
	struct ArcNode* nextarc;//ָ����һ������ָ��
	InfoType* info;//�û��������Ϣ��ָ��
}ArcNode;
typedef struct VNode {
	VertexType data;//������Ϣ
	ArcNode* firstarc;//ָ���һ�������õ�Ļ���ָ��
}VNode, AdjList[MAX_VERTEX_NUM];
typedef struct {
	AdjList vertices;
	int vexnum, arcnum;//ͼ�ĵ�ǰ�������ͻ���
	int kind;//ͼ�������־
}ALGraph;
//����
typedef struct {
	QElemType* base;
	int front;
	int rear;
	int stacksize;
} SqQueue;
// ȫ�ַ��ʱ�־
bool visited[MAX_VERTEX_NUM] = { false };