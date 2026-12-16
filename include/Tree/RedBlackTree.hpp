/*
	红黑树
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "Queue/CircularQueue.hpp"
#include "Text/AtomText.hpp"

/**
 * @brief 红黑树（red-black tree）：带颜色约束的二叉排序树，插入/删除后用旋转和重新着色保持"黑高"平衡。
 *
 * 和 BinarySearchTree、AvlTree 一样满足"左子树 < 根 < 右子树"，中序遍历同样递增；
 * 区别在于每个结点多一个**颜色**，并且必须同时满足下面五条性质：
 *
 *  1. 每个结点要么是红色，要么是黑色；
 *  2. **根结点是黑色**；
 *  3. 每个叶子（这里的 nullptr）都视为**黑色**；
 *  4. **红色结点的两个子结点都是黑色**（换句话说：不能有连续两个红结点）；
 *  5. 从任一结点出发，到它所有后代叶子的路径上**黑结点个数相同**（这个数叫黑高）。
 *
 * 第 4、5 条合起来保证：**最长路径最多是最短路径的两倍**，于是树高
 * **h <= 2 * log2(n + 1)**，insert / erase / contains 的最坏复杂度都是 O(log n)。
 *
 * ## 和 AVL 的区别（为什么两个都要学）
 *
 * | | AVL 树 | 红黑树 |
 * |---|---|---|
 * | 平衡的严格程度 | 每个结点左右子树高度差 <= 1 | 只约束黑高，长路径 <= 2 * 短路径 |
 * | 树高上界 | h <= 1.44 * log2(n + 2) | h <= 2 * log2(n + 1)（更松，树略高） |
 * | 插入后的修复代价 | 最多 1 次（单或双）旋转 | 最多 2 次旋转 + 若干次重新着色 |
 * | 删除后的修复代价 | 回溯路上**每层**都可能旋转 | **最多 3 次旋转** + 若干次重新着色 |
 * | 需不需要父指针 | 不需要 | **需要**（删除修复要访问兄弟、祖父） |
 *
 * AVL 查找更快一点、但增删的旋转次数多；红黑树增删的**旋转次数是常数**（这是它比 AVL
 * 更适合"频繁插入删除"场景的原因，STL 的 map / set 就是用红黑树实现的）。
 *
 * ## 插入和删除怎么修
 *
 * 插入：新结点先染成**红色**（这样不会破坏第 5 条黑高），只可能破坏第 4 条
 * （父结点也是红的），于是按"叔叔结点的颜色"分三种情况处理：
 *
 *   - 叔叔是红：父和叔叔都染黑、祖父染红，问题上移到祖父，继续往上修；
 *   - 叔叔是黑且"拐了一下"（LR / RL）：先在父结点上旋转，把情况掰成下面的"一条线"；
 *   - 叔叔是黑且"一条线"（LL / RR）：父染黑、祖父染红，在祖父上旋转，修复结束。
 *
 * 删除：先按二叉排序树的方式删除，如果删掉的是**黑结点**，那条路径的黑高会少 1，
 * 于是被顶上来替位的结点就"缺一层黑"（俗称**双黑**），要按兄弟结点的情况分四种处理：
 *
 *   - 兄弟是红：父染红、兄弟染黑，在父上旋转，转成"兄弟是黑"的情况；
 *   - 兄弟是黑且它的两个孩子都是黑：兄弟染红，双黑上移到父结点，继续往上修；
 *   - 兄弟是黑且"远侄子"是红：兄弟染成父的颜色、父染黑、远侄子染黑，在父上旋转，结束；
 *   - 兄弟是黑且"近侄子"是红（远侄子黑）：在兄弟上旋转，掰成上一种情况。
 *
 * 约定（和 BinarySearchTree、AvlTree 保持一致，方便三个类共用同一套测试）：
 *  - 接口名、语义一一对应；
 *  - **不允许重复元素**：insert 一个已经存在的关键字返回 false，树不变；
 *  - 删除有两个孩子的结点时，用它的**中序后继**替换，再删掉后继结点；
 *  - 根永远是黑色，叶子（nullptr）视为黑色。
 *
 * 复杂度（n = 结点数）：
 *  - insert / erase / contains 都是 O(log n)（最坏情况也能保证）；
 *  - min / max / successor / predecessor 都是 O(log n)；
 *  - **height() 是 O(n)**：红黑树不维护高度字段（这点和 AvlTree 不同），
 *    调用时递归算一遍；但因为有黑高约束，算出来的值一定 <= 2 * log2(n + 1)；
 *  - print_range 是 O(log n + k)，k 是区间里元素的个数。
 *
 * @tparam T 元素类型，要求支持 `<`（用 `<` 判断大小和相等：
 *         `a == b` 等价于 `!(a < b) && !(b < a)`，所以算术类型和 std::string 都可以）。
 */
