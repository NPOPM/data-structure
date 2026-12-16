/*
	查找性能对比

	对比三组查找：

	1. 顺序查找 / 折半查找 / 分块查找（静态查找表）
	   - 顺序查找：从头到尾扫，成功平均比较 (n+1)/2 次，失败 n 次；
	   - 折半查找：有序数组上二分，成功/失败都在 O(log n) 次比较；
	   - 分块查找：把有序数组分成若干块，先查索引（每块的"最大值"）再查块内；
	     块大小 b 取 sqrt(n) 时，总比较次数约 2*sqrt(n)。
	   三者都是"越有序越省"的代价对比：折半要求完全有序，分块只要求"块间有序"。

	2. 二叉排序树 / 平衡二叉树 / 红黑树（动态查找表）
	   - 同一批递增数据依次插入：BST 退化成一条链，AVL/红黑树保持 O(log n)；
	   - 再随机查一批关键字，量树高和查找耗时。

	3. 拉链法 / 线性探测 / 二次探测 / 双散列（哈希表）
	   - 同样的关键字、同样的装填因子，量插入和查找耗时；
	   - 装填因子从 0.5 到 0.75 时，开放定址法的耗时变化最明显。

	编译（在仓库根目录）：
	  g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I include -finput-charset=UTF-8 practice/search_compare.cpp -o bin/practice/search_compare.exe
	  然后运行 bin\practice\search_compare.exe

	计时说明：
	  - 用 steady_clock 量"一整个阶段"的耗时（插入 N 个 + 查 N 个）；
	  - 单次查找太短，所以每个规模重复若干次取平均；
	  - 具体毫秒数在机器之间没有可比性，有意义的比例和"量级是否随 n 变化"。
*/

#include <cstddef>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "Search/ChainedHashTable.hpp"
#include "Search/OpenAddressingTable.hpp"
#include "Tree/AvlTree.hpp"
#include "Tree/BinarySearchTree.hpp"
#include "Tree/RedBlackTree.hpp"

// ===================== 1. 顺序 / 折半 / 分块查找 =====================

// 顺序查找：返回下标，找不到返回 n；comparisons 累计比较次数
static size_t sequential_find(const std::vector<int>& a, int key, size_t& comparisons) {
	for (size_t i = 0; i < a.size(); i++) {
		comparisons++;
		if (a[i] == key) {
			return i;
		}
	}
	return a.size();
}

// 折半查找：a 必须有序
static size_t binary_find(const std::vector<int>& a, int key, size_t& comparisons) {
	size_t lo = 0;
	size_t hi = a.size();
	while (lo < hi) {
		const size_t mid = lo + (hi - lo) / 2;
		comparisons++;
		if (a[mid] < key) {
			lo = mid + 1;
		}
		else if (key < a[mid]) {
			hi = mid;
		}
		else {
			return mid;
		}
	}
	return a.size();
}

// 分块查找（索引顺序查找）
// block_size 是每块的大小，索引数组里存每块的最大值。
// 查找：先在索引里顺序扫（也可以用折半，这里用顺序，方便和教材的"索引顺序表"对应），
// 再在对应块里顺序扫。
static size_t block_find(const std::vector<int>& a, int key, size_t block_size, size_t& comparisons) {
	const size_t n = a.size();
	const size_t block_count = (n + block_size - 1) / block_size;
	std::vector<int> index(block_count);
	for (size_t b = 0; b < block_count; b++) {
		const size_t end = std::min((b + 1) * block_size, n);
		index[b] = a[end - 1];
	}

	// 找第一个"最大值 >= key"的块
	size_t b = 0;
	while (b < block_count) {
		comparisons++;
		if (index[b] >= key) {
			break;
		}
		b++;
	}
	if (b == block_count) {
		return n;                                   // 比所有块的最大值都大
	}

	const size_t begin = b * block_size;
	const size_t end = std::min(begin + block_size, n);
	for (size_t i = begin; i < end; i++) {
		comparisons++;
		if (a[i] == key) {
			return i;
		}
	}
	return n;
}

