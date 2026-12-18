/*
 * 音乐播放器（C 版本）—— 歌曲管理功能实现
 * ------------------------------------------------------------
 * 依据《C版本-音乐播放器实现步骤》文档实现。
 * 数据结构：链表（歌曲列表）、队列（播放队列）、栈（播放历史）。
 *
 * 阶段划分：
 *   第一阶段：项目基础搭建（头文件、常量）
 *   第二阶段：数据结构定义（Song / ListNode / Queue / Stack）
 *   第三阶段：链表操作（歌曲列表管理）
 *   第四阶段：队列操作（播放队列）
 *   第五阶段：栈操作（播放历史）
 *   第六阶段：辅助功能（录入、长度、随机选歌）
 *   第七阶段：菜单系统
 *   第八阶段：主程序整合
 *   第九阶段：测试与调试（见 README.md / test_cases.txt）
 */

#include <stdio.h>    // 用于输入输出（printf, scanf, fgets等）
#include <stdlib.h>   // 用于动态内存分配（malloc, free）
#include <string.h>   // 用于字符串操作（strcpy, strcmp, strlen等）
#include <time.h>     // 用于随机数生成（time, srand, rand）

#ifdef _WIN32
#include <windows.h>  // 用于 SetConsoleOutputCP，保证中文输出正常
#endif

/* ---------- 常量定义 ---------- */
#define MAX_NAME_LEN   100   // 歌曲名称最大长度
#define MAX_ARTIST_LEN 100   // 歌手名称最大长度
#define MAX_ALBUM_LEN  100   // 专辑名称最大长度

/* ---------- 数据结构定义 ---------- */

// 歌曲信息结构体（大驼峰命名）
typedef struct {
    char name[MAX_NAME_LEN];      // 歌曲名称
    char artist[MAX_ARTIST_LEN];  // 歌手
    char album[MAX_ALBUM_LEN];    // 专辑
} Song;

// 链表节点（用于存储歌曲列表）
typedef struct ListNode {
    Song song;                 // 存储歌曲信息
    struct ListNode* next;     // 指向下一个节点的指针
} ListNode;

// 队列节点（用于播放队列）
typedef struct QueueNode {
    Song song;
    struct QueueNode* next;
} QueueNode;

// 队列结构（先进先出 FIFO）
typedef struct Queue {
    QueueNode* front;  // 队头指针
    QueueNode* rear;   // 队尾指针
    int size;          // 队列大小
} Queue;

// 栈节点（用于播放历史）
typedef struct StackNode {
    Song song;
    struct StackNode* next;
} StackNode;

// 栈结构（后进先出 LIFO）
typedef struct Stack {
    StackNode* top;  // 栈顶指针
    int size;        // 栈大小
} Stack;

/* ================= 第三阶段：链表操作实现 ================= */

// 创建链表节点
ListNode* createListNode(Song song) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    node->song = song;
    node->next = NULL;
    return node;
}

// 在链表末尾添加歌曲
void addSongToList(ListNode** head, Song song) {
    ListNode* newNode = createListNode(song);
    if (newNode == NULL) return;

    if (*head == NULL) {
        // 如果链表为空，新节点成为头节点
        *head = newNode;
    } else {
        // 如果链表不为空，找到最后一个节点
        ListNode* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

// 根据名称查找歌曲
ListNode* findSongInList(ListNode* head, char* name) {
    ListNode* current = head;
    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;  // 找到匹配的歌曲
        }
        current = current->next;
    }
    return NULL;  // 未找到
}

// 根据名称删除歌曲：返回 0 删除失败，返回 1 删除成功
int deleteSongFromList(ListNode** head, char* name) {
    if (*head == NULL) {
        printf("Song List is Empty ！\n");
        return 0;
    }

    ListNode* current = *head;
    ListNode* prev = NULL;

    // 如果删除的是头节点
    if (strcmp(current->song.name, name) == 0) {
        *head = current->next;
        free(current);
        printf("歌曲 \"%s\" 删除成功！\n", name);
        return 1;
    }

    // 查找要删除的节点
    while (current != NULL && strcmp(current->song.name, name) != 0) {
        prev = current;
        current = current->next;
    }
    // 异常判断：已到链表末尾仍未找到
    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    prev->next = current->next;
    free(current);
    printf("歌曲 \"%s\" 删除成功！\n", name);
    return 1;
}

