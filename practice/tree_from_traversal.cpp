/*
	由遍历序列还原二叉树

	二叉树的遍历序列能不能唯一确定一棵树？

	  - 先序 + 中序：能。先序的第一个是根，在中序里找到根，就把中序切成了"左子树 |
		根 | 右子树"三段；知道左子树有几个结点，也就能把先序切成"根 | 左 | 右"。
		两边递归，树的形状唯一。
	  - 后序 + 中序：能。后序的最后一个才是根，切法同上，只是切的位置换到了末尾。
	  - 先序 + 后序：不能。两者都能定位根，但都没有"分界线"——比如先序 1 2、后序 2 1，
		"2 是 1 的左孩子"和"2 是 1 的右孩子"都满足这两条序列，得靠中序才能区分。

	这个练习只算"形状"，输出用括号表示法（core lib 的 BinaryTree 能直接吃）：
		1(2(4,5),3)      根 1，左孩子 2（2 有孩子 4、5），右孩子 3
		1(2,)            只有左孩子
		1(,3)            只有右孩子
		叶子只写数值
	于是验证方法很直接：把算出来的括号串交给 BinaryTree::build_from_structure，
	再把它的先序/中序/后序打印出来，和输入序列逐个比较——全都相等就说明形状对了。

	复杂度：
	  - 朴素写法：每层在线性找根，O(n²)；
	  - 想练优化的话，可以先用一个 map（值 → 中序下标）把"找根"变成 O(1)，
		整体降到 O(n)；先写朴素版跑通，再优化。

	约定：
	  - 输入序列里的元素互不相同（有重复就无法在中序里唯一定位根）；
	  - 输入为空 → 返回 "()"（空树的括号表示法）；
	  - 两个序列长度不一致、或元素有重复 → 返回 "!"（一个不可能出现的字符串，
		把它喂给 build_from_structure 会返回 false，方便测试断言）。
*/

#include <vector>
#include <set>
#include <string>
#include <sstream>
#include <cassert>
#include <iostream>

#include "Tree/BinaryTree.hpp"

// ==================== 你要实现的部分 ====================

static std::string pre_in_recursion(const std::vector<int>& pre, const std::vector<int>& in,
	size_t pre_lo, size_t in_lo, size_t n) {
	if (n == 0) {
		return "";
	}

	const int root = pre[pre_lo];
	size_t index;
	for (index = 0; index < n; index++) {
		if (in[in_lo + index] == root) {
			break;
		}
	}

	const std::string left_tree = pre_in_recursion(pre, in, pre_lo + 1, in_lo, index);
	const std::string right_tree = pre_in_recursion(pre, in,
		pre_lo + index + 1, in_lo + index + 1, n - index - 1);

	// 检测叶子结点
	if (left_tree.empty() && right_tree.empty()) {
		return std::to_string(root);
	}
	return std::to_string(root) + "(" + left_tree + "," + right_tree + ")";
}

/**
 * @brief 由"先序 + 中序"序列还原二叉树，返回括号表示法。
 * @param pre 先序序列（根、左、右）。
 * @param in 中序序列（左、根、右）。
 * @return std::string 括号表示法；输入为空返回 "()"；输入非法（长度不等或有重复）返回 "!"。
 * @note 思路：pre[0] 是根 → 在 in 里找到根的下标 k → 左子树有 k 个结点、右子树有 n-k-1 个
 *       → 在 pre 里对应切成 [1, 1+k) 和 [1+k, n) → 两段递归。
 */
std::string build_from_pre_in(const std::vector<int>& pre, const std::vector<int>& in) {
	// 检测输入的 pre 和 in 是否合法
	// 检测两者长度是否相等
	if (pre.size() != in.size()) {
		return "!";
	}

	// 检测是否为空输入
	if (pre.empty()) {
		return "()";
	}

	// 检测 pre 里是否有重复
	std::set<int> elems_pre;
	for (size_t i = 0; i < pre.size(); i++) {
		if (elems_pre.find(pre[i]) != elems_pre.end()) {
			return "!";
		}
		elems_pre.insert(pre[i]);
	}
	// 检测 pre 和 in 的元素是否一致
	for (size_t i = 0; i < in.size(); i++) {
		if (elems_pre.find(in[i]) == elems_pre.end()) {
			return "!";
		}
	}

	return pre_in_recursion(pre, in, 0, 0, pre.size());
}

