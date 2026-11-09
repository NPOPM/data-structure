/*
	二叉树（二叉链表表示）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Queue/CircularQueue.hpp"
#include "Text/AtomText.hpp"

/**
 * @brief 二叉树（二叉链表表示）。
 *
 * 每个结点存"数据 + 左孩子指针 + 右孩子指针"，左右孩子是有区别的（这是二叉树
 * 和一般树的关键差异），所以空树、单结点、只有左孩子、只有右孩子是四种不同的
 * 形状。
 *
 * 建树用括号表示法（print(PrintMode::Structure) 的输出刚好能再喂回来）：
 *     "1(2(4,5),3)"      根 1，左孩子是 2（2 有孩子 4、5），右孩子是 3
 *     "1(2,)"            只有左孩子
 *     "1(,3)"            只有右孩子
 *     "()" 或 ""         空树
 *
 * 原子的写法由 T 决定，规则统一放在 Text/AtomText.hpp 里（和广义表共用）：
 *  - T = char        单引号，如 'a'（所以 char 树写成 "'a'('b','c')"）；
 *  - T = std::string 双引号，如 "a b"（可以含逗号、括号、空格）；
 *  - 算术类型        裸写，如 1、-2.5。
 * print 输出也按这套规则加引号，所以 print 的结果再喂回 build_from_structure 能得到同一棵树。
 *
 * 约定：
 *  - 空树：size() 为 0、height() 为 0、leaf_count() 为 0、width() 为 0；
 *  - 只有一个根结点：height() 为 1，它同时也是叶子；
 *  - width() 指"最宽那一层的结点数"，空树为 0；
 *  - 元素允许重复（这里只是二叉树，不保证任何有序性）；要按大小有序请用后面的
 *    二叉排序树。
 *
 * @tparam T 结点数据类型。要求可拷贝构造、可拷贝赋值（结点里按值存）、
 *           支持 operator<<（print 用）和 operator>>（从括号表示法解析原子用）。
 *           原子是一段不含括号、逗号和空白的文本，例如 int 的 12、char 的 a。
 */
template<typename T>
class BinaryTree {

private:

	/**
	 * @brief 二叉链表的一个结点。
	 */
	struct Node {
		T     data_;   // 数据
		Node* left_;   // 左孩子，没有则为 nullptr
		Node* right_;  // 右孩子，没有则为 nullptr

		/**
		 * @brief 构造一个叶子结点（左右孩子都是 nullptr）。
		 * @param data 结点数据。
		 */
		Node(const T& data) : data_(data), left_(nullptr), right_(nullptr) {
		}
	};

	Node* root_;  // 根结点，空树为 nullptr

	/**
	 * @brief 递归释放一棵子树（后序：先删孩子再删自己）。
	 * @param node 子树的根，可以为 nullptr。
	 * @note 不碰对象状态，所以是 static。
	 */
	static void destroy(Node* node);

	/**
	 * @brief 递归深拷贝一棵子树。
	 * @param node 子树的根，可以为 nullptr。
	 * @return Node* 新子树的根；输入为 nullptr 时返回 nullptr。
	 * @note 不碰对象状态，所以是 static。
	 */
	static Node* clone(const Node* node);

	/**
	 * @brief 递归统计一棵子树的结点总数。
	 * @param node 子树的根，可以为 nullptr。
	 * @return size_t 结点个数。
	 * @note 不碰对象状态，所以是 static。
	 */
	static size_t size_of(const Node* node);

	/**
	 * @brief 递归求一棵子树的高度。
	 * @param node 子树的根，可以为 nullptr。
	 * @return size_t 高度：空子树返回 0，叶子返回 1，其余为 1 + 较大的那个孩子。
	 * @note 不碰对象状态，所以是 static。
	 */
	static size_t height_of(const Node* node);

	/**
	 * @brief 递归统计一棵子树的叶子个数。
	 * @param node 子树的根，可以为 nullptr。
	 * @return size_t 叶子个数（左右孩子都为空的结点）。
	 * @note 不碰对象状态，所以是 static。
	 */
	static size_t leaves_of(const Node* node);

	/**
	 * @brief 递归统计每个深度上有多少个结点，用来算树宽。
	 * @param node 当前子树的根，可以为 nullptr。
	 * @param depth 当前结点所在的深度，根从 0 开始。
	 * @param counts 计数数组，长度至少为树高，调用前需要清零。
	 * @note 不碰对象状态，所以是 static。
	 */
	static void count_levels(const Node* node, size_t depth, size_t* counts);

	/**
	 * @brief 用括号表示法递归打印一棵子树。
	 * @param node 子树的根，可以为 nullptr（什么都不打印）。
	 * @note 格式：叶子只打印数据；有孩子时打印 "数据(左,右)"，缺哪边就把哪边留空，
	 *       例如 1(2,) 表示只有左孩子 2，1(,3) 表示只有右孩子 3。
	 * @note 不碰对象状态，所以是 static。
	 */
	static void print_structure(const Node* node);

	/**
	 * @brief 递归打印先序序列（根、左、右），元素之间用一个空格分隔。
	 * @param node 子树的根，可以为 nullptr。
	 * @param first 引用传的"是不是第一个元素"标志，用来决定要不要先打空格。
	 * @note 用 first 而不是"判断有没有孩子"，是为了让输出不带行尾多余的空格。
	 */
	static void print_preorder(const Node* node, bool& first);

