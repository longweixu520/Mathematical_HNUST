#include"sqlist.h"
#include<iostream>
using namespace sqlist;
using namespace std;

int main()
{
	SqList L;
	InitList_Sq(L);
	//创建顺序表
	cout << "******创建顺序表******" << endl;
	int n;
	cout << "请输入元素个数: ";
	cin >> n;
	CreateList_Sq(L, n);
	ListPrint_Sq(L);

	//进行数据的插入、删除、查找操作
	cout << "\n******进行数据的查找操作******" << endl;
	int pos;ElemType e;
	cout << "请输入查找位置：";
	cin >> pos;
	ListGet_Sq(L, pos, e);
	cout << "第" << pos << "位置的元素为：" << e << endl;

	cout << "\n******进行数据的插入操作*****" << endl;
	cout << "请输入插入位置及插入元素：";
	cin >> pos >> e;
	ListInsert_Sq(L, pos, e);
	cout << "第" << pos << "位置插入元素为：" << e << endl;
	ListPrint_Sq(L);

	cout << "\n******进行数据的删除操作******" << endl;
	cout << "请输入删除位置:";
	cin >> pos;
	ListDelete_Sq(L, pos, e);
	cout << "第" << pos << "位置删除元素为：" << e << endl;
	ListPrint_Sq(L);
}