# DataStructure

数据结构课程的手写实现（C++17）。

核心库 `include/` 里的每个数据结构都自己写：**不用 STL 容器 / 算法**，声明（`.hpp`）和
实现（`.inl`）分离；`src/main.cpp` 一次演完所有模块，`practice/` 里是允许用 STL 的练习程序。

## 目录结构

| 路径 | 说明 |
| --- | --- |
| `include/` | 核心库，按章节分子目录（详见下面的"内容"） |
| `src/main.cpp` | 演示程序：一次运行打印各模块的输出（共约 260 行） |
| `practice/` | 算法练习区：允许 STL、独立编译，说明见 [practice/README.md](practice/README.md) |
| `docs/CONVENTIONS.md` | 代码与提交规范（文件编码、命名、注释、异常信息格式） |
| `DataStructure.vcxproj` | Visual Studio 工程（含 `main.cpp`，练习文件不参与） |

## 内容

### 线性表

| 文件 | 结构 | 要点 |
| --- | --- | --- |
| `LinearList/SequentialList.hpp` | 顺序表 | 动态数组（定容），`at`/`[]`/`find`/`insert`/`erase` |
| `LinearList/SingleLinkedList.hpp` | 单向链表 | `push_front`/`push_back`/`insert`/`erase`/`at`/`find` |
| `LinearList/DoubleLinkedList.hpp` | 双向链表 | 带头结点、非循环，头尾操作 O(1) |

### 栈与队列

| 文件 | 结构 |
| --- | --- |
| `Stack/SequentialStack.hpp` | 顺序栈（定容数组） |
| `Stack/LinkedStack.hpp` | 链栈（带头结点） |
| `Queue/CircularQueue.hpp` | 循环队列（容量全部可用，不浪费一格） |
| `Queue/LinkedQueue.hpp` | 链队（带头结点，队头/队尾 O(1)） |

### 串、数组与广义表

| 文件 | 结构 | 要点 |
| --- | --- | --- |
| `String/SequentialString.hpp` | 顺序串 | 定长紧缩格式，`find` 支持 `Strategy::Automatic` / `Naive` / `Kmp` |
| `Array/SparseMatrix.hpp` | 稀疏矩阵 | 三元组顺序表（按行优先），转置支持 `Strategy::Automatic` / `Naive` / `Fast` / `Sort` |
| `GeneralizedList/GeneralizedList.hpp` | 广义表 | 头尾链表表示法，从文本构造，`length` / `depth` / `atom_count` / `print` |

### 树

| 文件 | 结构 | 要点 |
| --- | --- | --- |
| `Tree/BinaryTree.hpp` | 二叉树 | 二叉链表；`build_from_structure`、四种遍历、`height` |
| `Tree/BinarySearchTree.hpp` | 二叉排序树 | 插入/删除/查找、前驱后继、区间打印；不做平衡，递增插入会退化成链 |
| `Tree/AvlTree.hpp` | 平衡二叉树 | 每个结点带高度，四种旋转保持平衡；`height()` 是 O(1) |
| `Tree/RedBlackTree.hpp` | 红黑树 | 结点带 `parent_` 和颜色；插入三种情况、删除双黑四种情况 |

### 图

| 文件 | 存储 | 算法 |
| --- | --- | --- |
| `Graph/AdjacencyMatrix.hpp` | 邻接矩阵（一维数组按行优先） | `dfs` `bfs` `prim` `dijkstra` `floyd` `topological_sort` |
| `Graph/AdjacencyList.hpp` | 邻接表（头插法，遍历是插入逆序） | `dfs` `bfs` `topological_sort` `kruskal` `critical_path`（AOE 关键路径） |

### 查找

| 文件 | 结构 | 要点 |
| --- | --- | --- |
| `Search/ChainedHashTable.hpp` | 哈希表（拉链法） | 桶数向上取质数；装填因子可大于 1；不支持重复 |
| `Search/OpenAddressingTable.hpp` | 哈希表（开放定址法） | `Probing::Linear` / `Quadratic` / `DoubleHashing`，构造时定死；墓碑删除；表长取被 4 除余 3 的质数；装填因子 0.75 上限；`rehash` 扩容 |

### 排序

文件 `Sort/Sort.hpp`，九个函数都作用于一维数组 `T* data, size_t n`：

`insert_sort`、`binary_insert_sort`、`shell_sort`、`bubble_sort`、`quick_sort`、
`select_sort`、`heap_sort`、`merge_sort`、`radix_sort`（非负整型）。

文件顶部有复杂度与稳定性一览；`sort_compare.cpp` 里有实测对比。

### 其他

| 文件 | 内容 |
| --- | --- |
| `Set/UnionFind.hpp` | 并查集：路径压缩 + 按大小合并 |
| `Text/AtomText.hpp` | 元素值的文本约定，广义表和树类共用 |

## 构建与运行

### Visual Studio（核心库 + main）

打开 `DataStructure.sln`，配置选 `Debug|x64`，生成后运行 `x64\Debug\DataStructure.exe`。

命令行：

```powershell
MSBuild DataStructure.vcxproj /p:Configuration=Debug /p:Platform=x64
```

### g++（MinGW）

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I include -finput-charset=UTF-8 src/main.cpp -o bin/main.exe
```

> g++ 把字符串字面量编成 UTF-8，中文 Windows 控制台默认是 936（GBK），输出中文会乱码：
> 运行前 `chcp 65001`，或编译时加 `-fexec-charset=GBK`。详见 `practice/README.md`。

### 练习区

```powershell
practice\build.bat                 # 编译全部 practice/*.cpp 到 bin/practice/
practice\run.bat search_compare    # 运行某个练习（跑完会 pause，窗口不关）
```

五个练习：`union_find`、`huffman`、`tree_from_traversal`、`search_compare`（查找性能对比）、
`sort_compare`（排序性能对比）。

## 规范与约定

见 [docs/CONVENTIONS.md](docs/CONVENTIONS.md)。最核心的几条：

- 核心库**不用 STL 容器 / 算法**；文件格式是 UTF-8 带 BOM、LF 换行、tab 缩进；
- 声明放 `.hpp`，实现放同目录 `.inl`，`.inl` 只被自己的 `.hpp` 包含；
- 设计上的两个约定：预期失败用 `bool` 返回（`insert` 重复返回 `false`），
  **误用**用 `std::invalid_argument` / `std::out_of_range` 抛异常；
- 文档注释用 `@brief` / `@param` / `@return` / `@throws` / `@note`。

## 说明

- **外部排序未实现**（多路归并、败者树、置换-选择等属于磁盘 I/O，不在本仓库范围）；
- **B 树 / B+ 树未实现**；
- 所有实现都配了测试（随机对拍 `std::set` / `std::sort`、不变量检查、内存配平），
  测试程序是临时的，没有入库。
