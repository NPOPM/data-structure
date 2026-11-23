/*
	哈夫曼树与哈夫曼编码

	给定若干符号（字符）和它们的出现频次，构造一棵二叉树，使得"带权路径长度"最小：
	频次高的符号离根近，频次低的离根远。把从根到叶子的路径记成 0（左）/ 1（右），
	就得到每个符号的哈夫曼编码——它天然是前缀码（任何一个编码都不是另一个的前缀），
	所以解压时不需要分隔符。

	思路要点：
	  - 贪心：每次从堆里取两个权值最小的结点合并，新结点权值 = 两者之和；
	  - 用小根堆放"还没被合并的结点"，反复弹出两个、压入一个，共 n-1 次；
	  - 叶子下标就用输入顺序 0..n-1，内部结点依次往后编号，最后一个是根；
	  - 求编码时从叶子往根走（靠 parent_ 找父亲），边是左孩子记 '0'、右孩子记 '1'，
		最后把串反过来；也可以用"从根往下走"的递归写法，两种都行。

	约定（测试会检查这些）：
	  - 相同权值时，**下标小的结点优先出堆**，这样同一组输入永远得到同一棵树；
	  - 从根到左孩子的边记 '0'，到右孩子的边记 '1'；
	  - 只有一个符号时，给它一位编码 "0"，WPL = 该符号的频次
		（此时树里只有根一个结点，解码时遇到 '0' 就输出这个符号）；
	  - 没有符号（weights 为空）时返回空表，WPL 为 0；
	  - 频次为 0 的符号不参与建树（编码为空串），测试用例里不出现这种情况。

	复杂度：
	  - 建树 O(n log n)（每次合并一次堆操作）；
	  - 求编码 O(n × 码长)；
	  - WPL 两种算法都是 O(n)。

	两个 WPL 算法（要分别实现、并且结果必须相等）：
	  - Σ 每个叶子的（频次 × 码长）；
	  - Σ 每个内部结点的权值。
*/

#include <vector>
#include <string>
#include <queue>
#include <cstddef>
#include <cassert>
#include <algorithm>
#include <iostream>
#include <iterator>

/**
 * @brief 哈夫曼树的结点，全部放在结点池里，用下标互相引用。
 */
struct HuffmanNode {
	int weight_;   // 权值：叶子是频次，内部结点是左右孩子之和
	int left_;     // 左孩子下标，-1 表示没有
	int right_;    // 右孩子下标，-1 表示没有
	int parent_;   // 父结点下标，-1 表示是根
};

/**
 * @brief 构造哈夫曼树。
 * @param weights 每个符号的频次，n = weights.size()。
 * @return std::vector<HuffmanNode> 结点池：叶子是 0..n-1，内部结点接在后面，
 *         最后一个元素是根；weights 为空时返回空表。
 */
std::vector<HuffmanNode> build_tree(const std::vector<int>& weights) {
	// 建立结点池，将 n 个叶子装进结点池
	const int n = weights.size();
	std::vector<HuffmanNode> pool;
	for (int i : weights) {
		HuffmanNode new_node = { i, -1, -1, -1 };
		pool.push_back(new_node);
	}

	// 构造小根堆
	std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> heap;
	for (int i = 0; i < n; i++) {
		heap.push(std::make_pair(weights[i], i));
	}

	// 合并
	while (heap.size() > 1) {
		// 从堆顶先后取两个元素
		const std::pair<int, int> top1 = heap.top();
		heap.pop();
		const std::pair<int, int> top2 = heap.top();
		heap.pop();

		// 构造新的 HuffmanNode，并置入结点池
		HuffmanNode new_node;
		new_node.weight_ = top1.first + top2.first;
		new_node.left_ = top1.second;
		new_node.right_ = top2.second;
		new_node.parent_ = -1;
		pool.push_back(new_node);

		// 更新结点池中叶子节点的 parent_
		int new_parent = static_cast<int>(pool.size()) - 1;
		pool[top1.second].parent_ = new_parent;
		pool[top2.second].parent_ = new_parent;

		// 将合并后的结点压入小根堆
		heap.push(std::make_pair(new_node.weight_, new_parent));
	}

	return pool;
}

