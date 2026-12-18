# 音乐播放器（C 版本）—— 歌曲管理功能

依据飞书文档《C版本-音乐播放器实现步骤》实现的简易菜单驱动音乐播放器。

> 远端仓库：https://atomgit.com/xiao921924/music-player （仓库显示名：音乐播放器）

## 使用的数据结构

| 数据结构 | 用途 | 特性 |
| --- | --- | --- |
| 链表 (ListNode) | 歌曲列表的增删改查、排序 | 动态内存分配，尾插法 |
| 队列 (Queue) | 播放队列 | 先进先出 FIFO，从队尾入队、队头出队 |
| 栈 (Stack) | 播放历史 | 后进先出 LIFO，播放过的歌曲压栈，可重播最近一首 |

## 功能清单

- 歌曲管理：添加、按名称删除、修改、显示全部、按名称排序（冒泡排序）
- 播放队列：将列表歌曲入队、显示队列、播放下一首（出队并写入历史）、清空队列
- 播放历史：查看历史、重播最近一首（出栈并重新入队）、清空历史
- 随机播放：从列表中随机选歌加入播放队列
- 程序退出时释放全部动态内存

## 编译与运行

使用 gcc：

```bash
gcc -Wall -Wextra -o music_player music_player.c
./music_player          # Linux / macOS
music_player.exe        # Windows
```

## 代码结构（对应文档阶段）

1. 第一阶段：头文件与常量定义
2. 第二阶段：Song / ListNode / QueueNode / Queue / StackNode / Stack 结构体
3. 第三阶段：链表操作（createListNode、addSongToList、findSongInList、deleteSongFromList、displayAllSongs、modifySongInList、sortSongsByName、freeList）
4. 第四阶段：队列操作（initQueue、enqueue、dequeue、displayQueue、clearQueue）
5. 第五阶段：栈操作（initStack、pushStack、popStack、displayStack、clearStack）
6. 第六阶段：辅助功能（inputSongInfo、getListLength、randomSelectSong）
7. 第七阶段：菜单系统（printMainMenu 及三个子菜单）
8. 第八阶段：main 主程序整合
9. 第九阶段：测试与调试（见 `test_cases.txt`）

## 开发规范

- 结构体/类型名使用大驼峰（如 `Song`、`ListNode`），函数名使用小驼峰（如 `addSongToList`）。
- 所有 `malloc` 后检查返回值是否为 `NULL`。
- 删除/出队/出栈节点后及时 `free`，避免内存泄漏。
- 对边界场景做判断：空链表、空队列、空栈、删除头节点、队列变空后同步 rear。