// 显示所有歌曲
void displayAllSongs(ListNode* head) {
    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    int index = 1;
    ListNode* current = head;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n\n");
}

// 修改歌曲信息
int modifySongInList(ListNode* head, char* name) {
    ListNode* node = findSongInList(head, name);
    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    printf("当前歌曲信息：\n");
    printf("  名称：%s\n", node->song.name);
    printf("  歌手：%s\n", node->song.artist);
    printf("  专辑：%s\n", node->song.album);
    printf("\n请输入新的信息：\n");

    // 读取新名称（直接回车保持原值）
    printf("新名称（直接回车保持原值）：");
    char newName[MAX_NAME_LEN];
    if (fgets(newName, sizeof(newName), stdin) != NULL) {
        newName[strcspn(newName, "\n")] = 0;  // 移除换行符
        if (strlen(newName) > 0) {
            strcpy(node->song.name, newName);
        }
    }

    printf("新歌手（直接回车保持原值）：");
    char newArtist[MAX_ARTIST_LEN];
    if (fgets(newArtist, sizeof(newArtist), stdin) != NULL) {
        newArtist[strcspn(newArtist, "\n")] = 0;
        if (strlen(newArtist) > 0) {
            strcpy(node->song.artist, newArtist);
        }
    }

    printf("新专辑（直接回车保持原值）：");
    char newAlbum[MAX_ALBUM_LEN];
    if (fgets(newAlbum, sizeof(newAlbum), stdin) != NULL) {
        newAlbum[strcspn(newAlbum, "\n")] = 0;
        if (strlen(newAlbum) > 0) {
            strcpy(node->song.album, newAlbum);
        }
    }

    printf("修改成功！\n");
    return 1;
}