static void part1() {
	std::cout << "\n================ 1. 顺序 / 折半 / 分块查找 ================\n";
	std::cout << "每种规模：数组是有序的 0,2,4,...；成功查找用数组里随机一个元素，\n"
	          << "失败查找用一个固定的不在数组里的值。平均比较次数取 2000 次查询的均值。\n\n";
	std::cout << std::left << std::setw(10) << "n"
	          << std::setw(22) << "seq(ok/miss)"
	          << std::setw(22) << "bin(ok/miss)"
	          << std::setw(24) << "block(ok/miss)"
	          << "block_size  [seq=顺序 bin=折半 block=分块]\n";
	std::cout << std::string(100, '-') << '\n';

	std::mt19937 rng(20260808u);
	const size_t sizes[] = { 1000, 10000, 100000, 1000000 };
	for (int k = 0; k < 4; k++) {
		const size_t n = sizes[k];
		std::vector<int> a(n);
		for (size_t i = 0; i < n; i++) {
			a[i] = static_cast<int>(i * 2);
		}
		const size_t block_size = static_cast<size_t>(std::sqrt(static_cast<double>(n)));

		double seq_ok = 0, seq_bad = 0, bin_ok = 0, bin_bad = 0, blk_ok = 0, blk_bad = 0;
		const int rounds = 2000;
		for (int r = 0; r < rounds; r++) {
			const int hit = a[rng() % n];           // 一定在数组里
			const int miss = static_cast<int>(n * 2 + 1);  // 一定不在数组里（数组最大是 2(n-1)）
			size_t cmp = 0;

			cmp = 0; (void)sequential_find(a, hit, cmp); seq_ok += static_cast<double>(cmp);
			cmp = 0; (void)sequential_find(a, miss, cmp); seq_bad += static_cast<double>(cmp);
			cmp = 0; (void)binary_find(a, hit, cmp); bin_ok += static_cast<double>(cmp);
			cmp = 0; (void)binary_find(a, miss, cmp); bin_bad += static_cast<double>(cmp);
			cmp = 0; (void)block_find(a, hit, block_size, cmp); blk_ok += static_cast<double>(cmp);
			cmp = 0; (void)block_find(a, miss, block_size, cmp); blk_bad += static_cast<double>(cmp);
		}
		auto fmt = [](double v) {
			std::ostringstream oss;
			oss << std::fixed << std::setprecision(1) << v;
			return oss.str();
		};
		std::cout << std::left << std::setw(10) << n
		          << std::setw(22) << (fmt(seq_ok / rounds) + " / " + fmt(seq_bad / rounds))
		          << std::setw(22) << (fmt(bin_ok / rounds) + " / " + fmt(bin_bad / rounds))
		          << std::setw(24) << (fmt(blk_ok / rounds) + " / " + fmt(blk_bad / rounds))
		          << block_size << '\n';
	}
	std::cout << "\n结论：顺序查找随 n 线性增长（失败时最差），折半查找增长最慢但要求完全有序，\n"
	          << "      分块查找约 2*sqrt(n) 次，介于两者之间；它只要求块内有序、块间有序。\n";
}

// ===================== 2. BST / AVL / 红黑树 =====================

template<typename Tree>
static size_t tree_lookup(const Tree& t, int key) {
	return t.contains(key) ? 1 : 0;
}