template<typename T>
class RedBlackTree {

public:

	/**
	 * @brief 打印方式（前四种和 BinarySearchTree、AvlTree 完全一致）。
	 */
	enum class PrintMode {
		Inorder,      // 中序：升序序列
		Preorder,     // 先序
		Structure,    // 括号表示法，形如 2(1,3)，格式和另外两个树类相同
		Levelorder,   // 层序（需要队列）
		Colored       // 括号表示法 + 每个结点后面标颜色，形如 2B(1R,3R)
	};

private:

	/**
	 * @brief 结点颜色。
	 */
	enum class Color {
		Red,      // 红：它的两个孩子必须都是黑
		Black     // 黑：不计颜色限制
	};

	/**
	 * @brief 树结点：关键字 + 两个孩子 + **父结点** + 颜色。
	 * @note 红黑树必须有父指针：删除修复要访问兄弟、祖父、远侄子/近侄子，
	 *       而这些关系从"当前结点"出发只能靠 parent_ 找到（AVL 树不需要）。
	 */
	struct Node {
		T      data_;     // 关键字
		Node*  left_;     // 左孩子，可能为 nullptr（视为黑叶子）
		Node*  right_;    // 右孩子，可能为 nullptr（视为黑叶子）
		Node*  parent_;   // 父结点，根结点为 nullptr
		Color  color_;    // 颜色

		/**
		 * @brief 构造一个叶子结点（默认红色，交给 insert 之后的修复处理）。
		 * @param data 关键字。
		 * @param parent 父结点。
		 */
		Node(const T& data, Node* parent);
	};

	Node*  root_;   // 根结点，空树时为 nullptr
	size_t size_;   // 结点个数

	/**
	 * @brief 判断一个结点是不是红色。
	 * @param node 结点，允许为 nullptr。
	 * @return bool 红色返回 true；**nullptr 返回 false**（叶子视为黑色）。
	 * @note 这个"nullptr 算黑色"的约定能让后面所有颜色的判断都不用单独判空。
	 */
	static bool is_red(const Node* node);

	/**
	 * @brief 左旋：右孩子上位，原结点变成它的左孩子。
	 * @param node 要旋转的子树根，不能为 nullptr，且必须有右孩子。
	 * @note 和 AVL 的旋转形状相同，但这里**还要维护 parent_ 指针**（三个方向）：
	 *       新根接到祖父上、原结点认新根作父、被搬走的子树认原结点作父。
	 */
	void rotate_left(Node* node);

	/**
	 * @brief 右旋：左孩子上位，原结点变成它的右孩子。
	 * @param node 要旋转的子树根，不能为 nullptr，且必须有左孩子。
	 */
	void rotate_right(Node* node);

	/**
	 * @brief 插入之后的颜色修复：从新结点往上，直到不再违反第 4 条性质。
	 * @param node 刚插入的红色结点。
	 * @note 按"叔叔结点是红还是黑"分三种情况；叔叔是黑时按"拐不拐"再分两种情况。
	 *       修完之后把根染黑（第 2 条性质）。
	 */
	void insert_fixup(Node* node);

	/**
	 * @brief 删除之后的颜色修复：处理"双黑"结点。
	 * @param node 被顶上来替位的结点，**可能是 nullptr**（删的是叶子时）。
	 * @param parent node 的父结点（node 为 nullptr 时也要能往上修，所以必须单独传）。
	 * @note 按兄弟结点的颜色和两个侄子的颜色分四种情况。修完之后把根染黑。
	 */
	void erase_fixup(Node* node, Node* parent);

	/**
	 * @brief 在树里找关键字所在的结点。
	 * @param value 要查的关键字。
	 * @return Node* 找到返回结点，找不到返回 nullptr。
	 */
	Node* find_node(const T& value) const;