// 按名称排序（冒泡排序，只交换数据不交换节点）
void sortSongsByName(ListNode** head) {
    if (*head == NULL || (*head)->next == NULL) {
        return;  // 空链表或只有一个节点，无需排序
    }

    int swapped;
    ListNode* ptr1;
    ListNode* lptr = NULL;

    do {
        swapped = 0;
        ptr1 = *head;
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                Song temp = ptr1->song;
                ptr1->song = ptr1->next->song;
                ptr1->next->song = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("歌曲列表已按名称排序！\n");
}

// 释放链表内存
void freeList(ListNode** head) {
    ListNode* current = *head;
    while (current != NULL) {
        ListNode* next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

/* ================= 第四阶段：队列操作实现 ================= */

// 初始化队列
void initQueue(Queue* queue) {
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

// 入队（添加歌曲到播放队列）
void enqueue(Queue* queue, Song song) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }
    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        // 队列为空，新节点既是队头也是队尾
        queue->front = queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

// 出队（播放下一首）
int dequeue(Queue* queue, Song* song) {
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }

    QueueNode* temp = queue->front;
    *song = temp->song;             // 将歌曲信息复制到输出参数
    queue->front = queue->front->next;

    // 如果队列变空，rear 也要设为 NULL
    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    queue->size--;
    return 1;
}

// 显示播放队列
void displayQueue(Queue* queue) {
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n========== 播放队列 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    int index = 1;
    QueueNode* current = queue->front;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

// 清空队列
void clearQueue(Queue* queue) {
    while (queue->front != NULL) {
        QueueNode* temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }
    queue->rear = NULL;
    queue->size = 0;
}

/* ================= 第五阶段：栈操作实现（播放历史） ================= */

// 初始化栈
void initStack(Stack* stack) {
    stack->top = NULL;
    stack->size = 0;
}

// 入栈（把播放过的歌曲压入历史）
void pushStack(Stack* stack, Song song) {
    StackNode* node = (StackNode*)malloc(sizeof(StackNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        return;
    }
    node->song = song;
    node->next = stack->top;  // 新节点指向原栈顶
    stack->top = node;        // 更新栈顶
    stack->size++;
}

// 出栈（取最近播放的一首）
int popStack(Stack* stack, Song* song) {
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }
    StackNode* temp = stack->top;
    *song = temp->song;
    stack->top = stack->top->next;
    free(temp);
    stack->size--;
    return 1;
}

// 显示播放历史（不删除元素，最近播放排在最前）
void displayStack(Stack* stack) {
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n========== 播放历史 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    int index = 1;
    StackNode* current = stack->top;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("历史中共有 %d 首歌曲\n\n", stack->size);
}

// 清空栈
void clearStack(Stack* stack) {
    StackNode* current = stack->top;
    while (current != NULL) {
        StackNode* next = current->next;
        free(current);
        current = next;
    }
    stack->top = NULL;
    stack->size = 0;
}

/* ================= 第六阶段：辅助功能实现 ================= */

// 读取一行字符串并去掉结尾换行符
static void readLine(char* buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = 0;
}

// 输入歌曲信息
Song inputSongInfo(void) {
    Song song;
    printf("请输入歌曲名称：");
    readLine(song.name, sizeof(song.name));
    printf("请输入歌手：");
    readLine(song.artist, sizeof(song.artist));
    printf("请输入专辑：");
    readLine(song.album, sizeof(song.album));
    return song;
}

// 获取链表长度
int getListLength(ListNode* head) {
    int length = 0;
    ListNode* current = head;
    while (current != NULL) {
        length++;
        current = current->next;
    }
    return length;
}

// 随机选择一首歌曲（返回节点指针）
ListNode* randomSelectSong(ListNode* head) {
    int length = getListLength(head);
    if (length == 0) {
        printf("歌曲列表为空，无法随机选择！\n");
        return NULL;
    }
    int index = rand() % length;  // 0 ~ length-1
    ListNode* current = head;
    int i;
    for (i = 0; i < index; i++) {
        current = current->next;
    }
    return current;
}

/* ================= 第七阶段：菜单系统实现 ================= */

// 主菜单
void printMainMenu(void) {
    printf("\n=========== 音乐播放器 ===========\n");
    printf("1. 歌曲管理（列表增删改查）\n");
    printf("2. 播放队列\n");
    printf("3. 播放历史\n");
    printf("4. 随机播放一首歌\n");
    printf("0. 退出程序\n");
    printf("请选择：");
}

// 歌曲管理子菜单
void printSongMenu(void) {
    printf("\n-------- 歌曲管理 --------\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查看所有歌曲\n");
    printf("5. 按名称排序\n");
    printf("0. 返回上级\n");
    printf("请选择：");
}

// 播放队列子菜单
void printQueueMenu(void) {
    printf("\n-------- 播放队列 --------\n");
    printf("1. 将列表中的歌曲加入队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 播放下一首（出队并记录历史）\n");
    printf("4. 清空播放队列\n");
    printf("0. 返回上级\n");
    printf("请选择：");
}

// 播放历史子菜单
void printHistoryMenu(void) {
    printf("\n-------- 播放历史 --------\n");
    printf("1. 查看播放历史\n");
    printf("2. 重播最近一首（出栈并重新入队）\n");
    printf("3. 清空播放历史\n");
    printf("0. 返回上级\n");
    printf("请选择：");
}

/* ================= 第八阶段：主程序整合 ================= */

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // Windows 控制台以 UTF-8 显示中文
#endif
    srand((unsigned int)time(NULL));  // 初始化随机数种子

    ListNode* songList = NULL;  // 歌曲列表（链表）
    Queue playQueue;            // 播放队列
    Stack playHistory;          // 播放历史
    initQueue(&playQueue);
    initStack(&playHistory);

    int choice;
    char name[MAX_NAME_LEN];
    Song song;
    ListNode* node;

    while (1) {
        printMainMenu();
        if (scanf("%d", &choice) != 1) {
            // 输入非法：清空缓冲区并重新提示
            while (getchar() != '\n');
            printf("输入无效，请输入数字！\n");
            continue;
        }
        while (getchar() != '\n');  // 吸收换行符，避免影响后续 fgets

        if (choice == 0) {
            printf("感谢使用，再见！\n");
            break;
        }

        switch (choice) {
        /* ---- 歌曲管理 ---- */
        case 1: {
            int sub;
            printSongMenu();
            if (scanf("%d", &sub) != 1) {
                while (getchar() != '\n');
                printf("输入无效！\n");
                break;
            }
            while (getchar() != '\n');

            switch (sub) {
            case 1:  // 添加歌曲
                song = inputSongInfo();
                addSongToList(&songList, song);
                break;
            case 2:  // 删除歌曲
                printf("请输入要删除的歌曲名称：");
                readLine(name, sizeof(name));
                if (deleteSongFromList(&songList, name)) {
                    printf("已从歌曲列表移除 \"%s\"。\n", name);
                }
                break;
            case 3:  // 修改歌曲
                printf("请输入要修改的歌曲名称：");
                readLine(name, sizeof(name));
                modifySongInList(songList, name);
                break;
            case 4:  // 查看所有歌曲
                displayAllSongs(songList);
                break;
            case 5:  // 按名称排序
                sortSongsByName(&songList);
                break;
            case 0:
                break;
            default:
                printf("无效选择！\n");
            }
            break;
        }

        /* ---- 播放队列 ---- */
        case 2: {
            int sub;
            printQueueMenu();
            if (scanf("%d", &sub) != 1) {
                while (getchar() != '\n');
                printf("输入无效！\n");
                break;
            }
            while (getchar() != '\n');

            switch (sub) {
            case 1:  // 从列表中选歌入队
                printf("请输入要加入队列的歌曲名称：");
                readLine(name, sizeof(name));
                node = findSongInList(songList, name);
                if (node != NULL) {
                    enqueue(&playQueue, node->song);
                } else {
                    printf("未找到歌曲 \"%s\"！\n", name);
                }
                break;
            case 2:  // 显示队列
                displayQueue(&playQueue);
                break;
            case 3:  // 播放下一首
                if (dequeue(&playQueue, &song)) {
                    printf("\n>>> 正在播放：%s - %s（《%s》）\n",
                           song.name, song.artist, song.album);
                    pushStack(&playHistory, song);  // 记录到播放历史
                }
                break;
            case 4:  // 清空队列
                clearQueue(&playQueue);
                printf("播放队列已清空！\n");
                break;
            case 0:
                break;
            default:
                printf("无效选择！\n");
            }
            break;
        }

        /* ---- 播放历史 ---- */
        case 3: {
            int sub;
            printHistoryMenu();
            if (scanf("%d", &sub) != 1) {
                while (getchar() != '\n');
                printf("输入无效！\n");
                break;
            }
            while (getchar() != '\n');

            switch (sub) {
            case 1:  // 查看历史
                displayStack(&playHistory);
                break;
            case 2:  // 重播最近一首
                if (popStack(&playHistory, &song)) {
                    enqueue(&playQueue, song);
                    printf("已将 \"%s\" 重新加入播放队列。\n", song.name);
                }
                break;
            case 3:  // 清空历史
                clearStack(&playHistory);
                printf("播放历史已清空！\n");
                break;
            case 0:
                break;
            default:
                printf("无效选择！\n");
            }
            break;
        }

        /* ---- 随机播放 ---- */
        case 4:
            node = randomSelectSong(songList);
            if (node != NULL) {
                printf("随机选中：%s - %s\n", node->song.name, node->song.artist);
                enqueue(&playQueue, node->song);
            }
            break;

        default:
            printf("无效选择，请重新输入！\n");
        }
    }

    /* 程序退出前释放所有动态内存 */
    freeList(&songList);
    clearQueue(&playQueue);
    clearStack(&playHistory);

    return 0;
}