static std::string post_in_recursion(const std::vector<int>& post, const std::vector<int>& in,
	size_t post_lo, size_t in_lo, size_t n) {
	if (n == 0) {
		return "";
	}

	const int root = post[post_lo + n - 1];
	size_t index;
	for (index = 0; index < n; index++) {
		if (in[in_lo + index] == root) {
			break;
		}
	}

	const std::string left_tree = post_in_recursion(post, in, post_lo, in_lo, index);
	const std::string right_tree = post_in_recursion(post, in,
		post_lo + index, in_lo + index + 1, n - index - 1);

	// 检测叶子结点
	if (left_tree.empty() && right_tree.empty()) {
		return std::to_string(root);
	}
	return std::to_string(root) + "(" + left_tree + "," + right_tree + ")";
}

/**
 * @brief 由"后序 + 中序"序列还原二叉树，返回括号表示法。
 * @param post 后序序列（左、右、根）。
 * @param in 中序序列（左、根、右）。
 * @return std::string 括号表示法；输入为空返回 "()"；输入非法返回 "!"。
 * @note 思路同上面，只是根是 post[n-1]，左右两段在 post 里分别是 [0, k) 和 [k, n-1)。
 */
std::string build_from_post_in(const std::vector<int>& post, const std::vector<int>& in) {
	// 检测输入的 pre 和 in 是否合法
	// 检测两者长度是否相等
	if (post.size() != in.size()) {
		return "!";
	}

	// 检测是否为空输入
	if (post.empty()) {
		return "()";
	}

	// 检测 post 里是否有重复
	std::set<int> elems_post;
	for (size_t i = 0; i < post.size(); i++) {
		if (elems_post.find(post[i]) != elems_post.end()) {
			return "!";
		}
		elems_post.insert(post[i]);
	}
	// 检测 pre 和 in 的元素是否一致
	for (size_t i = 0; i < in.size(); i++) {
		if (elems_post.find(in[i]) == elems_post.end()) {
			return "!";
		}
	}

	return post_in_recursion(post, in, 0, 0, post.size());
}

// ==================== 测试 ====================

// 把 "1 2 4 5 3" 这样的文本切成数字数组
static std::vector<int> split_numbers(const std::string& text) {
	std::vector<int> values;
	std::istringstream iss(text);
	int value = 0;
	while (iss >> value) {
		values.push_back(value);
	}
	return values;
}

// 用 core lib 打印某一种遍历序列，返回去掉行尾换行的字符串
static std::string capture(BinaryTree<int>& tree, BinaryTree<int>::PrintMode mode) {
	std::ostringstream oss;
	std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
	tree.print(mode);
	std::cout.rdbuf(old);
	std::string text = oss.str();
	while (!text.empty() && (text.back() == '\n' || text.back() == ' ')) {
		text.pop_back();
	}
	return text;
}

// 一组用例：先序/中序/后序文本 + 期望的括号表示法
static void check_case(const char* pre_text, const char* in_text, const char* post_text,
	const char* expected_bracket, const char* name) {
	const std::vector<int> pre = split_numbers(pre_text);
	const std::vector<int> in = split_numbers(in_text);
	const std::vector<int> post = split_numbers(post_text);

	// ① 先序 + 中序 → 括号串 → 建树 → 遍历应还原原来的序列
	const std::string from_pre = build_from_pre_in(pre, in);
	assert(from_pre != "!");
	BinaryTree<int> tree_pre;
	assert(tree_pre.build_from_structure(from_pre.c_str()));
	assert(capture(tree_pre, BinaryTree<int>::PrintMode::Preorder) == pre_text);
	assert(capture(tree_pre, BinaryTree<int>::PrintMode::Inorder) == in_text);
	assert(capture(tree_pre, BinaryTree<int>::PrintMode::Postorder) == post_text);

	// ② 后序 + 中序 → 应得到同一棵（括号串相同）
	const std::string from_post = build_from_post_in(post, in);
	assert(from_post != "!");
	assert(from_post == from_pre);
	BinaryTree<int> tree_post;
	assert(tree_post.build_from_structure(from_post.c_str()));
	assert(capture(tree_post, BinaryTree<int>::PrintMode::Preorder) == pre_text);
	assert(capture(tree_post, BinaryTree<int>::PrintMode::Inorder) == in_text);

	if (expected_bracket[0] != '\0') {
		assert(from_pre == expected_bracket);
	}
	std::cout << "  [" << name << "] " << from_pre << "\n";
}

