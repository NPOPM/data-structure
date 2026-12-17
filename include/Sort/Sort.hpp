/*
	排序
*/

#pragma once

#include <cstddef>
#include <stdexcept>

/*
	九个排序算法的复杂度与稳定性一览（n 是元素个数，d 是关键字位数，k 是基数）：

	算法            平均         最坏         最好        额外空间   稳定？
	直接插入        O(n^2)       O(n^2)       O(n)        O(1)       稳定
	折半插入        O(n^2)       O(n^2)       O(n log n)* O(1)       稳定
	希尔            O(n^1.3) 左右 O(n^2)       —           O(n)       不稳定
	冒泡            O(n^2)       O(n^2)       O(n)        O(1)       稳定
	快速            O(n log n)   O(n^2)       O(n log n)  O(log n)   不稳定
	简单选择        O(n^2)       O(n^2)       O(n^2)      O(1)       不稳定
	堆              O(n log n)   O(n log n)   O(n log n)  O(1)       不稳定
	归并            O(n log n)   O(n log n)   O(n log n)  O(n)       稳定
	基数            O(d(n+k))    O(d(n+k))    O(d(n+k))   O(n+k)     稳定

	* 折半插入的"最好情况"指比较次数：n 个元素各折半 log n 次，共 O(n log n)；
	  元素移动次数仍然是 O(n^2)。
*/

/**
 * @name 公共函数
 *
 * 所有排序都作用在**一维连续数组**上：`data` 是首地址，`n` 是元素个数。
 * 排序完成后数组升序（按 `T` 的 `operator<` 比较）。
 *
 * 共同的约定：
 *  - n <= 1 时直接返回（空数组、单元素数组不用排）；
 *  - data 为 nullptr 且 n > 0 时抛 std::invalid_argument；
 *  - 除归并排序和基数排序要额外申请临时数组外，其余都是在原数组上原地排；
 *  - 所有函数都不会改变元素的个数（这里也没有个数可言，就是 n 个元素）。
 *
 * @tparam T 元素类型，要求支持 `<`（算术类型、std::string 都可以）；
 *           基数排序额外要求 T 是**非负整型**。
 */

/**
 * @brief 直接插入排序：把 a[i] 插入到前面已经排好的 a[0..i-1] 里。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note 稳定（`data[j] < key` 才后移，相等时不会交换）；最好 O(n)、最坏 O(n²)。
 * @note 已经接近有序时非常快；这也是它成为"小数组/基本有序"首选的原因
 *       （快排的递归到小区间时也常切回插入排序）。
 */
template<typename T>
void insert_sort(T* data, size_t n);

/**
 * @brief 折半插入排序：用折半查找找插入位置，减少比较次数。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note 稳定（用 upper_bound 的语义：找到第一个 **大于** key 的位置，相等元素保持原顺序）。
 * @note 比较次数从 O(n²) 降到 O(n log n)，但元素移动仍然是 O(n²)——所以整体还是 O(n²)。
 */
template<typename T>
void binary_insert_sort(T* data, size_t n);

/**
 * @brief 希尔排序：按增量 gap 分组做插入排序，gap 逐次缩小到 1。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note **不稳定**；平均复杂度约 O(n^1.3)，最坏 O(n^2)（取决于增量序列）。
 * @note 关键在增量序列：常用 n/2, n/4, ..., 1；gap 为 1 时就是普通的插入排序，
 *       但此时数组已经"基本有序"，所以这一步很快。
 */
template<typename T>
void shell_sort(T* data, size_t n);

/**
 * @brief 冒泡排序：反复比较相邻元素交换，让大的元素逐步"冒"到后面。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note 稳定（只交换严格逆序的相邻元素）；最好 O(n)（本趟没有交换就提前结束）、最坏 O(n²)。
 */
template<typename T>
void bubble_sort(T* data, size_t n);

/**
 * @brief 快速排序：选一个基准，把数组分成"小于基准 / 大于基准"两半，再分别递归。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note **不稳定**；平均 O(n log n)，最坏 O(n²)（每次基准都取到最值，比如数组已经有序）。
 * @note 选基准的常见办法：取中间元素 / 三数取中 / 随机，避免最坏情况。
 */
template<typename T>
void quick_sort(T* data, size_t n);

/**
 * @brief 简单选择排序：每一趟找出剩余部分的最小值，和当前位置交换。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note **不稳定**（交换会跨越相等元素）；任何情况都是 O(n²)，但交换次数只有 O(n)。
 */
