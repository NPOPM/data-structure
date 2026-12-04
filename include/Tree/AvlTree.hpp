/*
	平衡二叉树（AVL 树）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "Queue/CircularQueue.hpp"
#include "Text/AtomText.hpp"

/**
 * @brief 平衡二叉树（AVL 树）：带平衡限制的二叉排序树，插入/删除后自动旋转保持平衡。
 *
 * 和 BinarySearchTree 一样满足"左子树 < 根 < 右子树"，所以中序遍历同样递增；
 * 区别在于每个结点额外记一个**平衡因子**：
 *
 *     balance(node) = 左子树高度 - 右子树高度
 *
 * AVL 树要求每个结点的平衡因子只能是 -1、0、1。一旦插入或删除让某个结点失衡
 * （变成 ±2），就用**旋转**把它调回来。四种失衡对应四种处理：
 *
 *     LL（左孩子的左边太高）：对结点做一次**右旋**
 *     RR（右孩子的右边太高）：对结点做一次**左旋**
 *     LR（左孩子的右边太高）：先对左孩子**左旋**，再对结点**右旋**
 *     RL（右孩子的左边太高）：先对右孩子**右旋**，再对结点**左旋**
 *
 * 为什么要费这个劲：普通二叉排序树在按递增/递减顺序插入时会退化成一条链，
 * 查找从 O(log n) 变成 O(n)；AVL 树靠平衡因子把高度限制在
 * **h <= 1.44 * log2(n + 2)**（结点数最少的 AVL 树长得像斐波那契树），
 * 于是 insert / erase / contains 的最坏复杂度都是 O(log n)。
 *
 * 约定（和 BinarySearchTree 完全一致，方便两边共用同一套测试）：
 *  - 接口名、语义一一对应：insert / erase / contains / min / max / successor /
 *    predecessor / clear / size / height / print / print_range / 四件套；
 *  - **不允许重复元素**：insert 一个已经存在的关键字返回 false，树不变；
 *  - 删除有两个孩子的结点时，用它的**中序后继**替换，再删掉后继结点；
 *  - height() 的定义：空树 0，单结点 1；但因为每个结点维护了自己的高度，
 *    这里求 height() 是 **O(1)**，而 BinarySearchTree::height() 是 O(n)。
 *
 * 复杂度（n = 结点数）：
 *  - insert / erase / contains 都是 O(log n)（最坏情况也能保证）；
 *  - min / max / successor / predecessor 都是 O(log n)；
 *  - print_range 是 O(log n + k)，k 是区间里元素的个数；
 *  - height() / size() / empty() 都是 O(1)。
 *
 * @tparam T 元素类型，要求支持 `<`（用 `<` 判断大小和相等：
 *         `a == b` 等价于 `!(a < b) && !(b < a)`，所以算术类型和 std::string 都可以）。
 */
template<typename T>
class AvlTree {

public:

	/**
	 * @brief 打印方式（和 BinarySearchTree 一致）。
	 */
	enum class PrintMode {
		Inorder,      // 中序：升序序列
		Preorder,     // 先序
		Structure,    // 括号表示法，形如 2(1,3)
		Levelorder    // 层序（需要队列）
	};

private:

	/**
	 * @brief 树结点：关键字 + 左右孩子 + **自身高度**（用来算平衡因子）。
	 */
	struct Node {
		T      data_;     // 关键字
		Node*  left_;     // 左孩子，可能为 nullptr
		Node*  right_;    // 右孩子，可能为 nullptr
		size_t height_;   // 以自己为根的子树高度：空子树 0，叶子 1

		/**
		 * @brief 构造一个叶子结点（高度为 1）。
		 * @param data 关键字。
		 */
		explicit Node(const T& data);
	};

	Node*  root_;   // 根结点，空树时为 nullptr
	size_t size_;   // 结点个数

	/**
	 * @brief 求一棵子树的高度。
	 * @param node 子树根，允许为 nullptr。
	 * @return size_t 空子树 0，否则就是 node->height_。
	 * @note 不递归：高度是每个结点自己记着的，所以是 O(1)。
	 */
	static size_t height_of(const Node* node);

	/**
	 * @brief 按两个孩子的高度重算并写回 node->height_。
	 * @param node 要更新的结点，不能为 nullptr。
	 * @note 旋转之后先更新下面的结点、再更新上面的结点，顺序不能反。
	 */
	static void update_height(Node* node);

	/**
	 * @brief 求平衡因子：左子树高度 - 右子树高度。
	 * @param node 结点，允许为 nullptr（空结点平衡因子记 0）。
	 * @return int 平衡因子，AVL 树里只有 -1、0、1 三种合法值，±2 表示失衡。
	 */
	static int balance_of(const Node* node);

	/**
	 * @brief 左旋：右孩子上位，原结点变成它的左孩子。
	 * @param node 失衡的子树根，不能为 nullptr，且必须有右孩子。
	 * @return Node* 旋转之后该子树的新根（原来的右孩子）。
	 * @note 用于 RR 和 RL 两种情况。
	 */
	static Node* rotate_left(Node* node);