static void part2() {
	std::cout << "\n================ 2. 二叉排序树 / AVL / 红黑树 ================\n";
	std::cout << "同一批 2000 个关键字，分别用两种顺序插入：递增（最坏情况）和打乱顺序（随机情况）。\n"
	          << "插入后量树高，再随机查 20000 次（一半查在树里的、一半查不在的），量耗时。\n\n";

	const size_t n = 2000;
	std::vector<int> ascending(n);
	for (size_t i = 0; i < n; i++) { ascending[i] = static_cast<int>(i + 1); }
	std::vector<int> shuffled = ascending;
	std::mt19937 rng(12345u);
	std::shuffle(shuffled.begin(), shuffled.end(), rng);

	std::vector<int> queries;
	for (size_t i = 0; i < 10000; i++) { queries.push_back(ascending[rng() % n]); }
	for (size_t i = 0; i < 10000; i++) { queries.push_back(static_cast<int>(rng() % (n * 2))); }

	const char* names[3] = { "二叉排序树 BST", "AVL 树", "红黑树 RBT" };
	for (int order = 0; order < 2; order++) {
		const std::vector<int>& data = (order == 0) ? ascending : shuffled;
		std::cout << (order == 0 ? "[递增插入 —— 最坏情况]\n" : "[随机顺序插入]\n");
		std::cout << std::left << std::setw(20) << "structure" << std::setw(8) << "height"
		          << std::setw(16) << "insert(ms)" << std::setw(16) << "find(ms)" << '\n';

		for (int which = 0; which < 3; which++) {
			using clock = std::chrono::steady_clock;
			double insert_ms = 0, find_ms = 0;
			size_t h = 0;
			if (which == 0) {
				BinarySearchTree<int> t;
				clock::time_point t0 = clock::now();
				for (size_t i = 0; i < n; i++) { t.insert(data[i]); }
				insert_ms = std::chrono::duration<double, std::milli>(clock::now() - t0).count();
				h = t.height();
				t0 = clock::now();
				for (size_t i = 0; i < queries.size(); i++) { (void)tree_lookup(t, queries[i]); }
				find_ms = std::chrono::duration<double, std::milli>(clock::now() - t0).count();
			}
			else if (which == 1) {
				AvlTree<int> t;
				clock::time_point t0 = clock::now();
				for (size_t i = 0; i < n; i++) { t.insert(data[i]); }
				insert_ms = std::chrono::duration<double, std::milli>(clock::now() - t0).count();
				h = t.height();
				t0 = clock::now();
				for (size_t i = 0; i < queries.size(); i++) { (void)tree_lookup(t, queries[i]); }
				find_ms = std::chrono::duration<double, std::milli>(clock::now() - t0).count();
			}
			else {
				RedBlackTree<int> t;
				clock::time_point t0 = clock::now();
				for (size_t i = 0; i < n; i++) { t.insert(data[i]); }
				insert_ms = std::chrono::duration<double, std::milli>(clock::now() - t0).count();
				h = t.height();
				t0 = clock::now();
				for (size_t i = 0; i < queries.size(); i++) { (void)tree_lookup(t, queries[i]); }
				find_ms = std::chrono::duration<double, std::milli>(clock::now() - t0).count();
			}
			std::cout << std::left << std::setw(20) << std::setw(20) << names[which] << std::setw(8) << h
			          << std::setw(16) << std::fixed << std::setprecision(3) << insert_ms
			          << std::setw(16) << find_ms << '\n';
		}
	}
	std::cout << "\n结论：递增插入时 BST 退化成链，树高 = n，插入和查找都慢得多；\n"
	          << "      AVL 树高最矮（<= 1.44*log2(n+2)），红黑树稍高（<= 2*log2(n+1)），\n"
	          << "      但两者的查找都是 O(log n) 量级，和 BST 最坏 O(n) 拉开差距。\n";
}

// ===================== 3. 哈希表：四种冲突处理 =====================

