#include<iostream>
#include<string>
using namespace std;

#define MAXSIZE 100
#define LISTINCREMENT 10
#define OK 1
#define ERROR 0
#define EQ(a, b) ((a) == (b))  // 等于
#define LT(a, b) ((a) < (b))   // 小于
#define GT(a, b) ((a) > (b))   // 大于

typedef int KeyType;
typedef int Status;

typedef struct {
    KeyType key;// 存储关键字
}ElemType;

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
Status CreateList_Sq(SqList& L, int n) {
    cout << "请输入" << n << "个元素: ";
    int input;
    for (int i = 1; i <= n; i++) {
        cin >> input;
        L.elem[i].key = input;
        L.length++;
    }
    return OK;
}
//输出
void ListPrint_Sq(SqList& L) {
    cout << "{";
    for (int i = 1; i < L.length; i++) {
        cout << L.elem[i].key << ",";
    }
    cout << L.elem[L.length].key << "}" << endl;
}
//做划分
int Partition(SqList& L, int low, int high, int& count) {
    L.elem[0] = L.elem[low];
    int pivotkey = L.elem[low].key;
    while (low < high) {
        while (low < high && L.elem[high].key >= pivotkey)
            --high;
        L.elem[low] = L.elem[high];
        while (low < high && L.elem[low].key <= pivotkey)
            ++low;
        L.elem[high] = L.elem[low];
    }
    L.elem[low] = L.elem[0];
    count++;
    cout << "第 " << count << " 次划分，关键字为 " << L.elem[0].key << ": ";
    ListPrint_Sq(L);
    return low;
}
//快速排序
void QSort(SqList& L, int low, int high, int& count) {
    if (low < high) {
        int pivotloc = Partition(L, low, high, count);
        QSort(L, low, pivotloc - 1, count);
        QSort(L, pivotloc + 1, high, count);
    }
}
//直接插入排序
void InsertSort(SqList& L) {
    int i, j;
    for (i = 2; i <= L.length; ++i) {
        if (LT(L.elem[i].key, L.elem[i - 1].key)) {
            cout << "第 " << i - 1 << " 次插入: 当前元素 = " << L.elem[i].key << ", 前一个元素 = " << L.elem[i - 1].key << " (需要插入)" << endl;
            L.elem[0] = L.elem[i];
            L.elem[i] = L.elem[i - 1];
            for (j = i - 2; LT(L.elem[0].key, L.elem[j].key); --j) {
                cout << "  移动元素: 将位置 " << j << " 的值 " << L.elem[j].key << " 移到位置 " << j + 1 << endl;
                L.elem[j + 1] = L.elem[j];
            }
            cout << "  插入元素: 将值 " << L.elem[0].key << " 插入到位置 " << j + 1 << endl;
            L.elem[j + 1] = L.elem[0];
        }
        else {
            cout << "第 " << i - 1 << " 次插入: 当前元素 = " << L.elem[i].key << ", 前一个元素 = " << L.elem[i - 1].key << " (无需插入)" << endl;
        }
    }
}
//折半插入
void BInsertSort(SqList& L) {
    int i, j;
    for (i = 2; i <= L.length; ++i) {
        cout << "第 " << i - 1 << " 次插入: 当前元素 = " << L.elem[i].key << endl;
        L.elem[0] = L.elem[i];
        int low = 1, high = i - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (LT(L.elem[0].key, L.elem[mid].key)) {
                cout << "  折半查找: mid = " << mid << ", 值 " << L.elem[mid].key << " >= 当前值 " << L.elem[0].key << ", 调整 high = " << mid - 1 << endl;
                high = mid - 1;
            }
            else {
                cout << "  折半查找: mid = " << mid << ", 值 " << L.elem[mid].key << " < 当前值 " << L.elem[0].key << ", 调整 low = " << mid + 1 << endl;
                low = mid + 1;
            }
        }
        for (j = i - 1; j >= high + 1; --j) {
            cout << "  移动元素: 将位置 " << j << " 的值 " << L.elem[j].key << " 移到位置 " << j + 1 << endl;
            L.elem[j + 1] = L.elem[j];
        }
        cout << "  插入元素: 将值 " << L.elem[0].key << " 插入到位置 " << high + 1 << endl;
        L.elem[high + 1] = L.elem[0];
    }
}

