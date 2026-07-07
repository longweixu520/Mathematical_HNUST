//利用顺序存储方式来实现下列功能：
// ①根据键盘输入数据建立一个顺序表，并输出该顺序表；
// ②对顺序表进行数据的插入、删除、查找操作，并在插入或删除数据后，再输出顺序表。
//线性表---顺序存储结构
#include<iostream>
#include<stdlib.h>
#include<stdio.h>
using namespace std;
#define MAXSIZE 100
#define LISTINCREMENT 10
#define OK 1
#define ERROR 0
typedef char ElemType;
typedef int Status;

typedef struct {
	ElemType* elem;
	int length;
	int listsize;
}SqList;

//初始化顺序表
Status InitList_Sq(SqList& L) {
	
	L.elem = new ElemType[MAXSIZE];
	if (!L.elem) exit(OVERFLOW);
	L.length = 0;
	L.listsize = MAXSIZE;
	return OK;
}
//创建顺序表
Status CreateList_Sq(SqList& L,int n) {
	cout << "请输入" << n << "个元素: ";
	char input;
	for (int i = n;i >= 1;i--) {
		cin >> input;
		L.elem[L.length++] = input;
	}	
	return OK;
}

//顺序表插入数据操作
Status ListInsert_Sq(SqList& L, int i, ElemType e) {
	//判断插入位置是否合法
	if (i<1 || i>L.length + 1) {
		cout << "插入位置不合法"<<e	ndl;
		return ERROR;
	}
	//判断是否有足够的移动空间，不足则分配
	if (L.length >= MAXSIZE) {
		ElemType* newbase;
		newbase = new ElemType[MAXSIZE + LISTINCREMENT];
		if (!newbase) exit(OVERFLOW);
		L.elem = newbase;
		L.listsize += LISTINCREMENT;
	}
	//插入步骤
	for (int j = L.length - 1;j >= i - 1;j--)
		L.elem[j + 1] = L.elem[j];
	L.elem[i - 1] = e;
	L.length++;
	return OK;
}

//顺序表删除数据操作
Status ListDelete_Sq(SqList& L, int i, ElemType &e) {
	//判断删除位置是否合法
	if (i<1 || i>L.length + 1) {
		cout << "删除位置不合法"<<endl;
		return 0;
	}
	
	//删除步骤
	e = L.elem[i - 1];
	for (int j = i;j < L.length;j++)
		L.elem[j - 1] = L.elem[j];
	L.length--;
	return OK;
}

//查找顺序表元素
Status ListGet_Sq(SqList L, int i, ElemType& e) {
	//判断查找位置是否合法
	if (i<1 || i>L.length + 1) {
		cout << "查找位置不合法"<<endl;
		return 0;
	}
	e = L.elem[i - 1];
	return OK;
}

//输出顺序表
void ListPrint_Sq(SqList& L) {
	cout << "输出当前顺序表:";
	for (int i = 0;i < L.length;i++) 
	{
		cout << L.elem[i]<<",";
	}
	cout << "表长为：" << L.length<<endl;
}
int main()
{
	SqList L;
	InitList_Sq(L);
	//创建顺序表
	cout << "******创建顺序表******"<<endl;
	int n;
	cout << "请输入元素个数: ";
	cin >> n;
	CreateList_Sq(L,n);
	ListPrint_Sq(L);

	//进行数据的插入、删除、查找操作
	cout << "\n******进行数据的查找操作******"<<endl;
	int pos;ElemType e;
	cout << "请输入查找位置：";
	cin >> pos;
	ListGet_Sq(L, pos, e);
	cout << "第" << pos << "位置的元素为：" << e<<endl;

	cout << "\n******进行数据的插入操作*****"<<endl;
	cout << "请输入插入位置及插入元素：";
	cin >> pos >> e;
	ListInsert_Sq(L, pos, e);
	cout << "第" << pos << "位置插入元素为：" << e<<endl;
	ListPrint_Sq(L);

	cout << "\n******进行数据的删除操作******"<<endl;
	cout << "请输入删除位置:";
	cin >> pos;
	ListDelete_Sq(L, pos, e);
	cout << "第" << pos << "位置删除元素为：" << e <<endl;
	ListPrint_Sq(L);
}