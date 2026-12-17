/*
	排序性能对比

	把 include/Sort/Sort.hpp 里的九个排序算法放在同一批数据上比耗时。
	四种输入：

	  - 随机：随机分布
	  - 已排序：从小到大
	  - 逆序：从大到小
	  - 全相等：所有元素相同（专门测“大量重复键”导致的退化）

	规模 n = 1000 / 10000。计时方式：每个格子反复跑（每次先把输入重新拷一份再排），
	累计到约 20ms 后除以次数得到平均耗时，单位 ms —— 因为 steady_clock 在
	某些环境下分辨率较粗，单次测量可能读到 0。
	每次排完都用 std::is_sorted 校验结果，避免“排错了所以很快”。
	最后一行 std::sort 作为参照。

	编译（在仓库根目录）：
	  g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I include -finput-charset=UTF-8 practice/sort_compare.cpp -o bin/practice/sort_compare.exe
	或者直接 practice\build.bat（已自动加 -fexec-charset=GBK）。

	预期能看到的：
	  - O(n log n) 的（快排 / 堆排 / 归并 / 基数）随 n 增大远快于 O(n²) 的（插入 / 折半 / 冒泡 / 选择）；
	  - 冒泡 / 插入在“已排序”输入上是 O(n)（提前结束 / 不移动），在“逆序”上是 O(n²)；
	  - “全相等”输入：本实现的 quick_sort（挖坑法）会把所有相等元素压到同一边，
	    退化成 O(n²)；堆排序 / 归并 / 基数不受影响；
	  - 基数排序不比较大小，也不受 Ω(n log n) 下界限制，但 T 必须是非负整数。
*/

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "Sort/Sort.hpp"

typedef void (*SortFn)(int*, size_t);

static void std_sort_wrapper(int* data, size_t n) {
	std::sort(data, data + n);
}

static const struct {
	const char* name;
	SortFn fn;
	const char* complexity;
} kAlgs[] = {
	{ "insert_sort",        insert_sort,        "O(n^2)"     },
	{ "binary_insert_sort", binary_insert_sort, "O(n^2)"     },
	{ "shell_sort",         shell_sort,         "~O(n^1.3)"  },
	{ "bubble_sort",        bubble_sort,        "O(n^2)"     },
	{ "select_sort",        select_sort,        "O(n^2)"     },
	{ "quick_sort",         quick_sort,         "O(n log n)" },
	{ "heap_sort",          heap_sort,          "O(n log n)" },
	{ "merge_sort",         merge_sort,         "O(n log n)" },
	{ "radix_sort",         radix_sort,         "O(d(n+10))" },
	{ "std::sort (参照)",   std_sort_wrapper,   "O(n log n)" },
};

static std::vector<int> make_input(int kind, size_t n, std::mt19937& rng) {
	std::vector<int> a(n);
	const int range = static_cast<int>(n * 10 + 1);
	for (size_t i = 0; i < n; i++) {
		a[i] = static_cast<int>(rng() % static_cast<unsigned>(range));
	}
	if (kind == 1) {
		std::sort(a.begin(), a.end());
	}
	else if (kind == 2) {
		std::sort(a.begin(), a.end());
		for (size_t i = 0; i < n / 2; i++) {
			std::swap(a[i], a[n - 1 - i]);
		}
	}
	else if (kind == 3) {
		for (size_t i = 0; i < n; i++) {
			a[i] = 42;
		}
	}
	return a;
}

// 自适应计时：反复（拷贝输入 + 排序），累计到约 budget_ms 毫秒后取平均，顺便验证有序
static double bench(const SortFn fn, const std::vector<int>& input, double budget_ms) {
	std::vector<int> a;
	int reps = 1;
	double elapsed = 0.0;
	for (;;) {
		const std::chrono::steady_clock::time_point t0 = std::chrono::steady_clock::now();
		for (int r = 0; r < reps; r++) {
			a = input;                               // 每次都从原始输入重新开始
			fn(a.data(), a.size());
		}
		const std::chrono::steady_clock::time_point t1 = std::chrono::steady_clock::now();
		elapsed = std::chrono::duration<double, std::milli>(t1 - t0).count();
		if (!std::is_sorted(a.begin(), a.end())) {
			std::cout << "\n    [错误] 排序结果不正确！\n";
			return -1.0;
		}
		if (elapsed >= budget_ms || reps >= (1 << 20)) {
			break;
		}
		reps *= 2;
	}
	return elapsed / static_cast<double>(reps);
}

int main() {
	std::cout << "==========================================================\n";
	std::cout << "                    排序性能对比\n";
	std::cout << "==========================================================\n";
	std::cout << "单位：毫秒（ms）。每个格子累计计时到约 20ms 后取平均（多次重复、每次重新拷贝输入）\n";

	const char* kind_name[4] = { "随机", "已排序", "逆序", "全相等" };
	const size_t sizes[2] = { 1000, 10000 };
	std::mt19937 rng(20261217u);

	for (int kind = 0; kind < 4; kind++) {
		std::cout << "\n[输入: " << kind_name[kind] << "]\n";
		std::cout << std::left << std::setw(22) << "algorithm"
		          << std::setw(12) << "complexity"
		          << std::setw(14) << "n=1000"
		          << std::setw(14) << "n=10000" << '\n';
		std::cout << std::string(62, '-') << '\n';

		for (size_t a = 0; a < sizeof(kAlgs) / sizeof(kAlgs[0]); a++) {
			std::cout << std::left << std::setw(22) << kAlgs[a].name
			          << std::setw(12) << kAlgs[a].complexity;
			for (int s = 0; s < 2; s++) {
				const std::vector<int> input = make_input(kind, sizes[s], rng);
				const double ms = bench(kAlgs[a].fn, input, 20.0);
				std::cout << std::setw(14) << std::fixed << std::setprecision(4) << ms;
			}
			std::cout << '\n';
		}
	}

	std::cout << "\n结论：\n"
	          << "  - O(n log n) 的四个（快排 / 堆排 / 归并 / 基数）比 O(n^2) 的（插入 / 折半插入 / 冒泡 / 选择）\n"
	          << "    在 n = 10000 时快一到两个数量级；希尔排序介于两者之间。\n"
	          << "  - 已排序输入：插入排序 O(n)（不需移动），冒泡排序因“提前结束”也是 O(n)；\n"
	          << "    逆序输入：插入和冒泡都是最坏 O(n^2)。\n"
	          << "  - 全相等输入：本实现的快排用挖坑法，会把相等元素全压到一边而退化到 O(n^2)；\n"
	          << "    堆排 / 归并 / 基数不受重复元素影响。std::sort 用 Hoare 划分 + 内省堆排兜底，\n"
	          << "    所以在这种输入上仍然很快。\n"
	          << "  - 基数排序不比较大小，但只能用于非负整数；归并排序需要 O(n) 额外空间。\n";
	return 0;
}
