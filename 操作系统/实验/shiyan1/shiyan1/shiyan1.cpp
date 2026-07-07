#include <windows.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <queue>
#include <map>

#define MAX_THREAD_NUM 20
#define MAX_BUFFER_NUM 10

using namespace std;

typedef struct {
    string timestamp;
    string message;
    int sequence;
    bool show_time;
} LogEntry;

typedef struct {
    int thread_id;
    char entity;
    int sleep_time;
    int product_count;
    int products[MAX_THREAD_NUM];
} ThreadInfo;

typedef struct {
    int producer_id;
    int consumer_count;
    int total_consumers;
    bool available;
    bool being_produced;
} BufferItem;

int buffer_size;
BufferItem buffer[MAX_BUFFER_NUM];
ThreadInfo thread_info[MAX_THREAD_NUM];
int thread_count = 0;

HANDLE h_mutex;
HANDLE empty_semaphore;
HANDLE h_Semaphore[MAX_THREAD_NUM];
HANDLE h_ProductReady[MAX_THREAD_NUM];
CRITICAL_SECTION PC_Critical[MAX_BUFFER_NUM];
CRITICAL_SECTION log_critical;

bool production_started[MAX_THREAD_NUM] = { false };
bool production_completed[MAX_THREAD_NUM] = { false };

queue<LogEntry> log_queue;
bool logging_finished = false;
bool process_started = false;

string getCurrentTime() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    char timeBuffer[100];
    sprintf_s(timeBuffer, sizeof(timeBuffer), "%02d:%02d:%02d",
        st.wHour, st.wMinute, st.wSecond);
    return string(timeBuffer);
}

void AddLog(const string& message, bool show_time = false) {
    EnterCriticalSection(&log_critical);
    LogEntry entry;
    if (show_time || process_started) {
        entry.timestamp = getCurrentTime();
        entry.show_time = true;
    }
    else {
        entry.timestamp = "";
        entry.show_time = false;
    }
    entry.message = message;
    entry.sequence = log_queue.size();
    log_queue.push(entry);
    LeaveCriticalSection(&log_critical);
}

void StartProcessLogging() {
    EnterCriticalSection(&log_critical);
    process_started = true;
    LeaveCriticalSection(&log_critical);
}

DWORD WINAPI LoggerThread(LPVOID lpParam) {
    string last_timestamp = "";

    while (true) {
        EnterCriticalSection(&log_critical);

        while (!log_queue.empty()) {
            LogEntry entry = log_queue.front();
            log_queue.pop();

            if (entry.show_time && !entry.timestamp.empty() && entry.timestamp != last_timestamp) {
                if (!last_timestamp.empty()) {
                    cout << endl;
                }
                last_timestamp = entry.timestamp;
            }

            if (entry.show_time && !entry.timestamp.empty()) {
                cout << "[" << entry.timestamp << "] " << entry.message << endl;
            }
            else {
                cout << entry.message << endl;
            }
        }

        bool should_exit = logging_finished && log_queue.empty();
        LeaveCriticalSection(&log_critical);

        if (should_exit) break;

        Sleep(10);
    }
    return 0;
}

int FindProduct(int producer_id) {
    for (int i = 0; i < buffer_size; i++) {
        if (!buffer[i].available && buffer[i].producer_id == producer_id) {
            return i;
        }
    }
    return -1;
}

bool IsProductBeingProduced(int producer_id) {
    for (int i = 0; i < buffer_size; i++) {
        if (!buffer[i].available && buffer[i].producer_id == producer_id && buffer[i].being_produced) {
            return true;
        }
    }
    return false;
}

void ReleaseBuffer(int buffer_index) {
    buffer[buffer_index].available = true;
    buffer[buffer_index].consumer_count = 0;
    buffer[buffer_index].total_consumers = 0;
    buffer[buffer_index].being_produced = false;
    ReleaseSemaphore(empty_semaphore, 1, NULL);
}

