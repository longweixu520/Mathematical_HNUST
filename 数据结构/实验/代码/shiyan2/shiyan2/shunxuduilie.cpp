//2. 请编写C程序，实现顺序队列的以下功能：初始化并建立队列、元素入队、元素出队、判断队列是否为空、取队头元素、遍历队列。

#include<iostream>
using namespace std;

#define OK 1
#define ERROR 0
typedef char QElemType;
typedef int Status;

#define MAXSIZE 100
#define STAKINCREMENT 10

typedef struct {
    QElemType* base;  
    int front;          
    int rear;          
    int stacksize;       
} SqQueue;
//初始化
Status InitQueue(SqQueue& Q) {
    Q.base = new QElemType[MAXSIZE];
    if (!Q.base) return ERROR;
    Q.front = Q.rear = 0;
	Q.stacksize = MAXSIZE;
	return OK;
}

//队长
void QueueLength(SqQueue Q) {
    cout << "当前队列元素个数:" << (Q.rear - Q.front + Q.stacksize)% Q.stacksize << endl;
}

//判断队列是否为空
Status QueueEmpty(SqQueue Q) {
    if (Q.front == Q.rear) {
        cout << "队列为空！";
        return true;
    }   
    else
    {
        cout << "队列非空！";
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

// 取队头元素
Status GetHead(SqQueue Q, QElemType &e) {
    if (Q.front == Q.rear)  return ERROR;
    e = Q.base[Q.front];
    return OK;
}

//遍历队列
Status QueueTraverse(SqQueue Q) {
    if (Q.front == Q.rear)  return ERROR;
    cout << "当前队列元素：";
    int i = Q.front;
    while (i != Q.rear) {
        cout << Q.base[i];
        i = (i + 1) % Q.stacksize;
    }
    cout << endl;
    return OK;
}

//int main()
//{
//    SqQueue Q;
//    QElemType e;
//    InitQueue(Q);
//    cout << "*****元素入队*****" << endl;
//    cout << "请输入5个元素" << endl;
//    for (int i = 0;i < 5;i++)
//    {
//        QElemType elem;
//        cin >> elem;
//        EnQueue(Q, elem);
//    }
//    cout << "\n*****判断队列是否为空*****" << endl;
//    QueueEmpty(Q);
//    cout << "\n*****遍历队列*****" << endl;
//    QueueTraverse(Q);
//    QueueLength(Q);
//    cout << "\n*****元素出队*****" << endl;
//    DeQueue(Q, e);
//    cout << "弹出元素：" << e << endl;
//    QueueTraverse(Q);
//    QueueLength(Q);
//    cout << "\n*****取队头元素*****" << endl;
//    GetHead(Q,e);
//    cout << "队头元素为：" << e << endl;
//    QueueTraverse(Q);
//    QueueLength(Q);
//    return 0;
//}