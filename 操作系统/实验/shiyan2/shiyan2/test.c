#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义进程控制块PCB
typedef struct pcb {
    char name[10];     // 进程名
    char state;        // 进程状态: W(就绪), R(运行), F(完成)
    int super;         // 优先数
    int ntime;         // 需要运行时间
    int rtime;         // 已用CPU时间
    struct pcb* link;  // 链接指针
} PCB;

PCB* ready = NULL;

// 初始化进程队列
void init_processes() {
    // 根据图片中的顺序：P1, P0, P4, P3, P2, P5
    char* process_order[] = { "P1", "P0", "P4", "P3", "P2", "P5" };
    int priorities[] = { 3, 4, 2, 1, 6, 5 };      // 优先级
    int run_times[] = { 2, 3, 4, 2, 3, 5 };       // 运行时间

    for (int i = 0; i < 6; i++) {
        PCB* new_process = (PCB*)malloc(sizeof(PCB));
        strcpy(new_process->name, process_order[i]);
        new_process->super = priorities[i];
        new_process->ntime = run_times[i];
        new_process->state = 'W'; // 初始状态为就绪
        new_process->rtime = 0;   // 已用CPU时间初始为0
        new_process->link = NULL;

        // 按优先级插入到就绪队列（从高到低排序）
        if (ready == NULL) {
            ready = new_process;
        }
        else {
            PCB* current = ready;
            PCB* prev = NULL;

            // 找到插入位置（按优先级从高到低）
            while (current != NULL && current->super >= new_process->super) {
                prev = current;
                current = current->link;
            }

            if (prev == NULL) {
                // 插入到队列头部
                new_process->link = ready;
                ready = new_process;
            }
            else {
                // 插入到中间或尾部
                new_process->link = prev->link;
                prev->link = new_process;
            }
        }
    }
}

// 将进程重新插入到就绪队列
void insert_to_ready_queue(PCB* process) {
    if (ready == NULL) {
        ready = process;
        process->link = NULL;
        return;
    }

    PCB* current = ready;
    PCB* prev = NULL;

    // 找到插入位置（按优先级从高到低）
    while (current != NULL && current->super >= process->super) {
        prev = current;
        current = current->link;
    }

    if (prev == NULL) {
        // 插入到队列头部
        process->link = ready;
        ready = process;
    }
    else {
        // 插入到中间或尾部
        process->link = prev->link;
        prev->link = process;
    }
}

// 打印所有进程状态表格
void print_all_processes_table() {
    printf("----------------------------------------\n");
    printf("Name\tState\tSuper\tNtime\tRtime\n");
    PCB* temp = ready;
    while (temp != NULL) {
        printf("%s\t%c\t%d\t%d\t%d\n",
            temp->name, temp->state, temp->super,
            temp->ntime, temp->rtime);
        temp = temp->link;
    }
    printf("----------------------------------------\n");
}

// 打印就绪队列
void print_ready_queue_arrow() {
    PCB* temp = ready;
    int first = 1;
    while (temp != NULL) {
        if (temp->state == 'W') {
            if (!first) printf(" -> ");
            printf("%s", temp->name);
            first = 0;
        }
        temp = temp->link;
    }
    if (first) printf("空");
    printf("\n");
}

// 选择最高优先级的就绪进程
PCB* select_highest_priority() {
    PCB* current = ready;
    PCB* highest = NULL;

    while (current != NULL) {
        if (current->state == 'W') {
            if (highest == NULL || current->super > highest->super) {
                highest = current;
            }
        }
        current = current->link;
    }

    return highest;
}

// 检查是否所有进程都完成
int all_processes_completed() {
    PCB* temp = ready;
    while (temp != NULL) {
        if (temp->state != 'F') {
            return 0;
        }
        temp = temp->link;
    }
    return 1;
}

// 进程调度
void schedule() {
    int time_slice = 0;
    int execute_number = 0;

    printf("=== 进程调度开始 ===\n");
    printf("初始进程状态:\n");
    print_all_processes_table();
    printf("\n");

    while (!all_processes_completed()) {
        PCB* running_process = select_highest_priority();

        if (running_process == NULL) {
            printf("\n错误：没有找到可运行的进程！\n");
            break;
        }

        printf("\n============== 时间片 %d ================\n", time_slice);
        // 设置运行状态
        running_process->state = 'R';
        execute_number++;
        time_slice++;

        printf("当前正在运行的进程是: %s\n", running_process->name);
        printf("----------------------------------------\n");
        printf("Name\tState\tSuper\tNtime\tRtime\n");
        printf("%s\t%c\t%d\t%d\t%d\n",
            running_process->name, running_process->state, running_process->super,
            running_process->ntime, running_process->rtime);
        printf("----------------------------------------\n");
        printf("当前就绪队列:\n");
        PCB* temp = ready;
        int has_ready = 0;
        while (temp != NULL) {
            if (temp->state == 'W') {
                if (!has_ready) {
                    printf("----------------------------------------\n");
                    printf("Name\tState\tSuper\tNtime\tRtime\n");
                    has_ready = 1;
                }
                printf("%s\t%c\t%d\t%d\t%d\n",
                    temp->name, temp->state, temp->super,
                    temp->ntime, temp->rtime);
                
            }
            temp = temp->link;
        }
        printf("----------------------------------------\n");
        if (!has_ready) {
            printf("就绪队列为空\n");
        }

        // 进程运行一个时间片
        running_process->rtime++;

        // 检查进程是否完成
        if (running_process->rtime >= running_process->ntime) {
            running_process->state = 'F';  // 状态改为F
            printf("进程 %s 已完成！状态改为F\n", running_process->name);
        }
        else {
            // 未完成，降低优先级，重新设为就绪状态
            running_process->super--;
            running_process->state = 'W';
            printf("\n******\n");
            printf("进程 %s 运行一次，优先级降为 %d\n", running_process->name, running_process->super);

            // 重新按优先级插入到就绪队列
            // 先移除再插入
            PCB* prev = NULL;
            PCB* current = ready;
            while (current != NULL && current != running_process) {
                prev = current;
                current = current->link;
            }
            if (prev == NULL) {
                ready = running_process->link;
            }
            else {
                prev->link = running_process->link;
            }
            insert_to_ready_queue(running_process);
        }

        printf("调度后的就绪队列: ");
        print_ready_queue_arrow();

        printf("\n时间片 %d 结束后的所有进程状态:\n", time_slice);
        print_all_processes_table();

        printf("=========================================\n\n");

    }

    printf("\n所有进程都已完成！总共使用 %d 个时间片\n", time_slice);
}

// 释放内存
void free_memory() {
    PCB* current = ready;
    while (current != NULL) {
        PCB* next = current->link;
        free(current);
        current = next;
    }
}

int main() {
    printf("=== 进程调度实验 ===\n");
    printf("进程进入顺序: P1 → P0 → P4 → P3 → P2 → P5\n");
    printf("优先级: P1(3), P0(4), P4(2), P3(1), P2(6), P5(5)\n");
    printf("运行时间: P1(2), P0(3), P4(4), P3(2), P2(3), P5(5)\n\n");

    // 初始化进程
    init_processes();

    // 开始调度
    schedule();

    // 释放内存
    free_memory();

    return 0;
}