template<typename T>
void select_sort(T* data, size_t n);

/**
 * @brief 堆排序：把数组建成大根堆，反复把堆顶（最大值）换到末尾并重新调整堆。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note **不稳定**；任何情况都是 O(n log n)，额外空间 O(1)。
 * @note 用 0 下标表示堆：结点 i 的孩子是 2i+1、2i+2，父亲是 (i-1)/2。
 */
template<typename T>
void heap_sort(T* data, size_t n);

/**
 * @brief 归并排序：把数组分两半各自排好，再用 O(n) 空间把两半合并。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note **稳定**；任何情况都是 O(n log n)，但需要 O(n) 的额外数组（本函数内部申请、用完释放）。
 */
template<typename T>
void merge_sort(T* data, size_t n);

/**
 * @brief 基数排序（LSD，最低位优先）：按个位、十位、百位……依次"分配—收集"。
 * @param data 数组首地址。
 * @param n 元素个数。
 * @note **稳定**（分配时按顺序放，收集时按顺序取）；复杂度 O(d(n+10))，d 是最大值的位数。
 * @note 不比较元素大小，所以不受"比较排序下界 Ω(n log n)"的限制。
 * @note 要求 T 是**非负整型**：实现里会用 `x % 10` 和 `x / 10` 逐位取数。
 */
template<typename T>
void radix_sort(T* data, size_t n);

/**
 * @brief 内部辅助函数：不属于对外接口，只给 Sort.inl 里的排序算法用。
 * @note 放在 namespace sort_detail 里，免得和用户的函数、标准库里的名字打架。
 */
namespace sort_detail {

	/**
	 * @brief 交换两个值。
	 * @param a 第一个值。
	 * @param b 第二个值。
	 */
	template<typename T>
	void swap_values(T& a, T& b);

	/**
	 * @brief 三数取中：把 data[lo]、data[mid]、data[hi] 的中位数换到 data[lo]。
	 * @param data 数组首地址。
	 * @param lo 区间左端（闭）。
	 * @param mid 中间位置。
	 * @param hi 区间右端（闭）。
	 * @note 要求 lo <= mid <= hi，区间长度至少 2（长度 1 时直接返回也行）。
	 */
	template<typename T>
	void move_median_to_front(T* data, size_t lo, size_t mid, size_t hi);

	/**
	 * @brief 挖坑法划分：[lo, hi] 闭区间，以 data[lo] 为基准值。
	 * @param data 数组首地址。
	 * @param lo 区间左端（闭）。
	 * @param hi 区间右端（闭）。
	 * @return size_t 基准值最终所在的下标。
	 * @note 返回下标左边都不大于基准、右边都不小于基准（相等的元素可能被分到任一边），
	 *       所以快排不稳定。
	 */
	template<typename T>
	size_t partition(T* data, size_t lo, size_t hi);

	/**
	 * @brief 快速排序的递归部分：对 [lo, hi] 闭区间排序。
	 * @param data 数组首地址。
	 * @param lo 区间左端（闭）。
	 * @param hi 区间右端（闭）。
	 */
	template<typename T>
	void quick_sort_range(T* data, size_t lo, size_t hi);

	/**
	 * @brief 建堆 / 调整堆：把以 root 为根的子树调整成大根堆。
	 * @param data 数组首地址（堆用 0 下标：孩子是 2i+1、2i+2，父亲是 (i-1)/2）。
	 * @param root 子树根的下标。
	 * @param n 堆的元素个数。
	 */
	template<typename T>
	void sift_down(T* data, size_t root, size_t n);

	/**
	 * @brief 合并两个相邻的有序区间：[lo, mid) 和 [mid, hi) 合并到 [lo, hi)。
	 * @param data 数组首地址。
	 * @param buffer 临时数组，长度至少为 n。
	 * @param lo 第一段起点（含）。
	 * @param mid 第一段终点 / 第二段起点。
	 * @param hi 第二段终点（不含）。
	 * @note 相等时优先取左半边，保证归并稳定。
	 */
	template<typename T>
	void merge_ranges(T* data, T* buffer, size_t lo, size_t mid, size_t hi);

	/**
	 * @brief 归并排序的递归部分：对 [lo, hi) 排序。
	 * @param data 数组首地址。
	 * @param buffer 临时数组，长度至少为 n。
	 * @param lo 区间左端（含）。
	 * @param hi 区间右端（不含）。
	 */
	template<typename T>
	void merge_sort_range(T* data, T* buffer, size_t lo, size_t hi);
}

#include "Sort.inl"