/**
 * @brief 求每个叶子的哈夫曼编码。
 * @param nodes 结点池（build_tree 的返回值）。
 * @param leaf_count 叶子个数 n。
 * @return std::vector<std::string> 第 i 个字符串就是叶子 i 的编码。
 */
std::vector<std::string> build_codes(const std::vector<HuffmanNode>& nodes, int leaf_count) {
	std::string code;
	std::vector<std::string> result;

	// 特判 leaf_count == 1，此时根结点是叶子结点
	if (leaf_count == 1) {
		result.push_back("0");
		return result;
	}

	// 构造码表
	for (int i = 0; i < leaf_count; i++) {
		// 构造反转的编码
		int cur_index = i;  // 当前所在节点在哈夫曼树中的索引
		while (cur_index != 2 * leaf_count - 2) {  // 总根结点的索引一定是2n-2
			if (nodes[nodes[cur_index].parent_].left_ == cur_index) {
				code.push_back('0');
			}
			else {
				code.push_back('1');
			}
			cur_index = nodes[cur_index].parent_;
		}

		// 反转 code，并存入结果数组
		reverse(code.begin(), code.end());
		result.push_back(code);

		// 重置 code 为空串
		code.clear();
	}

	return result;
}

/**
 * @brief 用"Σ 频次 × 码长"算带权路径长度。
 * @param weights 每个符号的频次。
 * @param codes 每个符号的编码。
 * @return int 带权路径长度。
 */
int wpl_by_codes(const std::vector<int>& weights, const std::vector<std::string>& codes) {
	const int n = weights.size();
	int sum = 0;
	for (int i = 0; i < n; i++) {
		sum += weights[i] * codes[i].size();
	}
	return sum;
}

/**
 * @brief 用"Σ 内部结点的权值"算带权路径长度，用来和上面那个互相校验。
 * @param nodes 结点池。
 * @param leaf_count 叶子个数 n。
 * @return int 带权路径长度。
 */
int wpl_by_internal(const std::vector<HuffmanNode>& nodes, int leaf_count) {
	// 特判 leaf_count == 1，此时无内部结点，而 WPL 不应为零
	if (leaf_count == 1) {
		return nodes[0].weight_;
	}

	// 计算内部节点的权重和
	int sum = 0;
	for (int i = leaf_count; i < 2 * leaf_count - 1; i++) {
		sum += nodes[i].weight_;
	}
	return sum;
}

/**
 * @brief 把文本按编码表压成 0/1 串。
 * @param text 原文（每个字符都必须在 symbols 里）。
 * @param symbols 符号表，symbols[i] 对应叶子 i。
 * @param codes 每个符号的编码。
 * @return std::string 压缩后的 0/1 串。
 * @note 符号不多，线性查找即可；找不到某个字符时直接返回空串（或断言）。
 */
std::string encode_text(const std::string& text, const std::vector<char>& symbols,
	const std::vector<std::string>& codes) {
	std::string result;
	for (char ch : text) {
		size_t index = symbols.size();
		for (size_t i = 0; i < symbols.size(); i++) {
			if (ch == symbols[i]) {
				index = i;
				break;
			}
		}
		// 如果找不到某个字符
		if (index == symbols.size()) {
			// 返回空串
			return std::string();
		}
		result.append(codes[index]);
	}
	return result;
}

/**
 * @brief 把 0/1 串解回文本。
 * @param bits 压缩后的 0/1 串。
 * @param nodes 结点池。
 * @param symbols 符号表，symbols[i] 对应叶子 i。
 * @return std::string 解出来的原文。
 * @note 做法：从根开始走，遇 '0' 走左、'1' 走右，走到叶子就输出该符号并回到根。
 * @note 特殊情况：只有一个符号时结点池里只有根（它本身就是叶子），
 *       此时每个 '0' 都输出 symbols[0]。
 */
