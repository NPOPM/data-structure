# 代码与提交规范

这个文件是本项目的"唯一口径"。以后新增结构体、写注释、提提交，都按这里来，
就不会再出现前后不一致。

## 1. 文件与编码

| 项目 | 规定 |
|---|---|
| 编码 | UTF-8 **带 BOM**（MSVC 不带 BOM 会按本地 ANSI 猜，中文会告警 C4819） |
| 换行 | 源码 LF（`.editorconfig` 已固定） |
| 缩进 | 一个 tab = 4 空格 |
| 行尾 | 不留空白字符，文件末尾留一个换行 |
| 组织 | 声明放 `include/<模块>/Xxx.hpp`，实现放同目录 `Xxx.inl`，`.inl` 只被自己的 `.hpp` 包含 |
| 目录 | `include/LinearList`、`include/Stack`、`include/Queue`，`main.cpp` 在 `src/` |

`include/` 已经加进工程的附加包含目录，所以 `#include "Stack/LinkedStack.hpp"` 就行。

关于中文输出：现在工程**没有**加 `/utf-8`，所以 MSVC 会把 UTF-8 源码里的窄字符串字面量转成
本地 ANSI（简体中文机器上是 GBK）再编进程序，控制台显示正常。如果以后给工程加 `/utf-8`，
字面量会变成 UTF-8 字节，中文输出会在 936 代码页的控制台里变成乱码——那时要在 `main()` 开头加：

```cpp
SetConsoleOutputCP(CP_UTF8);   // 需要 #include <windows.h>
```

## 2. 命名

- 类名 PascalCase，文件名与类名一致：`CircularQueue` → `CircularQueue.hpp` / `.inl`。
- 成员变量小写加尾下划线：`size_`、`front_`、`head_`。
- 内嵌结点类型统一叫 `Node`，放在 `private:` 里。
- 模板参数统一叫 `T`。
- 方法名用动词或形容词：`push`/`pop`/`front`/`back`/`empty`/`full`/`size`/`capacity`/`clear`/`at`/`find`/`insert`/`erase`/`print`。

## 3. 注释

### 3.1 三种注释各管一件事

```cpp
/*
	循环顺序队
*/
```
文件头：一行说明这是什么结构；带不带哨兵结点写在这里（`带头结点的链队`）。

```cpp
/**
 * @brief 入队，在 rear_ 之后接一个新结点，O(1)。
 * @param value 要入队的值。
 * @return true  入队成功。
 * @return false 入队失败（申请结点内存失败）。
 * @note ...
 */
```
头文件里给类和**每个公有成员**写文档注释。

```cpp
// 入队，在 rear_ 之后接一个新结点，O(1)。
template<typename T>
bool LinkedQueue<T>::push(const T& value) {
```
`.inl` 里每个函数上方一行 `//` 说明，内容与 hpp 的 `@brief` 一致。

### 3.2 文档注释的固定顺序

`@brief` → 详细说明段落 → `@tparam` → `@param` → `@return` → `@throws` → `@note`

- 成员注释块内**不写空的 ` *` 行**，一行挨一行。
- `@return` 有两种时，`true`/`false` 各起一行并对齐说明（`true  成功`）。
- 标注复杂度：真正值得说的才加，用 `O(1)` / `O(n)` 加在 `@brief` 句末。

### 3.3 术语表（务必按这个用）

| 统一用 | 不要用 |
|---|---|
| 结点 | 节点 |
| 队头、队尾 | 队首、队末 |
| 栈顶、栈底 | 栈首 |
| 头结点（哨兵结点） | 哑结点、哨兵头 |
| 元素个数 | 长度、大小、尺寸 |
| 入队、出队 | 入队列、压入队列 |
| 压栈、弹栈 | 入栈、出栈（口语可，注释里统一用压栈/弹栈） |
| 顺序表、单链表、双向链表、顺序栈、链栈、循环队列、链队、顺序串 | 顺序队列（本项目没有非循环的顺序队列） |

> 串（String 模块）的长度统一叫**串长**，不用"元素个数"；其余容器仍用"元素个数"。

