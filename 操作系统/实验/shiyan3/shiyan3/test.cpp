
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MEMORY_SIZE 1024  // 总内存大小
#define MIN_SIZE 16       // 最小不可分割分区大小

// 内存分区结构体
typedef struct MemoryBlock {
    int start_addr;      // 起始地址
    int size;           // 分区大小
    bool is_free;       // 是否空闲
    char process_name[20]; // 进程名
    struct MemoryBlock* next;
} MemoryBlock;

MemoryBlock* free_list = NULL;  // 空闲分区表

// 函数声明
void init_memory();
void display_memory_status();
int allocate_memory(int size, const char* process_name);
void free_memory(const char* process_name);
void merge_free_blocks();
void interactive_system();

// 初始化内存
void init_memory() {
    if (free_list != NULL) {
        // 清理现有内存
        MemoryBlock* current = free_list;
        while (current != NULL) {
            MemoryBlock* temp = current;
            current = current->next;
            free(temp);
        }
    }

    free_list = (MemoryBlock*)malloc(sizeof(MemoryBlock));
    free_list->start_addr = 0;
    free_list->size = MEMORY_SIZE;
    free_list->is_free = true;
    strcpy(free_list->process_name, "");
    free_list->next = NULL;
}

// 显示内存状态
void display_memory_status() {
    printf("\n=== 当前内存状态 ===\n");
    printf("总内存: %dKB\n", MEMORY_SIZE);

    MemoryBlock* current = free_list;
    int total_free = 0;
    int total_used = 0;
    int block_count = 0;

    printf("\n内存分区详情:\n");
    printf("起始地址-结束地址  大小   状态    进程\n");
    printf("------------------ -----  ------  --------\n");

    while (current != NULL) {
        printf("%4d - %-9d %5dKB  %-6s  %s\n",
            current->start_addr,
            current->start_addr + current->size - 1,
            current->size,
            current->is_free ? "空闲" : "已分配",
            current->is_free ? "" : current->process_name);

        if (current->is_free) {
            total_free += current->size;
        }
        else {
            total_used += current->size;
        }
        block_count++;
        current = current->next;
    }

    printf("\n统计: 空闲%dKB, 已分配%dKB, 分区数%d个\n",
        total_free, total_used, block_count);
    printf("内存利用率: %.1f%%\n", (float)total_used / MEMORY_SIZE * 100);
    printf("\n");
}

// 内存分配函数（首次适应算法 - 从内存低地址开始顺序搜索空闲分区链）
int allocate_memory(int size, const char* process_name) {
    if (size <= 0) {
        printf("错误：分配大小必须大于0\n");
        return -1;
    }

    if (size > MEMORY_SIZE) {
        printf("错误：分配大小超过总内存容量\n");
        return -1;
    }

    MemoryBlock* current = free_list;
    MemoryBlock* prev = NULL;

    while (current != NULL) {
        if (current->is_free && current->size >= size) {
            // 找到合适的分区
            if (current->size - size <= MIN_SIZE) {
                // 剩余部分太小，全部分配
                current->is_free = false;
                strcpy(current->process_name, process_name);
                printf("分配成功：进程%s，地址%d-%d，大小%dKB\n",
                    process_name, current->start_addr,
                    current->start_addr + current->size - 1, current->size);
                return current->start_addr;
            }
            else {
                // 从该分区中按请求的大小划分出一块内存空间分配出去
                MemoryBlock* new_block = (MemoryBlock*)malloc(sizeof(MemoryBlock));
                new_block->start_addr = current->start_addr + size;
                new_block->size = current->size - size;
                new_block->is_free = true;
                strcpy(new_block->process_name, "");
                new_block->next = current->next;

                current->size = size;
                current->is_free = false;
                strcpy(current->process_name, process_name);
                current->next = new_block;

                printf("分配成功：进程%s，地址%d-%d，大小%dKB\n",
                    process_name, current->start_addr,
                    current->start_addr + size - 1, size);
                return current->start_addr;
            }
        }
        prev = current;
        current = current->next;
    }

    printf("错误：内存不足，无法为进程%s分配%dKB内存\n", process_name, size);
    return -1;
}

// 内存回收函数
void free_memory(const char* process_name) {
    MemoryBlock* current = free_list;
    bool found = false;

    while (current != NULL) {
        if (!current->is_free && strcmp(current->process_name, process_name) == 0) {
            current->is_free = true;
            printf("回收成功：进程%s，地址%d，大小%dKB\n",
                process_name, current->start_addr, current->size);
            strcpy(current->process_name, "");
            found = true;
            break;
        }
        current = current->next;
    }

    if (!found) {
        printf("错误：未找到进程%s对应的分配分区\n", process_name);
        return;
    }

    // 合并相邻空闲分区（处理四种回收情况）
    merge_free_blocks();
}

// 合并相邻空闲分区（实现四种回收情况的处理）
void merge_free_blocks() {
    MemoryBlock* current = free_list;
    MemoryBlock* prev = NULL;

    while (current != NULL && current->next != NULL) {
        if (current->is_free) {
            MemoryBlock* next_block = current->next;

            // 情况③：回收区同时与前后两个分区相邻接
            if (prev != NULL && prev->is_free && next_block->is_free &&
                prev->start_addr + prev->size == current->start_addr &&
                current->start_addr + current->size == next_block->start_addr) {

                prev->size += current->size + next_block->size;
                prev->next = next_block->next;
                free(current);
                free(next_block);
                current = prev;
                continue;
            }

            // 情况①：回收区与前一个空闲分区相邻接
            if (prev != NULL && prev->is_free &&
                prev->start_addr + prev->size == current->start_addr) {
                prev->size += current->size;
                prev->next = current->next;
                free(current);
                current = prev;
                continue;
            }

            // 情况②：回收区与后一个空闲分区相邻接
            if (next_block->is_free &&
                current->start_addr + current->size == next_block->start_addr) {
                current->size += next_block->size;
                current->next = next_block->next;
                free(next_block);
                continue;
            }

            // 情况④：回收区不与前后分区相邻接，保持独立
        }
        prev = current;
        current = current->next;
    }
}

// 交互式系统
void interactive_system() {
    int choice;
    char process_name[20];
    int size;

    init_memory();

    while (1) {
        printf("=== 内存管理系统 ===\n");

        printf("\n请选择操作:\n");
        printf("1. 分配内存 - 为指定进程分配内存空间\n");
        printf("2. 回收内存 - 释放指定进程占用的内存\n");
        printf("3. 显示状态\n");
        printf("4. 退出\n");
        printf("请选择: ");

        if (scanf("%d", &choice) != 1) {
            printf("输入错误，请重新选择\n");
            while (getchar() != '\n'); // 清空输入缓冲区
            continue;
        }

        switch (choice) {
        case 1:
            printf("请输入进程名: ");
            scanf("%s", process_name);
            printf("请输入分配大小(KB): ");
            scanf("%d", &size);
            allocate_memory(size, process_name);
            display_memory_status();
            break;

        case 2:
            printf("请输入要回收的进程名: ");
            scanf("%s", process_name);
            free_memory(process_name);
            display_memory_status();
            break;

        case 3:
            display_memory_status();
            break;

        case 4:{
            printf("感谢使用内存管理系统！\n");

            // 清理内存
            MemoryBlock* current = free_list;
            while (current != NULL) {
                MemoryBlock* temp = current;
                current = current->next;
                free(temp);
            }
            return;
        }
        default:
            printf("无效选择，请重新输入\n");
        }

        while (getchar() != '\n'); // 清空输入缓冲区
    }
}

// 主函数
int main() {
    interactive_system();
    return 0;
}