std::string decode_bits(const std::string& bits, const std::vector<HuffmanNode>& nodes,
	const std::vector<char>& symbols) {
	// 检测 nodes 是否为空
	if (nodes.size() == 0) {
		return std::string();
	}

	// 检测 nodes 大小是否为 1
	if (nodes.size() == 1) {
		std::string text;
		for (size_t k = 0; k < bits.size(); k++) {
			if (bits[k] != '0') {
				return std::string();
			}
			text.push_back(symbols[0]);
		}
		return text;
	}

	std::string result;
	size_t bits_index = 0;
	int nodes_index = nodes.size() - 1;
	while (bits_index < bits.size()) {
		if (bits[bits_index] == '0') {
			nodes_index = nodes[nodes_index].left_;
		}
		else if (bits[bits_index] == '1') {
			nodes_index = nodes[nodes_index].right_;
		}
		else {  // 错误，返回空串
			return std::string();
		}
		bits_index++;

		// 检测叶子结点
		if (nodes[nodes_index].left_ == -1 && nodes[nodes_index].right_ == -1) {
			result.push_back(symbols[nodes_index]);

			// 将 nodes_index 置回根结点
			nodes_index = nodes.size() - 1;
		}
	}

	return result;
}

// ==================== 测试 ====================

// 检查是不是前缀码：任意两个编码互不为前缀
static bool is_prefix_free(const std::vector<std::string>& codes) {
	for (size_t i = 0; i < codes.size(); i++) {
		for (size_t j = 0; j < codes.size(); j++) {
			if (i == j) {
				continue;
			}
			if (codes[i].size() > codes[j].size()) {
				continue;
			}
			// codes[i] 若是 codes[j] 的前缀，说明不是前缀码
			if (codes[j].compare(0, codes[i].size(), codes[i]) == 0) {
				return false;
			}
		}
	}
	return true;
}

// 码长多重集：排序后拼成一个字符串，方便比较（哈夫曼编码本身不唯一，但码长集合可比）
static std::string length_signature(const std::vector<std::string>& codes) {
	std::vector<size_t> lens;
	for (size_t i = 0; i < codes.size(); i++) {
		lens.push_back(codes[i].size());
	}
	std::sort(lens.begin(), lens.end());
	std::string sig;
	for (size_t i = 0; i < lens.size(); i++) {
		if (i > 0) {
			sig += ',';
		}
		sig += std::to_string(lens[i]);
	}
	return sig;
}

// 打印码表，方便肉眼核对
static void print_codes(const std::vector<char>& symbols, const std::vector<std::string>& codes) {
	for (size_t i = 0; i < symbols.size(); i++) {
		std::cout << symbols[i] << " (" << codes[i].size() << " 位) " << codes[i] << "\n";
	}
}

// 跑一组用例：检查结点数、WPL 两种算法、前缀码、编码解码往返
static void check_case(const std::vector<char>& symbols, const std::vector<int>& weights,
	const std::string& text, const char* name) {
	const int n = static_cast<int>(weights.size());
	const std::vector<HuffmanNode> nodes = build_tree(weights);
	assert(static_cast<int>(nodes.size()) == 2 * n - 1);

	const std::vector<std::string> codes = build_codes(nodes, n);
	assert(static_cast<int>(codes.size()) == n);

	const int wpl1 = wpl_by_codes(weights, codes);
	const int wpl2 = wpl_by_internal(nodes, n);
	assert(wpl1 == wpl2);                       // 两种算法必须一致
	assert(is_prefix_free(codes));              // 必须是前缀码

	const std::string bits = encode_text(text, symbols, codes);
	assert(!bits.empty() || text.empty());
	assert(decode_bits(bits, nodes, symbols) == text);   // 往返

	std::cout << "  [" << name << "] n=" << n << " WPL=" << wpl1
		<< " 码长=" << length_signature(codes) << "  往返OK\n";
}

