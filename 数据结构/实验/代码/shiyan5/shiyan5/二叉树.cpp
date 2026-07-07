//链式结构实现
#include<iostream>
#include<string>
#include<climits>
#define OK 1
#define ERROR 0
#define TURE 1
#define FLAES 0
using namespace std;
typedef int Status;
typedef char TElemType;
// 二叉树结构定义
typedef struct BiTNode {
	TElemType data;
	struct BiTNode* lchild, * rchild;
}BiTNode,*BiTree;
//哈夫曼树结构定义
typedef struct {
	TElemType data;
	unsigned int weight;
	unsigned int parent, lchild, rchild;
}HTNode,*HuffmanTree;
// 初始化二叉树
Status InitBiTree(BiTree* T) {
	*T = NULL;  // 将树置为空树
	return OK;
}
//先序建立二叉树
Status CreateBiTree(BiTree& T) {
	char ch = 0;
	cin >> ch;	
	if (ch == '_') {	T == NULL;  }
	else {
		if (!(T = new BiTNode)) {	exit(OVERFLOW);	}
		T->data = ch;
		T->lchild = T->rchild = NULL;  // 初始化左右子树
		CreateBiTree(T->lchild);
		CreateBiTree(T->rchild);
	}
	return OK;
}
//访问节点元素
Status Visit(TElemType e) {
	cout << e << " ";  // 输出节点数据
	return OK;
}
//输出二叉树
void PrintBiTree(BiTree T) {
	if (T) {
		cout << T->data;//当前节点
		// 有子树，输出括号		
		if (T->lchild || T->rchild) {
			cout << "(";
			PrintBiTree(T->lchild);
			cout << ",";  // 即使右子树为空也输出逗号
			PrintBiTree(T->rchild);
			cout << ")";
		}
	}
	else {
		cout << "_";// 明确空节点符号
	}  
}
//递归算法
//先序遍历
Status PreOrderTraverse(BiTree T, Status(*Visit)(TElemType e)) {
	if (T) {
		if (Visit(T->data))
			if (PreOrderTraverse(T->lchild, Visit))
				if (PreOrderTraverse(T->rchild, Visit))
					return OK;
		return ERROR;
	}
	else
		return OK;
}
//中序遍历
Status InOrderTraverse(BiTree T, Status(*Visit)(TElemType e)) {
	if (T) {
		if (InOrderTraverse(T->lchild, Visit))
			if (Visit(T->data))
				if (InOrderTraverse(T->rchild, Visit))
					return OK;
		return ERROR;
	}
	else
		return OK;
}
//后序遍历
Status PostOrderTraverse(BiTree T, Status(*Visit)(TElemType e)) {
	if (T) {
		if (PostOrderTraverse(T->lchild, Visit))
			if (PostOrderTraverse(T->rchild, Visit))
				if (Visit(T->data))
					return OK;
		return ERROR;
	}
	else
		return OK;
}
//计算叶子结点
int  LeafTNode(BiTree& T) {
	if (T == NULL) return 0;
	if (T->lchild == NULL && T->rchild == NULL) return 1;
	return LeafTNode(T->lchild) + LeafTNode(T->rchild);
}
//销毁二叉树
Status DestroyBiTree(BiTree& T) {
	if (T == NULL) return OK;  
	DestroyBiTree(T->lchild);  // 释放左子树
	DestroyBiTree(T->rchild);  // 释放右子树
	delete T;
	T = NULL;
	return OK;
}
//选择权重小的节点
Status Select(HuffmanTree HT,int i,int& s1,int& s2) {
	int min1 = INT_MAX, min2 = INT_MAX;
	s1 = s2 = 0;
	for (int k = 1;k <= i;k++) {
		if (HT[k].parent == 0) {
			if (HT[k].weight < min1) {
				min2 = min1;
				s2 = s1;
				min1 = HT[k].weight;
				s1 = k;
			}
			else if (HT[k].weight < min2) {
				min2 = HT[k].weight;
				s2 = k;
			}
		}
	}
	return OK;
}
//构造哈夫曼树
void CreateHuffmanTree(HuffmanTree& HT,unsigned int *w,int n ) {
	//HT为地址传递的存储哈夫曼树的数组，w为存储结点权重值的数组，n为结点个数
	if (n <= 1)  return;
	int m = 2 * n - 1;
	HT = new HTNode[m+1];
	HuffmanTree p= HT;
	// 初始化哈夫曼树中的所有结点
	for (int i = 1;i <= n; i++) {
		HT[i].weight = w[i - 1];
		HT[i].parent = 0;
		HT[i].lchild = 0;
		HT[i].rchild = 0;
	}
	//从下标 n+1 开始初始化哈夫曼树中除叶子结点外的结点
	for (int i = n + 1; i <= m; i++)
	{
		HT[i].weight = 0;
		HT[i].parent = 0;
		HT[i].lchild = 0;
		HT[i].rchild = 0;
	}
	// 构建哈夫曼树
	for (int i = n + 1;i <= m;i++) {
		int s1,s2;
		Select(HT, i - 1, s1, s2);
		HT[s1].parent = HT[s2].parent = i;
		HT[i].lchild = s1;
		HT[i].rchild = s2;
		HT[i].weight = HT[s1].weight + HT[s2].weight;
	}
}
//输出哈夫曼树
void PrintHuffmanTree(HuffmanTree HT, char ch[],int rootIndex,int n) {
	if (rootIndex == 0) return;
	// 如果是叶子节点
	if (HT[rootIndex].lchild == 0 && HT[rootIndex].rchild == 0) {
		cout << "\n叶子节点: " << ch[rootIndex - 1] << ", 权重: " << HT[rootIndex].weight;
		return;
	}
	PrintHuffmanTree(HT, ch, HT[rootIndex].lchild, n);
	cout << ",";
	PrintHuffmanTree(HT, ch, HT[rootIndex].rchild, n);
}
int main() {
	BiTree tree;
	cout << "输入先序序列（下划线表示空节点，如AB_D__）: ";
	CreateBiTree(tree);
	cout << "构造的二叉树为: ";
	PrintBiTree(tree);
	cout << "\n先序遍历: ";
	PreOrderTraverse(tree, Visit);
	cout << "\n中序遍历: ";
	InOrderTraverse(tree, Visit);
	cout << "\n后序遍历: ";
	PostOrderTraverse(tree, Visit);
	cout << "\n叶子节点数: " << LeafTNode(tree) << endl;
//4. 给定元素序列a, b, c, d, e, f, g, h, i, j对应的权重集合{ 1,4,24,5,6,10,8,31,22,11 }, 建立一棵哈夫曼树
	const int n = 10;
	char chars[n] = { 'a','b','c','d','e','f','g','h','i','j' };
	unsigned int weights[n] = { 1,4,24,5,6,10,8,31,22,11 };
	HuffmanTree HT;
	CreateHuffmanTree(HT, weights, n);
	cout << "\n构造的哈夫曼树为: ";
	PrintHuffmanTree(HT, chars, 2 * n - 1, n);  // 根节点索引为 2n-1
	cout << "\n哈夫曼树总权重: " << HT[19].weight<<endl;  // 验证总权重
	delete[] HT;  // 释放哈夫曼树
	DestroyBiTree(tree);
	return 0;
}