### 3.4 异常信息格式

`类名::方法名: 原因`，全小写英文，例如：

```cpp
throw std::out_of_range("CircularQueue::front: empty queue");
throw std::out_of_range("DoubleLinkedList::at: index out of range");
```

## 4. 代码风格

### 4.1 纯布尔判断直接 return

```cpp
// 不要
bool empty() const {
	if (size_ == 0) {
		return true;
	}
	return false;
}

// 要
bool empty() const {
	return size_ == 0;
}
```

有前置条件（比如判满、判空）的才用早退：

```cpp
bool push(const T& value) {
	if (full()) {
		return false;
	}
	arr_[(front_ + size_) % capacity_] = value;
	size_++;
	return true;
}
```

### 4.2 重复逻辑只留一处

清空/释放结点的循环只在 `clear()` 里写一份，`operator=` 里直接调 `clear()`。
`LinkedQueue::operator=` 曾经把这段循环抄了一遍，结果 bug 改一处漏一处。

### 4.3 四个特殊成员函数

每个容器都显式提供：构造函数、析构函数、拷贝构造、拷贝赋值。
拷贝一律深拷贝；`operator=` 第一句做自赋值检查（`if (this == &other)`）；
指针容器最后一定要 `return *this;`。

### 4.4 循环与无符号

`size_t` 递减循环写成"从 size 数到 0"的形式：

```cpp
for (size_t i = size_; i > 0; i--) { use(arr_[i - 1]); }
```

不要写 `for (size_t i = size_ - 1; i >= 0; i--)`，`i >= 0` 恒真且会回绕。

## 5. 提交信息

采用 Conventional Commits：`<type>(<scope>): <subject>`

- **type**：`feat`（新功能）、`fix`（修 bug）、`refactor`（重构，不改行为）、
  `style`（格式/注释，不改逻辑）、`docs`（文档）、`test`（测试）、
  `build`（工程/构建）、`chore`（杂项）。
- **scope**（可选）：`LinearList`、`Stack`、`Queue`、`project`、`docs`。
- **subject**：中文，动词开头，不超过 50 字，结尾不写句号。
- 正文（可选）说明"为什么"，每行不超过 72 字；破坏性改动在脚注写 `BREAKING CHANGE:`。

示例：

```
feat(queue): 添加链队的实现
fix(queue): LinkedQueue 出队后未回退 rear_

clear() 之后 head_->next_ 仍指向已释放结点，
导致 print() 读到野指针；现在清空时一并置空。

Closes #3
```

历史提交（`添加项目文件。`、`增加了链栈的实现`）不用改，从下一个提交开始按这个格式。
模板已经放在 `.gitmessage`，启用一次即可：

```sh
git config commit.template .gitmessage
```

## 6. 两个区：核心库与练习区

本仓库分两部分，规范要求不同，动手前先确认自己在哪个区：

| | 核心库（`include/` + `src/`） | 练习区（`practice/`） |
| --- | --- | --- |
| 目的 | 自己实现数据结构，理解内部机制 | 用最省事的方式写算法，专注算法本身 |
| 能否用 STL | **不能**（容器、`std::sort`、`std::string` 都不用） | **随便用** |
| 文件形式 | `.hpp` 声明 + `.inl` 实现 | 单个 `.cpp`，实现和 `main` 在一起 |
| 构建 | VS 工程 `DataStructure.vcxproj`，产物在 `x64/` | 各自独立编译，不进 VS 工程，产物在 `bin/practice/` |
| 验证 | `src/main.cpp` 逐章打印 + 期望输出注释 | `main` 里 `assert` 或打印 + 期望输出注释 |
| scope | 模块名，如 `feat(queue): …` | `practice`，如 `feat(practice): …` |

练习区仍然遵守本规范的这些部分：文件编码（UTF-8 BOM + LF + tab）、注释风格、
术语表、提交信息格式。不遵守的只有"禁用 STL"和"声明/实现分离"两条。

每个练习的 `.cpp` 顶部写一段注释：算法做什么、复杂度、思路要点。

一次编译全部练习：

```bat
practice\build.bat
```