	/**
	 * @brief 递归打印中序序列（左、根、右），元素之间用一个空格分隔。
	 * @param node 子树的根，可以为 nullptr。
	 * @param first 引用传的"是不是第一个元素"标志。
	 */
	static void print_inorder(const Node* node, bool& first);

	/**
	 * @brief 递归打印后序序列（左、右、根），元素之间用一个空格分隔。
	 * @param node 子树的根，可以为 nullptr。
	 * @param first 引用传的"是不是第一个元素"标志。
	 */
	static void print_postorder(const Node* node, bool& first);

	/**
	 * @brief 用队列做层序遍历并打印，元素之间用一个空格分隔。
	 * @param node 子树的根，可以为 nullptr（什么都不打印）。
	 * @note 这是五个打印函数里唯一不用递归的：用项目里的 CircularQueue 做 BFS，
	 *       队列容量取 size_of(node)，这是保证不会溢出的上界（树宽不够，原因见
	 *       width() 的注释）。
	 * @note 输出同样不带行尾多余空格。
	 * @note 不碰对象状态，所以是 static。
	 */
	static void print_levelorder(const Node* node);


	/**
	 * @brief 按括号表示法递归解析一个结点：原子 [ '(' [左] ',' [右] ')' ]。
	 * @param cursor 游标引用，进入时指向结点的第一个字符，返回时指向该结点之后。
	 * @return Node* 建好的子树根。
	 * @throws std::invalid_argument 原子为空、原子解析不了、缺右括号等语法错误。
	 * @note 原子交给 atom_text::parse、空白交给 atom_text::skip_blank，写法和
	 *       前面说的约定一致；解析失败时要把已建好的部分释放掉（try/catch），
	 *       不能漏内存。
	 */
	static Node* parse_node_structure(const char*& cursor);

public:

	/**
	 * @brief 打印方式。
	 */
	enum class PrintMode {
		Structure,   // 括号表示法，如 1(2(4,5),3)
		Preorder,    // 先序序列，如 1 2 4 5 3
		Inorder,     // 中序序列，如 4 2 5 1 3
		Postorder,   // 后序序列，如 4 5 2 3 1
		Levelorder   // 层序序列，如 1 2 3 4 5
	};

	/**
	 * @brief 构造一棵空树。
	 */
	BinaryTree();

	/**
	 * @brief 析构二叉树，递归释放所有结点。
	 */
	~BinaryTree();

	/**
	 * @brief 拷贝构造，深拷贝整棵树。
	 * @param other 要拷贝的二叉树。
	 */
	BinaryTree(const BinaryTree& other);

	/**
	 * @brief 拷贝赋值，深拷贝整棵树。
	 * @param other 要拷贝的二叉树。
	 * @return BinaryTree& 自身引用，支持链式赋值。
	 */
	BinaryTree& operator=(const BinaryTree& other);

	/**
	 * @brief 判断是否为空树，O(1)。
	 * @return true  空树。
	 * @return false 至少有一个结点。
	 */
	bool empty() const;

	/**
	 * @brief 求结点总数，O(n)。
	 * @return size_t 结点个数，空树为 0。
	 */
	size_t size() const;

	/**
	 * @brief 求树高，O(n)。
	 * @return size_t 空树为 0，只有根结点为 1。
	 */
	size_t height() const;

	/**
	 * @brief 求叶子个数，O(n)。
	 * @return size_t 左右孩子都为空的结点个数，空树为 0。
	 */
	size_t leaf_count() const;

	/**
	 * @brief 求树宽（最宽那一层的结点数），O(n)。
	 * @return size_t 最宽层的结点数，空树为 0。
	 * @note 注意树宽不能当作层序遍历的队列容量：BFS 过程里队列会同时装着"本层
	 *       剩下的结点"和"已经压进去的下一层结点"，瞬时长度可以超过任何单层宽度
	 *       （例如 1(2(4,5),3) 的树宽是 2，但队列峰值是 3）。所以 levelorder 的
	 *       队列容量取 size()，那是绝对不会溢出的上界。
	 */
	size_t width() const;

	/**
	 * @brief 清空整棵树（释放所有结点），O(n)。
	 */
	void clear();

	/**
	 * @brief 按指定方式打印，行尾带换行，O(n)。
	 * @param mode 打印方式，默认 Structure（打印结构）。
	 * @note Structure 输出形如 1(2(4,5),3)，空树输出 ()；四种遍历输出用单个空格
	 *       分隔的序列，行尾不带多余空格。所有模式最后都补一个换行。
	 */
	void print(PrintMode mode = PrintMode::Structure) const;

	/**
	 * @brief 按括号表示法建树，会先清空原来的树，O(n)。
	 * @param text 括号表示法文本，形如 "1(2(4,5),3)"；"" 或 "()" 表示空树。
	 * @return true  建树成功。
	 * @return false 建树失败（语法错误），此时树是空的。
	 * @note 语法：node := 原子 [ '(' [node] ',' [node] ')' ]。叶子只写原子；
	 *       缺哪个孩子就留空，例如 "1(2,)" 只有左孩子，"1(,3)" 只有右孩子。
	 * @note 和 print(PrintMode::Structure) 互为逆运算：
	 *       build_from_structure(打印出来的文本) 能还原同一棵树。
	 */
	bool build_from_structure(const char* text);
};

#include "BinaryTree.inl"