	/**
	 * @brief 找一棵子树里最小的结点。
	 * @param node 子树根，不能为 nullptr。
	 * @return Node* 最左下的结点。
	 */
	static Node* min_node(Node* node);

	/**
	 * @brief 找一棵子树里最大的结点。
	 * @param node 子树根，不能为 nullptr。
	 * @return Node* 最右下的结点。
	 */
	static Node* max_node(Node* node);

	/**
	 * @brief 用子树 v 替换子树 u 的位置（u 的父结点接管 v）。
	 * @param u 被替换的结点，不能为 nullptr。
	 * @param v 顶替上来的结点，允许为 nullptr。
	 * @note 这就是教科书里说的 TRANSPLANT：只改父指针和父结点的孩子指针，
	 *       不碰 u 自己的孩子。
	 */
	void transplant(Node* u, Node* v);

	/**
	 * @brief 递归释放一棵子树（后序：先删孩子再删自己）。
	 * @param node 子树根，允许为 nullptr。
	 */
	static void destroy(Node* node);

	/**
	 * @brief 深拷贝一棵子树，并把父子指针接好。
	 * @param node 源子树根，允许为 nullptr。
	 * @param parent 新子树根应该记的父结点。
	 * @return Node* 新子树的根，空子树返回 nullptr。
	 * @note 和 AVL 的 clone 不同：这里多一个 parent 参数，因为要同时重建 parent_ 指针。
	 */
	static Node* clone(const Node* node, Node* parent);

	/**
	 * @brief 递归求一棵子树的高度（红黑树不存高度，只能现算）。
	 * @param node 子树根，允许为 nullptr。
	 * @return size_t 空子树 0，叶子 1。
	 */
	static size_t height_of(const Node* node);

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
	 * @brief 用括号表示法打印一棵子树（不带颜色），格式和 BinarySearchTree 相同。
	 * @param node 子树根，允许为 nullptr。
	 */
	static void print_structure(const Node* node);

	/**
	 * @brief 用括号表示法打印一棵子树，每个结点后面标上颜色，形如 2B(1R,3R)。
	 * @param node 子树根，允许为 nullptr。
	 * @note 叶子结点也要标颜色：`5B`；只有一个孩子时另一边留空：`2B(1R,)`。
	 */
	static void print_colored(const Node* node);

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
	RedBlackTree();

	/**
	 * @brief 析构树，递归释放所有结点。
	 */
	~RedBlackTree();

	/**
	 * @brief 拷贝构造，深拷贝另一棵树（连同颜色和父子指针）。
	 * @param other 要拷贝的树。
	 */
	RedBlackTree(const RedBlackTree& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一棵树。
	 * @param other 要拷贝的树。
	 * @return RedBlackTree& 自身引用，支持链式赋值。
	 */
	RedBlackTree& operator=(const RedBlackTree& other);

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
	 * @brief 求树高（空树 0，单结点 1）。
	 * @return size_t 树高。
	 * @note **O(n)**：红黑树不维护高度字段，这里递归算一遍；这一点和 AvlTree 的 O(1) 不同。
	 *       但因为有黑高约束，结果一定满足 h <= 2 * log2(n + 1)。
	 */
	size_t height() const;

	/**
	 * @brief 插入一个关键字，之后做颜色修复。
	 * @param value 要插入的关键字。
	 * @return bool true 表示插入成功；false 表示树里已经有这个关键字（不允许重复）。
	 * @note 最坏 O(log n)；修复最多 2 次旋转。
	 */
	bool insert(const T& value);

	/**
	 * @brief 删除一个关键字，之后做"双黑"修复。
	 * @param value 要删除的关键字。
	 * @return bool true 表示删除成功；false 表示树里没有这个关键字。
	 * @note 有两个孩子的结点用**中序后继**替换，再删掉后继结点；最坏 O(log n)，
	 *       修复最多 3 次旋转。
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
	 * @note 空树的 Structure 输出 `()`、Colored 输出 `()`，其它方式输出一个空行。
	 * @note 关键字用 Text/AtomText.hpp 的共享约定打印，三个树类的输出风格一致。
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

#include "RedBlackTree.inl"
