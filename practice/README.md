# practice —— 算法练习区

这个目录和 `include/` 里的核心库是**两套不同的东西**，先说清边界。

## 定位对比

| | 核心库（`include/` + `src/`） | 练习区（`practice/`） |
| --- | --- | --- |
| 目的 | 自己实现数据结构，理解内部机制 | 用最省事的方式写算法，专注算法本身 |
| 能否用 STL | **不能**（`std::vector`、`std::stack`、`std::sort` 都不行） | **随便用**（`vector`、`priority_queue`、`string`、`sort`、`map`…） |
| 文件形式 | `.hpp` 声明 + `.inl` 实现，接口和实现分离 | 单个 `.cpp`，实现和 `main` 写在一起 |
| 构建方式 | VS 工程 `DataStructure.vcxproj`，产物在 `x64/` | 各自独立编译，**不进 VS 工程**，产物在 `bin/practice/` |
| 验证方式 | `src/main.cpp` 逐章打印 + 行尾期望输出注释 | 在 `main` 里 `assert` 或打印 + 期望输出注释 |

一句话：**核心库练"怎么造轮子"，练习区练"用轮子解决问题"。**

## 为什么放同一个仓库

- 主题相关，都在这一门课的范围里；
- 练习区的算法以后可以"升级"成核心库的实现——比如把 `std::priority_queue` 换成自己写的堆，那时把文件搬进 `include/` 就行；
- 反过来，练习区也在检验核心库的接口够不够用。

## 文件约定

- 每个练习一个 `.cpp`，自带 `int main()`；
- 文件顶部一段注释：算法做什么、复杂度、思路要点；
- 允许 `std::` 开头的一切，允许 `assert`，允许 `printf`；
- 编码仍是 UTF-8 BOM + LF + tab（`.editorconfig` 已配好）；
- 提交信息用 `feat(practice): 添加哈夫曼编码练习` 这种形式。

## 编译方式

每个练习独立编译（多个 `main` 不能塞进同一个工程）：

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I include practice/huffman.cpp -o bin/practice/huffman.exe
bin\practice\huffman.exe
```

一次编译全部练习（Windows 批处理）：

```bat
practice\build.bat
```

跑某个练习并让窗口停住（跑完会 `pause`，不会"秒关"）：

```powershell
practice\run.bat search_compare     # 指定名字
practice\run.bat                    # 不带参数：列出可用的，再问你要跑哪个
```

> 双击 `bin\practice\xxx.exe` 时窗口"秒没"是正常的：系统给它临时开了一个控制台，
> 程序一结束窗口就关。想留住输出就用 `run.bat`，或者在已有的终端里运行，
> 或者 `xxx.exe > out.txt` 重定向到文件。

`bin/` 已经写进 `.gitignore`，编译产物不会进仓库。

> `build.bat` 里的提示信息是英文的，因为 cmd.exe 按 OEM 代码页（中文 Windows 是
> GBK）解码批处理，写成 UTF-8 中文会变乱码、甚至破坏解析。这个文件里只放 ASCII。

### 中文输出乱码怎么办

g++ 把字符串字面量编成 **UTF-8**（`-fexec-charset` 默认值），而中文 Windows 的
控制台默认代码页是 **936（GBK）**，于是程序输出的 UTF-8 字节被当 GBK 解释，中文
就变成乱码（MSVC 编的程序不会，因为它按系统 ANSI 代码页 GBK 编字符串）。

三种解决办法，任选一个：

```powershell
# ① 先切当前窗口的代码页（只对当前窗口有效，新开窗口要重来）
chcp 65001
bin\practice\search_compare.exe

# ② 编译时让字符串输出成 GBK（源文件仍是 UTF-8，exe 里是 GBK）
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I include -finput-charset=UTF-8 -fexec-charset=GBK practice\search_compare.cpp -o bin\practice\search_compare.exe

# ③ 在程序里 main 开头切代码页（需要 #include <windows.h>，仅 Windows）
SetConsoleOutputCP(CP_UTF8);
```

## 已经有的练习

| 文件 | 内容 |
| --- | --- |
| `union_find.cpp` | 并查集：路径压缩 + 按大小合并；随机对拍 DFS 数连通块 |
| `huffman.cpp` | 哈夫曼树与编码：小根堆贪心建树、两种 WPL 互验、编码解码往返 |
| `tree_from_traversal.cpp` | 由"先序+中序""后序+中序"序列还原二叉树，输出括号表示法交给 core lib 验证 |
| `search_compare.cpp` | 查找性能对比：顺序/折半/分块查找的比较次数，BST/AVL/红黑树的树高与耗时，拉链法与三种开放定址的哈希表耗时 |
| `sort_compare.cpp` | 排序性能对比：九个排序算法在随机/已排序/逆序/全相等四种输入上的耗时（n=1000/10000），带 `std::sort` 参照 |