int FindEmptyBuffer() {
    for (int i = 0; i < buffer_size; i++) {
        if (buffer[i].available) {
            return i;
        }
    }
    return -1;
}

void PrintBufferStatus() {
    string status = "缓冲区状态：";
    for (int i = 0; i < buffer_size; i++) {
        if (buffer[i].available) {
            status += "[" + to_string(i) + "]：空";
        }
        else {
            status += "[" + to_string(i) + "]：" + to_string(buffer[i].producer_id);
        }
        if (i < buffer_size - 1) {
            status += "  ";
        }
    }
    AddLog(status, true);
}

// 生产者线程函数 - 关键修复
DWORD WINAPI Producer(LPVOID lpParam) {
    ThreadInfo* info = (ThreadInfo*)lpParam;

    // 先休眠指定时间
    Sleep(info->sleep_time * 1000);

    AddLog("生产者" + to_string(info->thread_id) + "发送生产请求信号。", true);
    production_started[info->thread_id] = true;

    // 关键修复：先获取信号量再获取互斥量，避免死锁
    DWORD waitResult = WaitForSingleObject(empty_semaphore, 10000); // 10秒超时
    if (waitResult != WAIT_OBJECT_0) {
        AddLog("生产者" + to_string(info->thread_id) + "等待空缓冲区超时，放弃生产", true);
        return 1;
    }

    WaitForSingleObject(h_mutex, INFINITE);

    int buffer_index = FindEmptyBuffer();
    if (buffer_index == -1) {
        // 这种情况不应该发生，因为已经获得了信号量
        ReleaseMutex(h_mutex);
        ReleaseSemaphore(empty_semaphore, 1, NULL);
        AddLog("错误：获得信号量但找不到空缓冲区", true);
        return 1;
    }

    buffer[buffer_index].producer_id = info->thread_id;
    buffer[buffer_index].available = false;
    buffer[buffer_index].consumer_count = 0;
    buffer[buffer_index].being_produced = true;

    // 计算需要此产品的消费者数量
    buffer[buffer_index].total_consumers = 0;
    for (int i = 0; i < thread_count; i++) {
        if (thread_info[i].entity == 'C') {
            for (int j = 0; j < thread_info[i].product_count; j++) {
                if (thread_info[i].products[j] == info->thread_id) {
                    buffer[buffer_index].total_consumers++;
                }
            }
        }
    }

    AddLog("生产者" + to_string(info->thread_id) + "开始在缓冲区[" + to_string(buffer_index) + "]生产产品。", true);

    ReleaseMutex(h_mutex);

    // 生产过程
    Sleep(1000);

    buffer[buffer_index].being_produced = false;
    production_completed[info->thread_id] = true;
    AddLog("生产者" + to_string(info->thread_id) + "完成生产过程。", true);

    PrintBufferStatus();

    // 通知等待的消费者
    if (buffer[buffer_index].total_consumers > 0) {
        SetEvent(h_ProductReady[info->thread_id]);
        ReleaseSemaphore(h_Semaphore[info->thread_id], buffer[buffer_index].total_consumers, NULL);
    }
    else {
        // 如果没有消费者需要此产品，立即释放缓冲区
        WaitForSingleObject(h_mutex, INFINITE);
        ReleaseBuffer(buffer_index);
        ReleaseMutex(h_mutex);
        AddLog("产品" + to_string(info->thread_id) + "没有消费者需要，已释放缓冲区", true);
    }

    return 0;
}