int main() {
	std::cout << "========== 哈夫曼编码 ==========\n";

	// ---------- 经典用例：a:45 b:13 c:12 d:16 e:9 f:5 ----------
	// 期望：WPL = 224，码长多重集 = {1,3,3,3,4,4}
	{
		std::vector<char> symbols;
		symbols.push_back('a');
		symbols.push_back('b');
		symbols.push_back('c');
		symbols.push_back('d');
		symbols.push_back('e');
		symbols.push_back('f');
		std::vector<int> weights;
		weights.push_back(45);
		weights.push_back(13);
		weights.push_back(12);
		weights.push_back(16);
		weights.push_back(9);
		weights.push_back(5);

		const std::vector<HuffmanNode> nodes = build_tree(weights);
		if (nodes.empty()) {
			std::cout << "build_tree 还没实现（返回空），先写完再跑测试\n";
			return 1;
		}
		const std::vector<std::string> codes = build_codes(nodes, static_cast<int>(weights.size()));
		std::cout << "\n[经典用例] a:45 b:13 c:12 d:16 e:9 f:5\n";
		print_codes(symbols, codes);
		std::cout << "  WPL(Σ频次×码长) = " << wpl_by_codes(weights, codes)
			<< "   WPL(Σ内部结点) = " << wpl_by_internal(nodes, static_cast<int>(weights.size()))
			<< "   （都应为 224）\n";
		std::cout << "  码长 = " << length_signature(codes) << "   （应为 1,3,3,3,4,4）\n";

		check_case(symbols, weights, "abcdef", "经典用例");
	}

	// ---------- 其他固定用例 ----------
	{
		std::vector<char> s2;
		s2.push_back('a');
		s2.push_back('b');
		std::vector<int> w2;
		w2.push_back(1);
		w2.push_back(1);
		check_case(s2, w2, "abba", "两个符号等权");
	}
	{
		std::vector<char> s1;
		s1.push_back('a');
		std::vector<int> w1;
		w1.push_back(5);
		check_case(s1, w1, "aaaa", "只有一个符号");
	}
	{
		std::vector<char> s4;
		s4.push_back('a');
		s4.push_back('b');
		s4.push_back('c');
		s4.push_back('d');
		std::vector<int> w4;
		w4.push_back(1);
		w4.push_back(1);
		w4.push_back(1);
		w4.push_back(1);
		check_case(s4, w4, "abcd", "四个等权");
	}

	// ---------- 随机用例 ----------
	{
		unsigned seed = 20241123u;
		for (int round = 0; round < 100; round++) {
			seed = seed * 1103515245u + 12345u;
			const int n = 1 + static_cast<int>((seed >> 16) % 20u);
			std::vector<char> symbols;
			std::vector<int> weights;
			std::string text;
			for (int i = 0; i < n; i++) {
				seed = seed * 1103515245u + 12345u;
				const int w = 1 + static_cast<int>((seed >> 16) % 100u);
				symbols.push_back(static_cast<char>('a' + i));
				weights.push_back(w);
				for (int k = 0; k < w % 5 + 1; k++) {
					text.push_back(static_cast<char>('a' + i));
				}
			}
			const std::vector<HuffmanNode> nodes = build_tree(weights);
			assert(static_cast<int>(nodes.size()) == 2 * n - 1);
			const std::vector<std::string> codes = build_codes(nodes, n);
			assert(wpl_by_codes(weights, codes) == wpl_by_internal(nodes, n));
			assert(is_prefix_free(codes));
			const std::string bits = encode_text(text, symbols, codes);
			assert(decode_bits(bits, nodes, symbols) == text);
		}
		std::cout << "\n[随机用例] 100 组（n = 1..20）全部通过\n";
	}

	std::cout << "huffman: 全部用例通过\n";
	return 0;
}
