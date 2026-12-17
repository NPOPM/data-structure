#pragma once

#include "Sort.hpp"

// 直接插入排序：把 a[i] 插入到前面已经排好的 a[0..i - 1] 里。
template<typename T>
void insert_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("insert_sort: data mustn't be nullptr");
	}
	for (size_t i = 1; i < n; i++) {  // i 即为当前有序序列的长度
		T temp = data[i];
		size_t j;
		for (j = i; j > 0 && temp < data[j - 1]; j--) {
			data[j] = data[j - 1];
		}
		data[j] = temp;
	}
}

// 折半插入排序：用折半查找找插入位置，减少比较次数。
template<typename T>
void binary_insert_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("binary_insert_sort: data mustn't be nullptr");
	}
	for (size_t i = 1; i < n; i++) {
		size_t left = 0, right = i, mid;  // [left, right)
		T temp = data[i];
		while (left < right) {
			mid = left + (right - left) / 2;
			if (temp < data[mid]) {
				right = mid;
			}
			else {
				left = mid + 1;
			}
		}
		// 此时 left 就是目标插入位置
		for (size_t j = i; j > left; j--) {
			data[j] = data[j - 1];
		}
		data[left] = temp;
	}
}

// 希尔排序：按增量 gap 分组做插入排序，gap 逐次缩小到 1。
template<typename T>
void shell_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("shell_sort: data mustn't be nullptr");
	}
	if (n <= 1) {
		return;
	}
	for (size_t gap = n / 2; gap > 0; gap /= 2) {
		for (size_t start = 0; start < gap; start++) {
			// 内部使用直接插入排序
			for (size_t i = start + gap; i < n; i += gap) {
				T temp = data[i];
				size_t j;
				for (j = i; j >= gap && temp < data[j - gap]; j -= gap) {
					data[j] = data[j - gap];
				}
				data[j] = temp;
			}
		}
	}
}

// 冒泡排序：反复比较相邻元素交换，让大的元素逐步"冒"到后面。
template<typename T>
void bubble_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("bubble_sort: data mustn't be nullptr");
	}
	if (n <= 1) {
		return;
	}
	bool stop_flag = false;
	for (size_t i = 0; !stop_flag && i < n - 1; i++) {
		stop_flag = true;
		for (size_t j = 0; j < n - 1 - i; j++) {
			if (data[j + 1] < data[j]) {
				sort_detail::swap_values(data[j], data[j + 1]);
				stop_flag = false;
			}
		}
	}
}

// 快速排序：选一个基准，把数组分成"小于基准 / 大于基准"两半，再分别递归。
template<typename T>
void quick_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("quick_sort: data mustn't be nullptr");
	}
	if (n <= 1) {
		return;
	}
	sort_detail::quick_sort_range(data, 0, n - 1);
}

// 简单选择排序：每一趟找出剩余部分的最小值，和当前位置交换。
template<typename T>
void select_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("select_sort: data mustn't be nullptr");
	}
	if (n <= 1) {
		return;
	}
	for (size_t i = 0; i < n - 1; i++) {
		size_t min_index = i;
		for (size_t j = i; j < n; j++) {
			if (data[j] < data[min_index]) {
				min_index = j;
			}
		}
		sort_detail::swap_values(data[min_index], data[i]);
	}
}

// 堆排序：把数组建成大根堆，反复把堆顶（最大值）换到末尾并重新调整堆。
template<typename T>
void heap_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("heap_sort: data mustn't be nullptr");
	}
	if (n <= 1) {
		return;
	}

	// 建大根堆
	for (size_t i = n / 2; i > 0; i--) {
		sort_detail::sift_down(data, i - 1, n);
	}

	// 每次将堆顶值换到末尾，然后调整剩下的堆
	for (size_t end = n; end > 1; end--) {
		sort_detail::swap_values(data[0], data[end - 1]);
		sort_detail::sift_down(data, 0, end - 1);
	}
}

// 归并排序：把数组分两半各自排好，再用 O(n) 空间把两半合并。
template<typename T>
void merge_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("merge_sort: data mustn't be nullptr");
	}
	if (n <= 1) {
		return;
	}
	T* buffer = new T[n];
	sort_detail::merge_sort_range(data, buffer, 0, n);
	delete[] buffer;
}

