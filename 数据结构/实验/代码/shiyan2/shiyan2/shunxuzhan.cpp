//1. 请编写C程序，实现顺序栈的以下功能：初始化顺序栈、插入元素、删除栈顶元素、取栈顶元素、遍历顺序栈、置空顺序栈。

#include<iostream>
using namespace std;

#define OK 1
#define ERROR 0
typedef char SElemType;
typedef int Status;

#define MAXSIZE 100
#define STAKINCREMENT 10

typedef struct {
	SElemType* base;
	SElemType* top;
	int stacksize;
}SqStack;

//初始化
Status InitStack(SqStack& S)
{
	S.base = new SElemType[MAXSIZE];
	if (!S.base)	exit(OVERFLOW);
	S.top = S.base;
	S.stacksize = MAXSIZE;
	return OK;
}

//入栈
Status Push(SqStack& S, SElemType e) {
	if (S.top - S.base == S.stacksize)	return ERROR;
	/**S.top++ = e;*///先赋值再加一
	*S.top = e;
	S.top ++;
	return OK;
}

//出栈
Status Pop(SqStack& S, SElemType& e) {
	if (S.top == S.base)	return ERROR;
	--S.top;
	e = *S.top;
	return OK;
}

//创建栈
Status CreateStack(SqStack& S,int n) {		
	cout << "请输入" << n << "个元素" << endl;
	for (int i = 0;i < 5;i++)
	{
		SElemType e;
		cin >> e;
		Push(S, e);
	}
	return OK;
}

//求栈长
void StackLength(SqStack S) {
	cout << "当前栈元素个数:" << S.top - S.base << endl;
}



//取栈顶元素
Status GetTop(SqStack S, SElemType& e) {
	if (S.top == S.base)	return ERROR;
	e = *(S.top - 1);
	return OK;
}

//遍历顺序栈
Status StackTraverse(SqStack S) {
	if (S.top == S.base)	return ERROR;
	cout << "当前栈元素：";
	SElemType* p = S.base;
	while (p < S.top) {
		cout << *p ;
		p++;
	}
	cout << endl;
	return OK;
}

// 置空顺序栈
Status ClearStack(SqStack& S) { 
	SElemType e = 0;
	while(S.top != S.base) {
		Pop(S, e);
	}
	//S.top = S.base;
	return OK;
}

int main()
{
	SqStack S;
	InitStack(S);
	SElemType elem;
	cout << "*****创建栈*****" << endl;
	CreateStack(S,5);
	cout << "*****插入元素*****" << endl;
	cin >> elem;
	Push(S, elem);
	cout << "*****遍历顺序栈*****" << endl;
	StackTraverse(S);
	StackLength(S);
	cout << "\n*****取栈顶元素*****" <<endl;
	GetTop(S,elem);
	cout << "栈顶元素为："<<elem<<endl;
	StackLength(S);
	cout << "\n*****删除栈顶元素*****" << endl;
	Pop(S,elem);
	cout << "弹出元素：" << elem << endl;
	StackTraverse(S);
	StackLength(S);
	cout << "\n*****置空顺序栈*****" << endl;
	ClearStack(S);
	StackLength(S);
}