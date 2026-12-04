/*
	二叉排序树（二叉查找树）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "Queue/CircularQueue.hpp"
#include "Text/AtomText.hpp"

/**
 * @brief 二叉排序树（binary search tree，也叫二叉查找树），支持插入、删除、查找。
 *
 * 每个结点满足：**左子树所有关键字 < 根 < 右子树所有关键字**。于是：
 *  - 中序遍历得到的序列一定**递增**（这是最好的自检测试）；
 *  - 查找可以像折半查找一样每层丢掉一半：平均 O(log n)；
 *  - 最小值是"一直往左走到底"，最大值是"一直往右走到底"。
 *
 * @warning 这棵树**不做任何平衡**。如果按递增/递减顺序插入 n 个数据，它会退化成
 *          一条 n 层的链：查找变成 O(n)，递归的插入/删除/打印在 n 很大时会**爆栈**。
 *          这不是 bug，而是二叉排序树的固有缺陷——后面的平衡二叉树（AVL、红黑树）
 *          就是为了解决它。
 *
 * 约定：
 *  - **不允许重复元素**：insert 一个已经存在的关键字返回 false，树不变；
 *  - 删除有两个孩子的结点时，用它的**中序后继**（右子树的最小结点）替换它的值，
 *    再把那个后继结点删掉；
 *  - height() 的定义和 BinaryTree 一致：空树 0，单结点 1。
 *
 * 复杂度（n = 结点数，h = 树高）：
 *  - insert / erase / contains 都是 O(h)：平衡时 O(log n)，最坏 O(n)；
 *  - min / max / successor / predecessor 都是 O(h)；
 *  - print_range 是 O(h + k)，k 是区间里元素的个数（靠剪枝达到）；
 *  - size() / empty() 是 O(1)；height() 是 O(n)。
 *
 * @tparam T 元素类型，要求支持 `<`（用 `<` 判断大小和相等：
 *         `a == b` 等价于 `!(a < b) && !(b < a)`，所以算术类型和 std::string 都可以）。
 */
template<typename T>
class BinarySearchTree {

public:

	/**
	 * @brief 打印方式。
	 */
	enum class PrintMode {
		Inorder,      // 中序：升序序列
		Preorder,     // 先序
		Structure,    // 括号表示法，形如 2(1,3)
		Levelorder    // 层序（需要队列）
	};

private:

	/**
	 * @brief 树结点：一个关键字 + 左右孩子。
	 */
	struct Node {
		T     data_;   // 关键字
		Node* left_;   // 左孩子，可能为 nullptr
		Node* right_;  // 右孩子，可能为 nullptr

		/**
		 * @brief 构造一个叶子结点。
		 * @param data 关键字。
		 */
		explicit Node(const T& data);
	};

	Node*  root_;   // 根结点，空树时为 nullptr
	size_t size_;   // 结点个数

	/**
	 * @brief 递归释放一棵子树（后序：先删孩子再删自己）。
	 * @param node 子树根，允许为 nullptr。
	 */
	static void destroy(Node* node);

	/**
	 * @brief 深拷贝一棵子树。
	 * @param node 源子树根，允许为 nullptr。
	 * @return Node* 新子树的根，空子树返回 nullptr。
	 */
	static Node* clone(const Node* node);

	/**
	 * @brief 递归求一棵子树的高度。
	 * @param node 子树根，允许为 nullptr。
	 * @return size_t 空子树 0，叶子 1。
	 */
	static size_t height_of(const Node* node);

	/**
	 * @brief 找一棵子树里最小的结点。
	 * @param node 子树根，不能为 nullptr。
	 * @return Node* 最左下的结点。
	 * @note 只有非 const 版本，因为 erase 要用它拿到"右子树的最小结点"（中序后继），
	 *       把被删结点的值换掉之后再把那个后继结点删掉。
	 */
	static Node* min_node(Node* node);

	/**
	 * @brief 找一棵子树里最小的结点（const 版本）。
	 * @param node 子树根，不能为 nullptr。
	 * @return const Node* 最左下的结点。
	 */
	static const Node* min_node(const Node* node);

	/**
	 * @brief 找一棵子树里最大的结点。
	 * @param node 子树根，不能为 nullptr。
	 * @return const Node* 最右下的结点。
	 * @note 只有 const 版本：max() 用它；erase 固定用中序后继（右子树的最小结点），
	 *       不需要前驱，所以非 const 的版本用不上，不提供。
	 */
	static const Node* max_node(const Node* node);

	/**
	 * @brief 递归插入。返回插入之后该子树的根（可能因为新建结点而变化）。
	 * @param node 当前子树根，允许为 nullptr。
	 * @param value 要插入的关键字。
	 * @param inserted 输出参数：是否真的新建了结点（重复时为 false）。
	 * @return Node* 插入之后的子树根。
	 */
	static Node* insert_node(Node* node, const T& value, bool& inserted);

	/**
	 * @brief 递归删除。返回删除之后该子树的根。
	 * @param node 当前子树根，允许为 nullptr。
	 * @param value 要删除的关键字。
	 * @param erased 输出参数：是否真的删掉了（找不到时为 false）。
	 * @return Node* 删除之后的子树根。
	 */
	static Node* erase_node(Node* node, const T& value, bool& erased);

	/**
	 * @brief 打印一个关键字，控制空格。
	 * @param value 要打印的关键字。
	 * @param first 是否还没有打印过元素，函数返回时置为 false。
	 * @note 值本身交给 atom_text::print（char / std::string 会带引号并转义）。
	 */
	static void print_value(const T& value, bool& first);