// 基数排序（LSD，最低位优先）：按个位、十位、百位……依次"分配—收集"。
template<typename T>
void radix_sort(T* data, size_t n) {
	if (data == nullptr && n > 0) {
		throw std::invalid_argument("radix_sort: data mustn't be nullptr");
	}
	if (n <= 1) {
		return;
	}

	// 找出数据的最大值
	T max_value = data[0];
	for (size_t i = 1; i < n; i++) {
		if (max_value < data[i]) {
			max_value = data[i];
		}
	}

	T* buffer = new T[n];

	// 逐位做 计数->分配->收集
	for (T exp = 1;; exp *= 10) {  // exp: 1, 10, 100, ...
		size_t count[10] = { 0 };

		// 计数每个桶里的元素个数
		for (size_t i = 0; i < n; i++) {
			count[(data[i] / exp) % 10]++;
		}

		// 计算第 i 个桶的结束位置（前缀和）
		for (size_t i = 1; i < 10; i++) {
			count[i] += count[i - 1];
		}
		// 现在 count[i] 的含义是“从 0 号桶到 i 号桶一共有多少个元素”
		// 桶 i 的元素应该写进 buffer 的 [count[d-1], count[d])

		// 从后往前填入缓冲区
		for (size_t i = n; i > 0; i--) {
			const size_t d = (data[i - 1] / exp) % 10;
			buffer[--count[d]] = data[i - 1];
		}

		// 将 buffer 复制回 data
		for (size_t i = 0; i < n; i++) {
			data[i] = buffer[i];
		}

		// 检测是否已经达到最大值的位数，达到后无需继续处理高位
		if (exp > max_value / 10) {
			break;
		}
	}

	delete[] buffer;
}

// 辅助函数
namespace sort_detail {

	// 交换两个值。
	template<typename T>
	void swap_values(T& a, T& b) {
		T temp = a;
		a = b;
		b = temp;
	}

	// 三数取中：把 data[lo]、data[mid]、data[hi] 的中位数换到 data[lo]。
	template<typename T>
	void move_median_to_front(T* data, size_t lo, size_t mid, size_t hi) {
		// 让 data[lo] <= data[mid] <= data[hi]
		if (data[mid] < data[lo]) {
			swap_values(data[mid], data[lo]);
		}
		if (data[hi] < data[lo]) {
			swap_values(data[hi], data[lo]);
		}
		if (data[hi] < data[mid]) {
			swap_values(data[hi], data[mid]);
		}
		// 现在 data[mid] 是三者的中位数，把它换到 lo
		swap_values(data[mid], data[lo]);
	}

	// 挖坑法划分：[lo, hi] 闭区间，以 data[lo] 为基准值。
	template<typename T>
	size_t partition(T* data, size_t lo, size_t hi) {
		const T pivot = data[lo];
		while (lo < hi) {
			while (lo < hi && !(data[hi] < pivot)) {
				hi--;
			}
			if (lo < hi) {
				data[lo++] = data[hi];
			}
			while (lo < hi && !(pivot < data[lo])) {
				lo++;
			}
			if (lo < hi) {
				data[hi--] = data[lo];
			}
		}
		data[lo] = pivot;
		return lo;
	}

	// 快速排序的递归部分：对 [lo, hi] 闭区间排序。
	template<typename T>
	void quick_sort_range(T* data, size_t lo, size_t hi) {
		if (lo >= hi) {
			return;
		}
		const size_t mid = lo + (hi - lo) / 2;
		// 将 lo mid hi 三个位置的值的中位数换到 lo 位置上
		move_median_to_front(data, lo, mid, hi);
		// 通过挖坑法重排区间 [lo, hi]
		const size_t pos = partition(data, lo, hi);
		if (pos > lo) {
			quick_sort_range(data, lo, pos - 1);
		}
		if (pos < hi) {
			quick_sort_range(data, pos + 1, hi);
		}
	}

	//建堆 / 调整堆：把以 root 为根的子树调整成大根堆。
	template<typename T>
	void sift_down(T* data, size_t root, size_t n) {
		while (true) {
			const size_t left = 2 * root + 1;  // 左孩子的下标
			const size_t right = 2 * root + 2;  // 右孩子的下标
			size_t largest = root;

			if (left < n && data[largest] < data[left]) {
				largest = left;
			}
			if (right < n && data[largest] < data[right]) {
				largest = right;
			}

			// 如果根结点已经不小于两个孩子，结束调整
			if (root == largest) {
				break;
			}

			// 交换 root 和 largest 处的数据，然后将 root 下沉，做下一轮调整
			swap_values(data[root], data[largest]);
			root = largest;
		}
	}

	// 合并两个相邻的有序区间：[lo, mid) 和 [mid, hi) 合并到 [lo, hi)。
	template<typename T>
	void merge_ranges(T* data, T* buffer, size_t lo, size_t mid, size_t hi) {
		size_t i = lo, j = mid, k = lo;
		while (i < mid && j < hi) {
			if (data[j] < data[i]) {
				buffer[k++] = data[j++];
			}
			else {
				buffer[k++] = data[i++];
			}
		}
		while (i < mid) {
			buffer[k++] = data[i++];
		}
		while (j < hi) {
			buffer[k++] = data[j++];
		}
		for (size_t l = lo; l < hi; l++) {
			data[l] = buffer[l];
		}
	}

	// 归并排序的递归部分：对 [lo, hi) 排序。
	template<typename T>
	void merge_sort_range(T* data, T* buffer, size_t lo, size_t hi) {
		if (hi - lo <= 1) {
			return;
		}
		const size_t mid = lo + (hi - lo) / 2;
		merge_sort_range(data, buffer, lo, mid);
		merge_sort_range(data, buffer, mid, hi);
		merge_ranges(data, buffer, lo, mid, hi);
	}
}