	/**
	 * @brief 右旋：左孩子上位，原结点变成它的右孩子。
	 * @param node 失衡的子树根，不能为 nullptr，且必须有左孩子。
	 * @return Node* 旋转之后该子树的新根（原来的左孩子）。
	 * @note 用于 LL 和 LR 两种情况。
	 */
	static Node* rotate_right(Node* node);

	/**
	 * @brief 检查并修复一棵子树的平衡，必要时旋转。
	 * @param node 子树根，允许为 nullptr。
	 * @return Node* 修好之后该子树的新根。
	 * @note 只看 node 自己的平衡因子决定怎么转；它下面应当已经平衡（递归回溯保证）。
	 */
	static Node* rebalance(Node* node);

	/**
	 * @brief 递归释放一棵子树（后序：先删孩子再删自己）。
	 * @param node 子树根，允许为 nullptr。
	 */
	static void destroy(Node* node);

	/**
	 * @brief 深拷贝一棵子树（连同每个结点的高度）。
	 * @param node 源子树根，允许为 nullptr。
	 * @return Node* 新子树的根，空子树返回 nullptr。
	 */
	static Node* clone(const Node* node);

	/**
	 * @brief 找一棵子树里最小的结点。
	 * @param node 子树根，不能为 nullptr。
	 * @return Node* 最左下的结点。
	 * @note 只有非 const 版本，因为 erase 要用它拿中序后继。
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
	 */
	static const Node* max_node(const Node* node);

	/**
	 * @brief 递归插入 + 回溯再平衡。
	 * @param node 当前子树根，允许为 nullptr。
	 * @param value 要插入的关键字。
	 * @param inserted 输出参数：是否真的新建了结点（重复时为 false）。
	 * @return Node* 插入并平衡之后该子树的根。
	 * @note 回溯时先 update_height，再 rebalance；一次插入最多需要一次（单或双）旋转。
	 */
	static Node* insert_node(Node* node, const T& value, bool& inserted);

	/**
	 * @brief 递归删除 + 回溯再平衡。
	 * @param node 当前子树根，允许为 nullptr。
	 * @param value 要删除的关键字。
	 * @param erased 输出参数：是否真的删掉了（找不到时为 false）。
	 * @return Node* 删除并平衡之后该子树的根。
	 * @note 删除比插入麻烦：回溯路上**每一层都可能需要旋转**，所以 O(log n) 层都要检查。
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
	 * @brief 用括号表示法打印一棵子树，形如 2(1,3)，和 BinarySearchTree 一致。
	 * @param node 子树根，允许为 nullptr。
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
	AvlTree();

	/**
	 * @brief 析构树，递归释放所有结点。
	 */
	~AvlTree();

	/**
	 * @brief 拷贝构造，深拷贝另一棵树。
	 * @param other 要拷贝的树。
	 */
	AvlTree(const AvlTree& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一棵树。
	 * @param other 要拷贝的树。
	 * @return AvlTree& 自身引用，支持链式赋值。
	 */
	AvlTree& operator=(const AvlTree& other);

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
	 * @brief 求树高（空树 0，单结点 1），O(1)。
	 * @return size_t 树高。
	 * @note 每个结点都维护自己的高度，所以和 BinarySearchTree 不同，这里是 O(1)；
	 *       而且因为做了平衡，h 一定满足 h <= 1.44 * log2(n + 2)。
	 */
	size_t height() const;

	/**
	 * @brief 插入一个关键字，必要时旋转保持平衡。
	 * @param value 要插入的关键字。
	 * @return bool true 表示插入成功；false 表示树里已经有这个关键字（不允许重复）。
	 * @note 最坏 O(log n)。
	 */
	bool insert(const T& value);

	/**
	 * @brief 删除一个关键字，必要时旋转保持平衡。
	 * @param value 要删除的关键字。
	 * @return bool true 表示删除成功；false 表示树里没有这个关键字。
	 * @note 有两个孩子的结点用**中序后继**替换，再删掉后继结点；最坏 O(log n)。
	 */
	bool erase(const T& value);

	/**
	 * @brief 判断关键字是否存在。
	 * @param value 要查的关键字。
	 * @return bool 存在返回 true，最坏 O(log n)。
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
	 * @note 关键字用 Text/AtomText.hpp 的共享约定打印（算术类型裸写、char 带单引号、
	 *       std::string 带双引号），和 BinaryTree、BinarySearchTree 保持一致。
	 */
	void print(PrintMode mode = PrintMode::Inorder) const;

	/**
	 * @brief 打印闭区间 [low, high] 里的所有关键字（按升序），行尾带换行。
	 * @param low 区间下界（含）。
	 * @param high 区间上界（含）。
	 * @note 复杂度 O(log n + k)，k 是区间里元素的个数；low > high 时输出空行。
	 */
	void print_range(const T& low, const T& high) const;
};

#include "AvlTree.inl"