// 希尔排序
void ShellInsert(SqList& L, int dk) {
    cout << "\n希尔排序(增量 = " << dk << ")开始" << endl;
    int i, j;
    for (i = dk + 1; i <= L.length; ++i) {
        if (LT(L.elem[i].key, L.elem[i - dk].key)) {
            cout << "  元素 " << L.elem[i].key << " < 前一个元素 " << L.elem[i - dk].key << " (需要移动)" << endl;
            L.elem[0] = L.elem[i];
            for (j = i - dk; j > 0 && LT(L.elem[0].key, L.elem[j].key); j -= dk) {
                cout << "    移动元素: 将位置 " << j << " 的值 " << L.elem[j].key << " 移到位置 " << j + dk << endl;
                L.elem[j + dk] = L.elem[j];
            }
            cout << "    插入元素: 将值 " << L.elem[0].key << " 插入到位置 " << j + dk << endl;
            L.elem[j + dk] = L.elem[0];
        }
        else {
            cout << "  元素 " << L.elem[i].key << " >= 前一个元素 " << L.elem[i - dk].key << " (无需移动)" << endl;
        }
    }
    cout << "希尔排序(增量 = " << dk << ")完成" << endl;
}
void ShellSort(SqList& L, int dlta[], int t) {
    for (int k = 0; k < t; ++k) {
        ShellInsert(L, dlta[k]);
    }
}

//// 简单选择排序
//int SelectMInKey(SqList& L, int i) {
//	int min= L.elem[i].key;
//	for (int k = i;i < L.length;i++) {
//		if (L.elem[k].key <= L.elem[i].key) {
//			min = L.elem[i].key;
//		}
//	}
//	return min;
//}
//void SelectSort(SqList& L) {
//	for (int i = 1;i < L.length;++i) {
//		int j = SelectMInKey(L, i);
//		if (i != j) {
//			ElemType t = L.elem[i];
//			L.elem[i] = L.elem[j];
//			L.elem[j] = t;
//		}
//	}
//}
// 简单选择排序
int SelectMInKey(SqList& L, int i) {
    int min = L.elem[i].key;  // 修正变量名
    int min_index = i;        // 添加最小值的索引
    //for (int k = i + 1; k <= L.length; k++) {  // 修正循环条件
    //	if (LT(L.elem[k].key, min)) {  // 修正比较逻辑
    //		min = L.elem[k].key;
    //		min_index = k;
    //	}
    //}
    //return min_index;  // 返回最小值的索引
    cout << "简单选择排序: 从位置 " << i << " 开始查找最小值" << endl;
    for (int k = i + 1; k <= L.length; k++) {
        if (LT(L.elem[k].key, min)) {
            cout << "  发现更小值: 位置 " << k << " 的值 " << L.elem[k].key << " < 当前最小值 " << min << endl;
            min = L.elem[k].key;
            min_index = k;
        }
    }
    cout << "  找到最小值: 位置 " << min_index << " 的值 " << min << endl;
    return min_index;
}
void SelectSort(SqList& L) {
    for (int i = 1; i < L.length; ++i) {
        int j = SelectMInKey(L, i);
        /*if (i != j) {
            ElemType t = L.elem[i];
            L.elem[i] = L.elem[j];
            L.elem[j] = t;
        }*/
        if (i != j) {
            cout << "  交换元素: 位置 " << i << " 的值 " << L.elem[i].key << " 与 位置 " << j << " 的值 " << L.elem[j].key << endl;
            ElemType t = L.elem[i];
            L.elem[i] = L.elem[j];
            L.elem[j] = t;
        }
        else {
            cout << "  无需交换: 位置 " << i << " 已经是当前最小值" << endl;
        }
    }
}