// 消费者线程函数 - 关键修复
DWORD WINAPI Consumer(LPVOID lpParam) {
    ThreadInfo* info = (ThreadInfo*)lpParam;
    Sleep(info->sleep_time * 1000);

    string productsStr = "";
    for (int i = 0; i < info->product_count; i++) {
        productsStr += to_string(info->products[i]) + " ";
    }
    AddLog("消费者" + to_string(info->thread_id) + "开始运行，需要消费产品：" + productsStr, true);

    for (int i = 0; i < info->product_count; i++) {
        int producer_id = info->products[i];
        AddLog("消费者" + to_string(info->thread_id) + "请求消费" + to_string(producer_id) + "生产的产品", true);

        // 检查生产者是否存在
        bool producer_exists = false;
        for (int j = 0; j < thread_count; j++) {
            if (thread_info[j].thread_id == producer_id && thread_info[j].entity == 'P') {
                producer_exists = true;
                break;
            }
        }

        if (!producer_exists) {
            AddLog("错误：生产者" + to_string(producer_id) + "不存在，消费者" + to_string(info->thread_id) + "跳过该产品", true);
            continue;
        }

        // 优化等待逻辑 - 避免重复输出
        bool product_ready = false;
        int wait_count = 0;
        const int MAX_WAIT_COUNT = 100; // 最多等待10秒
        bool logged_waiting = false;

        while (!product_ready && wait_count < MAX_WAIT_COUNT) {
            if (production_completed[producer_id]) {
                product_ready = true;
                break;
            }

            if (FindProduct(producer_id) != -1) {
                product_ready = true;
                break;
            }

            // 只在第一次或状态变化时输出日志
            if (!logged_waiting || wait_count % 20 == 0) {
                if (IsProductBeingProduced(producer_id)) {
                    AddLog("产品" + to_string(producer_id) + "正在生产中，消费者" + to_string(info->thread_id) + "等待...", true);
                }
                else if (production_started[producer_id]) {
                    AddLog("产品" + to_string(producer_id) + "已开始生产但未完成，消费者" + to_string(info->thread_id) + "等待...", true);
                }
                else {
                    AddLog("产品" + to_string(producer_id) + "尚未生产，消费者" + to_string(info->thread_id) + "等待生产者启动...", true);
                }
                logged_waiting = true;
            }

            Sleep(100);
            wait_count++;
        }

        if (!product_ready) {
            AddLog("等待产品" + to_string(producer_id) + "超时，消费者" + to_string(info->thread_id) + "跳过该产品", true);
            continue;
        }

        // 等待产品信号量（带超时）
        DWORD waitResult = WaitForSingleObject(h_Semaphore[producer_id], 5000);
        if (waitResult != WAIT_OBJECT_0) {
            AddLog("获取产品" + to_string(producer_id) + "超时，消费者" + to_string(info->thread_id) + "跳过", true);
            continue;
        }

        int buffer_index = FindProduct(producer_id);
        if (buffer_index == -1) {
            AddLog("产品" + to_string(producer_id) + "已被其他消费者消费，消费者" + to_string(info->thread_id) + "跳过", true);
            continue;
        }

        EnterCriticalSection(&PC_Critical[buffer_index]);

        AddLog("消费者" + to_string(info->thread_id) + "开始消费" + to_string(producer_id) + "生产的产品", true);
        Sleep(500);

        buffer[buffer_index].consumer_count++;
        string consumeMsg = "消费者" + to_string(info->thread_id) + "成功消费" + to_string(producer_id) + "生产的产品";

        if (buffer[buffer_index].consumer_count >= buffer[buffer_index].total_consumers) {
            AddLog(consumeMsg, true);
            WaitForSingleObject(h_mutex, INFINITE);
            ReleaseBuffer(buffer_index);
            ReleaseMutex(h_mutex);
            PrintBufferStatus();
        }
        else {
            AddLog(consumeMsg, true);
        }

        LeaveCriticalSection(&PC_Critical[buffer_index]);
    }

    AddLog("消费者" + to_string(info->thread_id) + "完成所有消费需求", true);
    return 0;
}