// 随机造一棵树，返回括号表示法，结点值用 next_value 依次递增（保证互不相同）
static std::string random_tree(int& next_value, int depth) {
	if (depth <= 0) {
		return std::to_string(next_value++);
	}
	const int shape = next_value % 3;          // 用递增的值当"随机源"，保证可复现
	if (shape == 0 && depth > 1) {
		const int x = next_value++;
		return std::to_string(x);
	}
	const int x = next_value++;
	std::string left;
	std::string right;
	if (shape != 1) {
		left = random_tree(next_value, depth - 1);
	}
	if (shape != 2) {
		right = random_tree(next_value, depth - 1);
	}
	if (left.empty() && right.empty()) {
		return std::to_string(x);
	}
	return std::to_string(x) + "(" + left + "," + right + ")";
}

int main() {
	std::cout << "========== 由遍历序列还原二叉树 ==========\n";

	// 先检查有没有实现
	if (build_from_pre_in(std::vector<int>(1, 1), std::vector<int>(1, 1)) == "!") {
		std::cout << "build_from_pre_in 还没实现（返回 \"!\"），先写完再跑测试\n";
		return 1;
	}

	std::cout << "\n[固定用例]\n";
	check_case("1 2 4 5 3", "4 2 5 1 3", "4 5 2 3 1", "1(2(4,5),3)", "对称的一棵");
	check_case("7", "7", "7", "7", "单结点");
	check_case("1 2 3 4", "1 2 3 4", "4 3 2 1", "1(,2(,3(,4)))", "全是右孩子");
	check_case("1 2 3 4", "4 3 2 1", "4 3 2 1", "1(2(3(4,),),)", "全是左孩子");
	check_case("1 2 4 5 3 6 7", "4 2 5 1 6 3 7", "4 5 2 6 7 3 1", "1(2(4,5),3(6,7))", "满二叉树");
	check_case("5 3 1 4 8 7 9", "1 3 4 5 7 8 9", "1 4 3 7 9 8 5", "5(3(1,4),8(7,9))", "二叉排序树形状");

	std::cout << "\n[边界]\n";
	assert(build_from_pre_in(std::vector<int>(), std::vector<int>()) == "()");
	assert(build_from_post_in(std::vector<int>(), std::vector<int>()) == "()");
	std::cout << "  空序列 → \"()\"（空树）\n";

	assert(build_from_pre_in(std::vector<int>{ 1, 2, 3 }, std::vector<int>{ 1, 2 }) == "!");
	assert(build_from_post_in(std::vector<int>{ 1, 2, 3 }, std::vector<int>{ 1, 2 }) == "!");
	std::cout << "  长度不一致 → \"!\"\n";

	assert(build_from_pre_in(std::vector<int>{ 1, 1 }, std::vector<int>{ 1, 1 }) == "!");
	std::cout << "  元素重复 → \"!\"\n";

	std::cout << "\n[为什么先序+后序不唯一]\n";
	// 先序 1 2、后序 2 1：2 在左还是在右都能满足这两条序列，靠中序才能区分
	std::cout << "  先序 1 2 + 中序 2 1 → " << build_from_pre_in(std::vector<int>{ 1, 2 }, std::vector<int>{ 2, 1 }) << "\n";
	std::cout << "  先序 1 2 + 中序 1 2 → " << build_from_pre_in(std::vector<int>{ 1, 2 }, std::vector<int>{ 1, 2 }) << "\n";
	std::cout << "  （两个形状的先序都是 1 2、后序都是 2 1，所以先序+后序定不了）\n";

	std::cout << "\n[随机用例]\n";
	{
		int next_value = 1;
		for (int round = 0; round < 200; round++) {
			const std::string bracket = random_tree(next_value, 2 + round % 4);
			BinaryTree<int> tree;
			assert(tree.build_from_structure(bracket.c_str()));

			const std::string pre_text = capture(tree, BinaryTree<int>::PrintMode::Preorder);
			const std::string in_text = capture(tree, BinaryTree<int>::PrintMode::Inorder);
			const std::string post_text = capture(tree, BinaryTree<int>::PrintMode::Postorder);

			const std::vector<int> pre = split_numbers(pre_text);
			const std::vector<int> in = split_numbers(in_text);
			const std::vector<int> post = split_numbers(post_text);

			assert(build_from_pre_in(pre, in) == bracket);
			assert(build_from_post_in(post, in) == bracket);
		}
		std::cout << "  200 棵随机树：先序+中序、后序+中序 都能还原出原括号串\n";
	}

	std::cout << "tree_from_traversal: 全部用例通过\n";
	return 0;
}