	/**
	 * @brief 中序打印一棵子树（升序）。
	 * @param node 子树根，允许为 nullptr。
	 * @param first 是否还没有打印过元素。
	 */
	static void print_inorder(const Node* node, bool& first);

	/**
	 * @brief 先序打印一棵子树。
	 * @param node 子树根，允许为 nullptr。
	 * @param first 是否还没有打印过元素。
	 */
	static void print_preorder(const Node* node, bool& first);

	/**
	 * @brief 用括号表示法打印一棵子树，形如 2(1,3)。
	 * @param node 子树根，允许为 nullptr。
	 * @note 只有一个孩子时另一边留空：`2(1,)`、`2(,3)`；叶子只写关键字。
	 */
	static void print_structure(const Node* node);

	/**
	 * @brief 层序打印一棵子树（需要队列，容量取结点个数）。
	 * @param node 子树根，允许为 nullptr。
	 * @param count 这棵子树的结点个数，用来给队列定容量。
	 */
	static void print_levelorder(const Node* node, size_t count);

	/**
	 * @brief 中序打印区间 [low, high] 里的所有关键字，靠剪枝跳过不需要的子树。
	 * @param node 子树根，允许为 nullptr。
	 * @param low 区间下界（含）。
	 * @param high 区间上界（含）。
	 * @param first 是否还没有打印过元素。
	 */
	static void print_range_of(const Node* node, const T& low, const T& high, bool& first);

public:

	/**
	 * @brief 构造一棵空树。
	 */
	BinarySearchTree();

	/**
	 * @brief 析构树，递归释放所有结点。
	 */
	~BinarySearchTree();

	/**
	 * @brief 拷贝构造，深拷贝另一棵树。
	 * @param other 要拷贝的树。
	 */
	BinarySearchTree(const BinarySearchTree& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一棵树。
	 * @param other 要拷贝的树。
	 * @return BinarySearchTree& 自身引用，支持链式赋值。
	 */
	BinarySearchTree& operator=(const BinarySearchTree& other);

	/**
	 * @brief 判断是否为空树。
	 * @return bool 空树返回 true，O(1)。
	 */
	bool empty() const;

	/**
	 * @brief 获取结点个数。
	 * @return size_t 结点个数，O(1)。
	 */
	size_t size() const;

	/**
	 * @brief 求树高（空树 0，单结点 1），O(n)。
	 * @return size_t 树高。
	 * @note 这棵树不做平衡，最坏情况下高度等于结点个数。
	 */
	size_t height() const;

	/**
	 * @brief 插入一个关键字。
	 * @param value 要插入的关键字。
	 * @return bool true 表示插入成功；false 表示树里已经有这个关键字（不允许重复）。
	 * @note 复杂度 O(h)。
	 */
	bool insert(const T& value);

	/**
	 * @brief 删除一个关键字。
	 * @param value 要删除的关键字。
	 * @return bool true 表示删除成功；false 表示树里没有这个关键字。
	 * @note 有两个孩子的结点用**中序后继**替换它的值，再删掉后继结点，O(h)。
	 */
	bool erase(const T& value);

	/**
	 * @brief 判断关键字是否存在。
	 * @param value 要查的关键字。
	 * @return bool 存在返回 true，O(h)。
	 */
	bool contains(const T& value) const;

	/**
	 * @brief 取最小值。
	 * @param out 输出参数，写入最小关键字。
	 * @return bool true 表示成功；false 表示空树（此时 out 不被修改）。
	 */
	bool min(T& out) const;

	/**
	 * @brief 取最大值。
	 * @param out 输出参数，写入最大关键字。
	 * @return bool true 表示成功；false 表示空树（此时 out 不被修改）。
	 */
	bool max(T& out) const;

	/**
	 * @brief 求"比 value 大的最小关键字"（中序后继）。
	 * @param value 参照关键字，不要求它一定在树里。
	 * @param out 输出参数，写入结果。
	 * @return bool true 表示存在；false 表示树里没有比 value 更大的关键字。
	 */
	bool successor(const T& value, T& out) const;

	/**
	 * @brief 求"比 value 小的最大关键字"（中序前驱）。
	 * @param value 参照关键字，不要求它一定在树里。
	 * @param out 输出参数，写入结果。
	 * @return bool true 表示存在；false 表示树里没有比 value 更小的关键字。
	 */
	bool predecessor(const T& value, T& out) const;

	/**
	 * @brief 清空整棵树。
	 */
	void clear();

	/**
	 * @brief 按指定方式打印，行尾带换行。
	 * @param mode 打印方式，默认中序（升序）。
	 * @note 空树的 Structure 输出 `()`，其它方式输出一个空行。
	 * @note 关键字用 Text/AtomText.hpp 的共享约定打印：算术类型裸写（42），char 带单引号
	 *       （'a'），std::string 带双引号（"a b"）。这样即使键里含空格、逗号、括号，
	 *       输出也不会产生歧义，和 BinaryTree 的输出风格保持一致。
	 */
	void print(PrintMode mode = PrintMode::Inorder) const;

	/**
	 * @brief 打印闭区间 [low, high] 里的所有关键字（按升序），行尾带换行。
	 * @param low 区间下界（含）。
	 * @param high 区间上界（含）。
	 * @note 复杂度 O(h + k)：走到下界之后才开始输出，遇到比 high 大的子树直接剪掉，
	 *       所以不会把整棵树扫一遍——这是二叉排序树相对"遍历一遍再挑"的优势。
	 * @note low > high 时输出空行。
	 */
	void print_range(const T& low, const T& high) const;
};

#include "BinarySearchTree.inl"