static void part3() {
	std::cout << "\n================ 3. 哈希表：拉链法 / 线性 / 二次 / 双散列 ================\n";
	std::cout << "200000 个随机整数关键字，装填因子分别取 0.5 和 0.75，各测 5 次取平均。\n"
	          << "量三件事：插入 N 个的耗时、查找 N 次（全部命中的随机顺序）的耗时。\n\n";

	const size_t n = 200000;
	std::vector<int> keys(n);
	{
		std::mt19937 rng(9999u);
		for (size_t i = 0; i < n; i++) { keys[i] = static_cast<int>(rng()); }
	}
	// 查询用：把 keys 打乱，全部命中
	std::vector<int> queries = keys;
	{
		std::mt19937 rng(5555u);
		std::shuffle(queries.begin(), queries.end(), rng);
	}

	std::cout << std::left << std::setw(16) << "structure" << std::setw(10) << "alpha"
	          << std::setw(16) << "insert(ms)" << std::setw(16) << "find(ms)"
	          << "capacity\n";

	for (int alpha_case = 0; alpha_case < 2; alpha_case++) {
		// 请求容量：拉链法装填因子 alpha 需要 ~n/alpha 个桶；
		// 开放定址法要求 alpha <= 0.75，所以 0.75 的情况请求 n/0.75。
		const double alpha = (alpha_case == 0) ? 0.5 : 0.75;
		const size_t chained_request = static_cast<size_t>(n / alpha);
		const size_t open_request = static_cast<size_t>(n / alpha);

		for (int which = 0; which < 4; which++) {
			using clock = std::chrono::steady_clock;
			double ins_ms = 0, find_ms = 0;
			size_t cap = 0;
			const char* name = "";
			const int repeat = 5;
			for (int r = 0; r < repeat; r++) {
				if (which == 0) {
					name = "拉链法";
					ChainedHashTable<int> t(chained_request);
					cap = t.bucket_count();
					clock::time_point t0 = clock::now();
					for (size_t i = 0; i < n; i++) { (void)t.insert(keys[i]); }
					ins_ms += std::chrono::duration<double, std::milli>(clock::now() - t0).count();
					t0 = clock::now();
					for (size_t i = 0; i < n; i++) { (void)t.contains(queries[i]); }
					find_ms += std::chrono::duration<double, std::milli>(clock::now() - t0).count();
				}
				else if (which == 1) {
					name = "线性探测";
					OpenAddressingTable<int> t(open_request, OpenAddressingTable<int>::Probing::Linear);
					cap = t.capacity();
					clock::time_point t0 = clock::now();
					for (size_t i = 0; i < n; i++) { (void)t.insert(keys[i]); }
					ins_ms += std::chrono::duration<double, std::milli>(clock::now() - t0).count();
					t0 = clock::now();
					for (size_t i = 0; i < n; i++) { (void)t.contains(queries[i]); }
					find_ms += std::chrono::duration<double, std::milli>(clock::now() - t0).count();
				}
				else if (which == 2) {
					name = "二次探测";
					OpenAddressingTable<int> t(open_request, OpenAddressingTable<int>::Probing::Quadratic);
					cap = t.capacity();
					clock::time_point t0 = clock::now();
					for (size_t i = 0; i < n; i++) { (void)t.insert(keys[i]); }
					ins_ms += std::chrono::duration<double, std::milli>(clock::now() - t0).count();
					t0 = clock::now();
					for (size_t i = 0; i < n; i++) { (void)t.contains(queries[i]); }
					find_ms += std::chrono::duration<double, std::milli>(clock::now() - t0).count();
				}
				else {
					name = "双散列";
					OpenAddressingTable<int> t(open_request, OpenAddressingTable<int>::Probing::DoubleHashing);
					cap = t.capacity();
					clock::time_point t0 = clock::now();
					for (size_t i = 0; i < n; i++) { (void)t.insert(keys[i]); }
					ins_ms += std::chrono::duration<double, std::milli>(clock::now() - t0).count();
					t0 = clock::now();
					for (size_t i = 0; i < n; i++) { (void)t.contains(queries[i]); }
					find_ms += std::chrono::duration<double, std::milli>(clock::now() - t0).count();
				}
			}
			std::cout << std::left << std::setw(16) << name << std::setw(10) << std::fixed << std::setprecision(2) << alpha
			          << std::setw(16) << std::fixed << std::setprecision(2) << (ins_ms / repeat)
			          << std::setw(16) << std::fixed << std::setprecision(2) << (find_ms / repeat)
			          << cap << '\n';
		}
	}
	std::cout << "\n结论：\n"
	          << "  - 拉链法装填因子可以 > 1（这里只测到 0.75），冲突多时只是链变长；\n"
	          << "  - 开放定址法装填因子越接近 1，探测次数增长越快（0.75 比 0.5 慢）；\n"
	          << "  - 二次探测/双散列把冲突分散得更开，通常比线性探测的聚集少；\n"
	          << "  - 开放定址法装填因子到 0.75 就拒绝插入，需要时用 rehash 扩容。\n";
}

int main() {
	std::cout << "==========================================================\n";
	std::cout << "                    查找性能对比\n";
	std::cout << "==========================================================\n";
	part1();
	part2();
	part3();
	std::cout << "\n全部对比完成。\n";
	return 0;
}