int main() {
    // 初始化
    for (int i = 0; i < MAX_THREAD_NUM; i++) {
        production_started[i] = false;
        production_completed[i] = false;
    }

    InitializeCriticalSection(&log_critical);

    HANDLE hLoggerThread = CreateThread(NULL, 0, LoggerThread, NULL, 0, NULL);
    if (hLoggerThread == NULL) {
        cout << "创建日志线程失败!" << endl;
        return 1;
    }

    // 读取配置文件
    ifstream file("test2.txt");
    if (!file.is_open()) {
        cout << "无法打开测试用例文件!" << endl;
        logging_finished = true;
        WaitForSingleObject(hLoggerThread, INFINITE);
        CloseHandle(hLoggerThread);
        DeleteCriticalSection(&log_critical);
        return 1;
    }

    string line;
    getline(file, line);
    buffer_size = stoi(line);

    AddLog("缓冲区数目为：" + to_string(buffer_size));

    // 初始化缓冲区
    for (int i = 0; i < buffer_size; i++) {
        buffer[i].available = true;
        buffer[i].consumer_count = 0;
        buffer[i].total_consumers = 0;
        buffer[i].being_produced = false;
        InitializeCriticalSection(&PC_Critical[i]);
    }

    // 创建同步对象
    h_mutex = CreateMutex(NULL, FALSE, NULL);
    empty_semaphore = CreateSemaphore(NULL, buffer_size, buffer_size, NULL);
    for (int i = 0; i < MAX_THREAD_NUM; i++) {
        h_Semaphore[i] = CreateSemaphore(NULL, 0, MAX_THREAD_NUM, NULL);
        h_ProductReady[i] = CreateEvent(NULL, TRUE, FALSE, NULL);
    }

    // 读取线程配置
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (thread_count >= MAX_THREAD_NUM) break;

        stringstream ss(line);
        ThreadInfo info;
        info.product_count = 0;
        ss >> info.thread_id >> info.entity >> info.sleep_time;

        if (info.entity == 'C') {
            int product;
            while (ss >> product) {
                if (info.product_count < MAX_THREAD_NUM) {
                    info.products[info.product_count++] = product;
                }
            }
        }
        thread_info[thread_count++] = info;
    }
    file.close();

    // 显示线程信息
    AddLog("线程信息：");
    AddLog("线程号 类型  休眠时间  请求队列");
    for (int i = 0; i < thread_count; i++) {
        string info = to_string(thread_info[i].thread_id) + "\t" +
            thread_info[i].entity + "\t" +
            to_string(thread_info[i].sleep_time) + "\t";
        if (thread_info[i].entity == 'C') {
            for (int j = 0; j < thread_info[i].product_count; j++) {
                info += to_string(thread_info[i].products[j]) + " ";
            }
        }
        AddLog(info);
    }

    StartProcessLogging();
    AddLog("线程执行过程：", true);
    AddLog("==========================================", true);

    // 创建并等待线程
    HANDLE hThreads[MAX_THREAD_NUM];
    for (int i = 0; i < thread_count; i++) {
        if (thread_info[i].entity == 'P') {
            hThreads[i] = CreateThread(NULL, 0, Producer, &thread_info[i], 0, NULL);
        }
        else {
            hThreads[i] = CreateThread(NULL, 0, Consumer, &thread_info[i], 0, NULL);
        }
    }

    WaitForMultipleObjects(thread_count, hThreads, TRUE, INFINITE);

    // 清理资源
    for (int i = 0; i < thread_count; i++) CloseHandle(hThreads[i]);
    for (int i = 0; i < buffer_size; i++) DeleteCriticalSection(&PC_Critical[i]);
    CloseHandle(h_mutex);
    CloseHandle(empty_semaphore);
    for (int i = 0; i < MAX_THREAD_NUM; i++) {
        CloseHandle(h_Semaphore[i]);
        CloseHandle(h_ProductReady[i]);
    }

    AddLog("==========================================", true);
    AddLog("全部生产者和消费者都已完成它们的工作。", true);

    logging_finished = true;
    WaitForSingleObject(hLoggerThread, INFINITE);
    CloseHandle(hLoggerThread);
    DeleteCriticalSection(&log_critical);

    system("pause");
    return 0;
}