//堆排序
typedef SqList HeapType;
void HeapAdjust(HeapType& H, int s, int m) {
    ElemType rc = H.elem[s];
    for (int j = 2 * s; j <= m; j *= 2) {
        if (j < m&& LT(H.elem[j].key, H.elem[j + 1].key)) {
            ++j;
        }
        if (!LT(rc.key, H.elem[j].key)) {
            break;
        }
        H.elem[s] = H.elem[j];
        s = j;
    }
    H.elem[s] = rc;
}
void HeapSort(HeapType& H) {
    int i;
    for (i = H.length / 2; i > 0; --i) {
        HeapAdjust(H, i, H.length);
    }
    /*for (i = H.length;i > 1;--i) {
        ElemType t;
        t = H.elem[1];
        H.elem[1] = H.elem[i];
        H.elem[i] = t;
        HeapAdjust(H, 1, i - 1);
    }*/
    for (i = H.length; i > 1; --i) {
        cout << "  交换堆顶与末尾元素: 位置 1 的值 " << H.elem[1].key << " 与 位置 " << i << " 的值 " << H.elem[i].key << endl;
        ElemType t;
        t = H.elem[1];
        H.elem[1] = H.elem[i];
        H.elem[i] = t;
        cout << "  调整堆: 从节点 1 开始, 子树范围 1-" << i - 1 << endl;
            HeapAdjust(H, 1, i - 1);
    }
};
//
//int main() {
//	//已知关键字序列为{ 52, 49, 80, 36, 14, 58, 61, 97, 23, 75 }，请对此序列进行快速排序，并输出结果。
//	SqList L;
//	InitList_Sq(L);
//	int n;
//	cout << "请输入元素个数: ";
//	cin >> n;
//	CreateList_Sq(L, n);
//	cout << "关键字序列为：";
//	ListPrint_Sq(L);
//	cout << "\n=======对序列进行快速排序=======" << endl;
//	int count = 0;
//	QSort(L, 1, L.length, count);
//	cout << "排序后：";
//	ListPrint_Sq(L);
//	delete[] L.elem;
//	return 0;
//}

// 测试函数
void testQuickSort(SqList& L) {
    cout << "\n=======测试快速排序=======" << endl;
    SqList L_copy = L;
    int count = 0;
    cout << "排序前：";
    ListPrint_Sq(L_copy);
    QSort(L_copy, 1, L_copy.length, count);
    cout << "排序后：";
    ListPrint_Sq(L_copy);
}

void testInsertSort(SqList& L) {
    cout << "\n=======测试直接插入排序=======" << endl;
    SqList L_copy = L;
    cout << "排序前：";
    ListPrint_Sq(L_copy);
    InsertSort(L_copy);
    cout << "排序后：";
    ListPrint_Sq(L_copy);
}

void testBInsertSort(SqList& L) {
    cout << "\n=======测试折半插入排序=======" << endl;
    SqList L_copy = L;
    cout << "排序前：";
    ListPrint_Sq(L_copy);
    BInsertSort(L_copy);
    cout << "排序后：";
    ListPrint_Sq(L_copy);
}

void testShellSort(SqList& L) {
    cout << "\n=======测试希尔排序=======" << endl;
    SqList L_copy = L;
    int dlta[] = { 5, 3, 1 };  // 增量序列
    int t = 3;  // 增量序列长度
    cout << "排序前：";
    ListPrint_Sq(L_copy);
    ShellSort(L_copy, dlta, t);
    cout << "排序后：";
    ListPrint_Sq(L_copy);
}

void testSelectSort(SqList& L) {
    cout << "\n=======测试简单选择排序=======" << endl;
    SqList L_copy = L;
    cout << "排序前：";
    ListPrint_Sq(L_copy);
    SelectSort(L_copy);
    cout << "排序后：";
    ListPrint_Sq(L_copy);
}

void testHeapSort(SqList& L) {
    cout << "\n=======测试堆排序=======" << endl;
    SqList L_copy = L;
    cout << "排序前：";
    ListPrint_Sq(L_copy);
    HeapSort(L_copy);
    cout << "排序后：";
    ListPrint_Sq(L_copy);
}

int main() {
    //已知关键字序列为{ 52, 49, 80, 36, 14, 58, 61, 97, 23, 75 }，请对此序列进行快速排序，并输出结果。
    SqList L;
    InitList_Sq(L);
    int n = 10;  // 直接设置元素个数为10
    cout << "请输入" << n << "个元素: ";
    int input;
    for (int i = 1; i <= n; i++) {
        // 直接使用给定的序列，而不是从用户输入
        int given_sequence[] = { 52, 49, 80, 36, 14, 58, 61, 97, 23, 75 };
        input = given_sequence[i - 1];
        L.elem[i].key = input;
        L.length++;
    }
    cout << "关键字序列为：";
    ListPrint_Sq(L);

    // 测试所有排序算法
    //testQuickSort(L);
    //testInsertSort(L);
    testBInsertSort(L);
    //testShellSort(L);
    //testSelectSort(L);
    testHeapSort(L);

    delete[] L.elem;
    return 0;
}