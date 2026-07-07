#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>

using namespace std;

class BankerAlgorithm {
private:
    int n; // 进程数
    int m; // 资源种类数
    vector<int> Available; // 可利用资源向量
    vector<vector<int>> Max; // 最大需求矩阵
    vector<vector<int>> Allocation; // 分配矩阵
    vector<vector<int>> Need; // 需求矩阵
    vector<bool> Finish; // 完成标记向量

public:
    // 初始化系统数据
    void initializeSystem() {
        cout << "=== 银行家算法系统初始化 ===" << endl;

        // 输入资源种类数
        cout << "请输入资源种类数 m: ";
        cin >> m;

        // 输入各类资源总数
        Available.resize(m);
        cout << "请输入" << m << "类资源的总数 (格式: R0 R1 R2 ...): ";
        for (int j = 0; j < m; j++) {
            cin >> Available[j];
        }

        // 输入进程数
        cout << "请输入进程数 n: ";
        cin >> n;

        // 初始化矩阵
        Max.resize(n, vector<int>(m));
        Allocation.resize(n, vector<int>(m, 0));
        Need.resize(n, vector<int>(m));
        Finish.resize(n, false);

        // 输入每个进程的最大需求矩阵
        cout << "\n=== 输入每个进程的最大需求矩阵 ===" << endl;
        for (int i = 0; i < n; i++) {
            cout << "请输入进程 P" << i << "对" << m << "类资源的最大需求 (格式: R0 R1 R2 ...): ";
            for (int j = 0; j < m; j++) {
                cin >> Max[i][j];
                // 检查最大需求是否超过资源总数
                while (Max[i][j] > Available[j]) {
                    cout << "错误：进程 P" << i << "对资源 R" << j
                        << "的最大需求超过系统资源总数(" << Available[j] << ")，请重新输入: ";
                    cin >> Max[i][j];
                }
            }
        }

        // 输入初始分配矩阵
        cout << "\n=== 输入初始分配矩阵 ===" << endl;
        cout << "请输入每个进程当前已分配的资源数量:" << endl;
        for (int i = 0; i < n; i++) {
            cout << "请输入进程 P" << i << "已分配的" << m << "类资源 (格式: R0 R1 R2 ...): ";
            for (int j = 0; j < m; j++) {
                cin >> Allocation[i][j];
                // 检查分配是否超过最大需求
                while (Allocation[i][j] > Max[i][j]) {
                    cout << "错误：分配数量超过最大需求，请重新输入: ";
                    cin >> Allocation[i][j];
                }
                // 检查分配是否超过可用资源
                while (Allocation[i][j] > Available[j]) {
                    cout << "错误：分配数量超过系统资源总数，请重新输入: ";
                    cin >> Allocation[i][j];
                }
            }
        }

        // 计算Need矩阵（Max - Allocation）
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                Need[i][j] = Max[i][j] - Allocation[i][j];
            }
        }

        // 计算实际可用资源（减去已分配的资源）
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                Available[j] -= Allocation[i][j];
            }
        }

        cout << "\n系统初始化完成！" << endl;
        displayStatusExactImageFormat();
    }

    void displayStatusExactImageFormat() {
        cout << "\n";
        cout << "┌───────────────────────────────────────────────────────────────┐" << endl;
        cout << "│                      银行家算法资源分配表                     │" << endl;
        cout << "├─────────┬─────────────────┬─────────────────┬─────────────────┤" << endl;
        cout << "│  进程   │  最大需求矩阵   │    分配矩阵     │     需求矩阵    │" << endl;
        cout << "├─────────┼─────┬─────┬─────┼─────┬─────┬─────┼─────┬─────┬─────┤" << endl;
        cout << "│         │ R0  │ R1  │ R2  │ R0  │ R1  │ R2  │ R0  │ R1  │ R2  │ " << endl;
        cout << "├─────────┼─────┼─────┼─────┼─────┼─────┼─────┼─────┼─────┼─────┤" << endl;

        for (int i = 0; i < n; i++) {
            cout << "│    P" << i << "   │ ";
            // Max矩阵
            cout << setw(2) << Max[i][0] << "  │ " << setw(2) << Max[i][1] << "  │ " << setw(2) << Max[i][2] << "  │ ";
            // Allocation矩阵
            cout << setw(2) << Allocation[i][0] << "  │ " << setw(2) << Allocation[i][1] << "  │ " << setw(2) << Allocation[i][2] << "  │ ";
            // Need矩阵
            cout << setw(2) << Need[i][0] << "  │ " << setw(2) << Need[i][1] << "  │ " << setw(2) << Need[i][2] << "  │";
            cout << endl;
            if (i < n - 1) {
                cout << "├─────────┼─────┼─────┼─────┼─────┼─────┼─────┼─────┼─────┼─────┤" << endl;
            }
        }

        cout << "└─────────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┘" << endl;

        // 显示可用资源
        cout << "可用资源 Available: ";
        for (int j = 0; j < m; j++) {
            cout << "R" << j << "=" << Available[j] << " ";
        }
        cout << endl;
    }

    //// 安全性检查算法
    //bool isSafeState() {
    //    vector<int> Work = Available;
    //    vector<bool> Finish_local(n, false);
    //    vector<int> safeSequence;

    //    bool found;
    //    int count = 0;
    //    cout << "\n=== 安全性检查过程 ===" << endl;

    //    do {
    //        found = false;
    //        for (int i = 0; i < n; i++) {
    //            if (!Finish_local[i]) {
    //                bool canAllocate = true;
    //                for (int j = 0; j < m; j++) {
    //                    if (Need[i][j] > Work[j]) {
    //                        canAllocate = false;
    //                        break;
    //                    }
    //                }

    //                if (canAllocate) {
    //                    cout << "第" << ++count << "步: 找到可分配进程 P" << i << endl;
    //                    cout << "  Work: ";
    //                    for (int j = 0; j < m; j++) {
    //                        cout << "R" << j << "=" << Work[j] << " ";
    //                    }
    //                    cout << " >= Need[P" << i << "]: ";
    //                    for (int j = 0; j < m; j++) {
    //                        cout << "R" << j << "=" << Need[i][j] << " ";
    //                    }
    //                    cout << endl;

    //                    for (int j = 0; j < m; j++) {
    //                        Work[j] += Allocation[i][j];
    //                    }
    //                    Finish_local[i] = true;
    //                    safeSequence.push_back(i);
    //                    found = true;

    //                    cout << "  分配后 Work: ";
    //                    for (int j = 0; j < m; j++) {
    //                        cout << "R" << j << "=" << Work[j] << " ";
    //                    }
    //                    cout << endl;
    //                }
    //            }
    //        }
    //    } while (found);

    //    bool safe = true;
    //    for (int i = 0; i < n; i++) {
    //        if (!Finish_local[i]) {
    //            safe = false;
    //            break;
    //        }
    //    }

    //    if (safe) {
    //        cout << "\n系统处于安全状态，安全序列为: ";
    //        for (size_t i = 0; i < safeSequence.size(); i++) {
    //            cout << "P" << safeSequence[i];
    //            if (i != safeSequence.size() - 1) cout << " → ";
    //        }
    //        cout << endl;
    //    }
    //    else {
    //        cout << "\n系统处于不安全状态！" << endl;
    //    }

    //    return safe;
    //}
       // 改进的安全性检查算法，显示所有安全序列
    bool isSafeState() {
        vector<int> Work = Available;
        vector<bool> Finish_local(n, false);
        vector<int> currentSequence;
        vector<vector<int>> allSequences;

        cout << "\n=== 安全性检查过程 ===" << endl;

        // 查找所有安全序列
        findAllSafeSequences(Work, Finish_local, currentSequence, allSequences);

        if (!allSequences.empty()) {
            cout << "\n系统处于安全状态！" << endl;
            cout << "共找到 " << allSequences.size() << " 个安全序列：" << endl;

            // 显示所有安全序列
            for (size_t seqIdx = 0; seqIdx < allSequences.size(); seqIdx++) {
                cout << "安全序列 " << seqIdx + 1 << ": ";
                for (size_t i = 0; i < allSequences[seqIdx].size(); i++) {
                    cout << "P" << allSequences[seqIdx][i];
                    if (i != allSequences[seqIdx].size() - 1) cout << " → ";
                }
                cout << endl;
            }

            return true;
        }
        else {
            cout << "\n系统处于不安全状态！未找到任何安全序列。" << endl;
            return false;
        }
    }

    // 银行家算法
    bool requestResources(int processId, vector<int> request) {
        cout << "\n=== 进程 P" << processId << " 请求资源 ===" << endl;
        cout << "请求资源: ";
        for (int j = 0; j < m; j++) {
            cout << "R" << j << "=" << request[j] << " ";
        }
        cout << endl;

        // 步骤1：检查请求是否超过需求
        for (int j = 0; j < m; j++) {
            if (request[j] > Need[processId][j]) {
                cout << "错误：请求超过最大需求！Need[P" << processId << "][R" << j << "]="
                    << Need[processId][j] << " < 请求值=" << request[j] << endl;
                return false;
            }
        }

        // 步骤2：检查系统是否有足够资源
        for (int j = 0; j < m; j++) {
            if (request[j] > Available[j]) {
                cout << "资源不足！Available[R" << j << "]=" << Available[j]
                    << " < 请求值=" << request[j] << endl;
                return false;
            }
        }

        // 步骤3：试探性分配
        vector<int> Available_temp = Available;
        vector<vector<int>> Allocation_temp = Allocation;
        vector<vector<int>> Need_temp = Need;

        for (int j = 0; j < m; j++) {
            Available[j] -= request[j];
            Allocation[processId][j] += request[j];
            Need[processId][j] -= request[j];
        }

        cout << "试探性分配成功，新状态：" << endl;
        displayStatusExactImageFormat();

        // 步骤4：安全性检查
        if (isSafeState()) {
            cout << "分配成功！资源已正式分配给进程 P" << processId << endl;

            // 检查进程是否完成
            bool finished = true;
            for (int j = 0; j < m; j++) {
                if (Need[processId][j] > 0) {
                    finished = false;
                    break;
                }
            }
            if (finished) {
                cout << "进程 P" << processId << " 已完成任务！" << endl;
                Finish[processId] = true;
            }

            return true;
        }
        else {
            cout << "分配会导致系统不安全，恢复原始状态！" << endl;
            Available = Available_temp;
            Allocation = Allocation_temp;
            Need = Need_temp;
            return false;
        }
    }

    // 递归函数查找所有安全序列
    void findAllSafeSequences(vector<int>& Work, vector<bool>& Finish_local,
        vector<int>& currentSequence, vector<vector<int>>& allSequences) {
        // 如果所有进程都完成，保存当前序列
        if (currentSequence.size() == n) {
            allSequences.push_back(currentSequence);
            return;
        }

        // 尝试每个未完成的进程
        for (int i = 0; i < n; i++) {
            if (!Finish_local[i]) {
                bool canAllocate = true;
                // 检查资源是否足够
                for (int j = 0; j < m; j++) {
                    if (Need[i][j] > Work[j]) {
                        canAllocate = false;
                        break;
                    }
                }

                if (canAllocate) {
                    // 模拟分配资源
                    vector<int> newWork = Work;
                    for (int j = 0; j < m; j++) {
                        newWork[j] += Allocation[i][j];
                    }

                    vector<bool> newFinish = Finish_local;
                    newFinish[i] = true;

                    vector<int> newSequence = currentSequence;
                    newSequence.push_back(i);

                    // 递归查找
                    findAllSafeSequences(newWork, newFinish, newSequence, allSequences);
                }
            }
        }
    }

    // 显示所有可能的安全序列及其发现过程
    void displayAllSafeSequencesDetailed() {
        vector<int> Work = Available;
        vector<bool> Finish_local(n, false);
        vector<int> currentSequence;
        vector<vector<int>> allSequences;

        // 查找所有安全序列
        findAllSafeSequences(Work, Finish_local, currentSequence, allSequences);

        if (!allSequences.empty()) {
            cout << "\n=== 所有安全序列的详细发现过程 ===" << endl;

            for (size_t seqIdx = 0; seqIdx < allSequences.size(); seqIdx++) {
                cout << "\n--- 安全序列 " << seqIdx + 1 << "发现过程 ---" << endl;
                vector<int> currentWork = Available;
                vector<bool> currentFinish(n, false);

                for (size_t step = 0; step < allSequences[seqIdx].size(); step++) {
                    int processId = allSequences[seqIdx][step];
                    cout << "第" << step + 1 << "步: 选择进程 P" << processId << endl;
                    cout << "  当前Work: ";
                    for (int j = 0; j < m; j++) {
                        cout << "R" << j << "=" << currentWork[j] << " ";
                    }
                    cout << " >= Need[P" << processId << "]: ";
                    for (int j = 0; j < m; j++) {
                        cout << "R" << j << "=" << Need[processId][j] << " ";
                    }
                    cout << endl;

                    for (int j = 0; j < m; j++) {
                        currentWork[j] += Allocation[processId][j];
                    }
                    currentFinish[processId] = true;

                    cout << "  分配后Work: ";
                    for (int j = 0; j < m; j++) {
                        cout << "R" << j << "=" << currentWork[j] << " ";
                    }
                    cout << endl;
                }

                cout << "最终安全序列: ";
                for (size_t i = 0; i < allSequences[seqIdx].size(); i++) {
                    cout << "P" << allSequences[seqIdx][i];
                    if (i != allSequences[seqIdx].size() - 1) cout << " → ";
                }
                cout << endl;
            }
        }
    }

    void run() {
        initializeSystem();

        cout << "\n初始状态安全性检查：" << endl;
        isSafeState();

        while (true) {
            cout << "\n=== 银行家算法模拟菜单 ===" << endl;
            cout << "1. 请求资源分配" << endl;
            cout << "2. 显示资源分配表" << endl;
            cout << "3. 检查系统安全性" << endl;
            cout << "4. 重新初始化系统" << endl;
            cout << "5. 显示所有安全序列详细过程" << endl;  // 新增选项
            cout << "6. 退出" << endl;
            cout << "请选择操作: ";

            int choice;
            cin >> choice;

            switch (choice) {
            case 1: {
                int processId;
                cout << "请输入进程ID (0-" << n - 1 << "): ";
                cin >> processId;

                if (processId < 0 || processId >= n) {
                    cout << "无效进程ID！" << endl;
                    break;
                }

                if (Finish[processId]) {
                    cout << "进程 P" << processId << " 已完成，无需分配资源！" << endl;
                    break;
                }

                vector<int> request(m);
                cout << "请输入" << m << "类资源请求 (格式: R0 R1 R2 ...): ";
                for (int j = 0; j < m; j++) {
                    cin >> request[j];
                }

                requestResources(processId, request);
                break;
            }
            case 2:
                displayStatusExactImageFormat();
                break;
            case 3:
                isSafeState();
                break;
            case 4:
                initializeSystem();
                break;
            case 5:
                displayAllSafeSequencesDetailed();
                break;
            case 6:
                cout << "程序结束！" << endl;
                return;
            default:
                cout << "无效选择！" << endl;
            }
        }
    }
};

int main() {
    BankerAlgorithm banker;
    banker.run();
    return 0;
}