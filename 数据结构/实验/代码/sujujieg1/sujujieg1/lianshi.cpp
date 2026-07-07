//请编制C程序，利用链式存储方式来实现下列功能：
//①根据键盘输入数据建立一个单链表，并输出该单链表；
//②对单链表进行数据的插入、删除、查找，并在插入或删除数据之后，再输出单链表。

#include<iostream>
#include<stdlib.h>
using namespace std;
#define OK 1
#define ERROR 0
typedef char ElemType;
typedef int Status;
typedef struct LNode{
	ElemType data;
	struct LNode*  next;
}LNode,*LinkList;
//初始化链式表
Status InitList_L(LinkList& L) {	
	L = new LNode;
	L->next = NULL;
	return OK;
}
//创建单链表（头插法）
Status CreateList_H(LinkList& L, int n) {
	L = new LNode;
	L->next = NULL;
	cout << "请输入" << n << "个元素: ";
	for (int i = n;i >= 1;i--) {
		LinkList p = new LNode;
		cin >> p->data;
		p->next = L->next;
		L->next = p;
	}
	return OK;
}
//创建单链表（尾插法）
Status CreateList_R(LinkList& L, int n) {
	L = new LNode;
	L->next = NULL;
	LinkList r = L;
	cout << "请输入" << n << "个元素: ";
	for (int i = 0;i < n;i++) {
		LinkList p = new LNode;
		cin >> p->data;
		p->next = NULL;
		r->next = p;
		r = p;
	}
	return OK;
}

//链式表插入数据操作
Status ListInsert_L(LinkList& L, int i, ElemType e) {
	LinkList p = L;
	int j = 0;
	while (p && j < i - 1) { p = p->next; ++j; }
	//判断插入位置是否合法
	if (!p || j > i) {
		cout << "查找位置不合法！" << endl;
		return ERROR;
	}
	//插入步骤
	LinkList s = new LNode;
	s->data = e;
	s->next = p->next;
	p->next = s;
	return OK;
}

//链式表删除数据操作
Status ListDelete_L(LinkList& L, int i, ElemType& e) {
	LinkList p = L;
	int j = 0;
	LinkList q = new LNode;
	while (p->next && j < i - 1) { p = p->next; ++j;	}
	//判断删除位置是否合法
	if (!p || j > i) {
		cout << "查找位置不合法！" << endl;
		return ERROR;
	}
	//删除步骤
	q = p->next;
	p->next = q->next;
	e = q->data;
	delete q;
	return OK;
}

//查找链式表元素
Status GetElem_L(LinkList L, int i, ElemType& e) {
	LinkList p = L->next;
	int j = 1;
	while (p && j < i) { p = p->next; ++j; }
	//判断查找位置是否合法
	if (!p || j > i) {
		cout << "查找位置不合法！" << endl;
		return ERROR;
	}
	e = p->data;
	return OK;
}

//求表长
int ListLength_L(LinkList L) {
	LinkList p = L->next;
	int i = 0;
	while (p) {  i++; p = p->next;  }
	return i;
}

//输出单链表
void ListPrint_L(LinkList L) {
	LinkList p = L->next;
	cout << "输出当前链式表:";
	while (p != NULL) {
		cout << p->data<<",";
		p = p->next;
	}
	cout << "表长为：" << ListLength_L(L) << endl;
}

int main()
{
	LinkList L;
	InitList_L(L);
	
	cout << "******创建链式表******\n";
	int n;
	cout << "请输入元素个数: ";
	cin >> n;
	CreateList_R(L,n);
	ListPrint_L(L);

	cout << "\n******进行数据的查找操作******"<<endl;
	int pos;ElemType e;
	cout << "请输入查找位置：";
	cin >> pos;
	GetElem_L(L, pos, e);
	cout << "第" << pos << "位置插入元素为：" << e << endl;

	cout << "\n******进行数据的插入操作*****"<<endl;
	cout << "请输入插入位置及插入元素：";
	cin >> pos >> e;
	ListInsert_L(L, pos, e);
	cout << "第" << pos << "位置插入元素" << e <<endl;
	ListPrint_L(L);

	cout << "\n******进行数据的删除操作******"<<endl;
	cout << "请输入删除位置:";
	cin >> pos;
	ListDelete_L(L, pos, e);
	cout << "第" << pos << "位置删除元素为：" << e << "\n";
	ListPrint_L(L);
}