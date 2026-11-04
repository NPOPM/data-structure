#pragma once

#include "SparseMatrix.hpp"

// 二分查找 (row, col) 应该插入的位置，O(log n)。
template<typename T>
size_t SparseMatrix<T>::lower_bound(size_t row, size_t col) const {
	size_t left = 0, right = count_;
	while (left < right) {
		size_t mid = left + (right - left) / 2;
		if (data_[mid].row_ < row || (data_[mid].row_ == row && data_[mid].col_ < col)) {
			left = mid + 1;
		}
		else {
			right = mid;
		}
	}  // 循环结束时，left == right，此时 left 即为所求位置
	return left;
}

// 普通转置，O(cols * count)。
template<typename T>
SparseMatrix<T> SparseMatrix<T>::transpose_naive() const {
	SparseMatrix result(cols_, rows_, count_);
	for (size_t i = 0; i < cols_; i++) {
		for (size_t j = 0; j < count_; j++) {
			if (data_[j].col_ == i) {
				result.append(i, data_[j].row_, data_[j].value_);
			}
		}
	}
	return result;
}

// 快速转置，O(cols + count)。
template<typename T>
SparseMatrix<T> SparseMatrix<T>::transpose_fast() const {
	SparseMatrix result(cols_, rows_, count_);
	if (count_ == 0) {
		return result;
	}

	size_t* num = new size_t[cols_]();
	for (size_t i = 0; i < count_; i++) {
		num[data_[i].col_]++;
	}

	size_t* cpot = new size_t[cols_];
	size_t acc = 0;
	for (size_t i = 0; i < cols_; i++) {
		cpot[i] = acc;
		acc += num[i];
	}

	for (size_t i = 0; i < count_; i++) {
		size_t c = data_[i].col_;
		result.data_[cpot[c]++] = Triple(c, data_[i].row_, data_[i].value_);
	}
	result.count_ = count_;

	delete[] num;
	delete[] cpot;
	return result;
}

// 交换 + 排序版转置，O(count log count)，第三种转置实现。
template<typename T>
SparseMatrix<T> SparseMatrix<T>::transpose_sort() const {
	SparseMatrix result(cols_, rows_, count_);

	// 交换 row_ 和 col_
	for (size_t i = 0; i < count_; i++) {
		result.data_[i] = Triple(data_[i].col_, data_[i].row_, data_[i].value_);
	}
	result.count_ = count_;

	// 按照新的(row, col)做自底向上归并排序
	Triple* temp = new Triple[count_ > 0 ? count_ : 1];
	for (size_t width = 1; width < count_; width *= 2) {
		for (size_t lo = 0; lo < count_; lo += 2 * width) {
			size_t mid = lo + width < count_ ? lo + width : count_;
			size_t hi = lo + 2 * width < count_ ? lo + 2 * width : count_;
			size_t i = lo, j = mid, k = lo;
			while (i < mid && j < hi) {
				const bool j_first = result.data_[j].row_ < result.data_[i].row_
					|| (result.data_[j].row_ == result.data_[i].row_
						&& result.data_[j].col_ < result.data_[i].col_);
				temp[k++] = j_first ? result.data_[j++] : result.data_[i++];
			}
			while (i < mid) {
				temp[k++] = result.data_[i++];
			}
			while (j < hi) {
				temp[k++] = result.data_[j++];
			}
		}
		for (size_t i = 0; i < count_; i++) {
			result.data_[i] = temp[i];
		}
	}
	delete[] temp;
	return result;
}

// 检查行列下标是否在矩阵范围内。
template<typename T>
bool SparseMatrix<T>::check_index(size_t row, size_t col) const {
	return row >= rows_ || col >= cols_;
}

// 构造一个空矩阵（没有非零元素）。
template<typename T>
SparseMatrix<T>::SparseMatrix(size_t rows, size_t cols, size_t capacity)
	: rows_(rows), cols_(cols), count_(0), capacity_(capacity), data_(new Triple[capacity]) {

}

// 从稠密二维数组构造，自动抽出其中的非零元素。
template<typename T>
SparseMatrix<T>::SparseMatrix(const T* dense, size_t rows, size_t cols)
	: rows_(rows), cols_(cols), count_(0), capacity_(0), data_(nullptr) {
	// 构造缓冲区，将稠密矩阵的非零元素的三元组存入缓冲区
	Triple* buffer = new Triple[rows * cols];
	for (size_t i = 0; i < rows; i++) {
		for (size_t j = 0; j < cols; j++) {
			if (dense[i * cols + j] != T()) {
				buffer[count_] = Triple(i, j, dense[i * cols + j]);
				count_++;
			}
		}
	}

	capacity_ = count_;
	data_ = new Triple[capacity_];
	for (size_t i = 0; i < count_; i++) {
		data_[i] = buffer[i];
	}

	delete[] buffer;
}

// 析构矩阵，释放三元组数组内存。
template<typename T>
SparseMatrix<T>::~SparseMatrix() {
	delete[] data_;
}

// 拷贝构造，深拷贝另一个稀疏矩阵的三元组。
template<typename T>
SparseMatrix<T>::SparseMatrix(const SparseMatrix& other)
	: rows_(other.rows_), cols_(other.cols_), count_(other.count_), capacity_(other.capacity_), data_(new Triple[capacity_]) {
	for (size_t i = 0; i < count_; i++) {
		data_[i] = other.data_[i];
	}
}

// 拷贝赋值，深拷贝另一个稀疏矩阵的内容。
template<typename T>
SparseMatrix<T>& SparseMatrix<T>::operator=(const SparseMatrix<T>& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	Triple* new_arr = new Triple[other.capacity_];
	for (size_t i = 0; i < other.count_; i++) {
		new_arr[i] = other.data_[i];
	}

	delete[] data_;
	data_ = new_arr;

	rows_ = other.rows_;
	cols_ = other.cols_;
	capacity_ = other.capacity_;
	count_ = other.count_;

	return *this;
}

// 获取矩阵的行数。
template<typename T>
size_t SparseMatrix<T>::rows() const {
	return rows_;
}

// 获取矩阵的列数。
template<typename T>
size_t SparseMatrix<T>::cols() const {
	return cols_;
}

// 获取非零元素的个数。
template<typename T>
size_t SparseMatrix<T>::count() const {
	return count_;
}

// 获取非零元素个数的上限。
template<typename T>
size_t SparseMatrix<T>::capacity() const {
	return capacity_;
}

// 判断矩阵里是否没有非零元素。
template<typename T>
bool SparseMatrix<T>::empty() const {
	return count_ == 0;
}

// 清空矩阵，把所有非零元素删掉（不释放内存）。
template<typename T>
void SparseMatrix<T>::clear() {
	count_ = 0;
}

// 读取指定位置的元素，O(log n)。
template<typename T>
T SparseMatrix<T>::get(size_t row, size_t col) const {
	if (this->check_index(row, col)) {
		throw std::out_of_range("SparseMatrix::get: row or col out of range");
	}
	size_t index = this->lower_bound(row, col);
	if (index < count_ && data_[index].row_ == row && data_[index].col_ == col) {
		return data_[index].value_;
	}
	return T();
}

// 给指定位置赋值，O(n)。
template<typename T>
bool SparseMatrix<T>::set(size_t row, size_t col, const T& value) {
	if (this->check_index(row, col)) {
		throw std::out_of_range("SparseMatrix::set: row or col out of range");
	}
	size_t index = this->lower_bound(row, col);
	const bool found = index < count_ && data_[index].row_ == row && data_[index].col_ == col;

	// 如果 value 值为0
	if (value == T()) {
		// 如果对应位置当前值不为0
		if (found) {
			// 删除对应位置的三元组
			for (size_t i = index + 1; i < count_; i++) {
				data_[i - 1] = data_[i];
			}
			count_--;
		}
		// 如果对应位置当前值为0，不做任何操作
	}
	// 如果 value 值不为0
	else {
		// 如果对应位置当前值不为0
		if (found) {
			// 更改对应位置三元组的 value_
			data_[index].value_ = value;
		}
		// 如果对应位置当前值为0
		else {
			// 检测当前是否已满
			if (count_ == capacity_) {
				return false;
			}
			// 构造新的三元组并插入
			for (size_t i = count_; i > index; i--) {
				data_[i] = data_[i - 1];
			}
			data_[index] = Triple(row, col, value);
			count_++;
		}
	}

	return true;
}

// 按行优先顺序在末尾追加一个非零元素，O(1)。
template<typename T>
void SparseMatrix<T>::append(size_t row, size_t col, const T& value) {
	// 检查 row 和 col 是否越界
	if (this->check_index(row, col)) {
		throw std::out_of_range("SparseMatrix::append: row or col out of range");
	}

	// 检查 value 是否为零
	if (value == T()) {
		throw std::invalid_argument("SparseMatrix::append: value must be non-zero");
	}

	// 检查容量是否已满
	if (count_ == capacity_) {
		throw std::length_error("SparseMatrix::append: capacity exceeded");
	}

	// 检查顺序是否正确
	if (count_ > 0) {
		const Triple& last = data_[count_ - 1];
		if (row < last.row_ || (row == last.row_ && col <= last.col_)) {
			throw std::logic_error("SparseMatrix::append: triple out of order");
		}
	}

	data_[count_++] = Triple(row, col, value);
}

// 转置矩阵。
template<typename T>
SparseMatrix<T> SparseMatrix<T>::transpose(Strategy strategy) const {
	switch (strategy) {
	case Strategy::Naive:
		return this->transpose_naive();
	case Strategy::Fast:
		return this->transpose_fast();
	case Strategy::Sort:
		return this->transpose_sort();
	case Strategy::Automatic:
		break;
	}

	// Automatic
	// 对于零矩阵，哪种都快
	if (count_ == 0) {
		return this->transpose_naive();
	}
	// 如果列数很少，省去分配临时数组
	if (cols_ <= 8) {
		return this->transpose_naive();
	}
	// 如果宽且稀
	if (cols_ / 8 > count_) {
		return this->transpose_sort();
	}
	// 常见情况
	return this->transpose_fast();
}

// 矩阵加法，O(count1 + count2)。
template<typename T>
SparseMatrix<T> SparseMatrix<T>::add(const SparseMatrix<T>& other) const {
	// 检测两矩阵的行数列数是否相同
	if (rows_ != other.rows_ || cols_ != other.cols_) {
		throw std::invalid_argument("SparseMatrix::add: dimension mismatch");
	}

	SparseMatrix result(rows_, cols_, count_ + other.count_);

	// 两边都还有元素时，按照(row, col)归并
	size_t i = 0, j = 0;
	while (i < count_ && j < other.count_) {
		const bool this_first = data_[i].row_ < other.data_[j].row_ || (data_[i].row_ == other.data_[j].row_ && data_[i].col_ < other.data_[j].col_);
		const bool other_first = other.data_[j].row_ < data_[i].row_ || (other.data_[j].row_ == data_[i].row_ && other.data_[j].col_ < data_[i].col_);
		if (this_first) {
			result.append(data_[i].row_, data_[i].col_, data_[i].value_);
			i++;
		}
		else if (other_first) {
			result.append(other.data_[j].row_, other.data_[j].col_, other.data_[j].value_);
			j++;
		}
		else {
			// 位置相同
			const T sum = data_[i].value_ + other.data_[j].value_;
			// 计算的和也有可能为0
			if (!(sum == T())) {
				result.append(data_[i].row_, data_[i].col_, sum);
			}
			i++;
			j++;
		}
	}
	// 剩下的一边整个搬过去
	while (i < count_) {
		result.append(data_[i].row_, data_[i].col_, data_[i].value_);
		i++;
	}
	while (j < other.count_) {
		result.append(other.data_[j].row_, other.data_[j].col_, other.data_[j].value_);
		j++;
	}

	return result;
}

// 矩阵乘法，O(count1 * count2 + rows * other.cols)。
template<typename T>
SparseMatrix<T> SparseMatrix<T>::multiply(const SparseMatrix<T>& other) const {
	// 检测两矩阵的 size 是否符合矩阵乘的要求
	if (cols_ != other.rows_) {
		throw std::invalid_argument("SparseMatrix::multiply: dimension mismatch");
	}

	// 构造稠密累加数组
	const size_t n = rows_ * other.cols_;
	T* acc = new T[n]();

	// 配对累加
	for (size_t i = 0; i < count_; i++) {
		for (size_t j = 0; j < other.count_; j++) {
			if (data_[i].col_ != other.data_[j].row_) {
				continue;
			}
			const size_t index = data_[i].row_ * other.cols_ + other.data_[j].col_;
			acc[index] += data_[i].value_ * other.data_[j].value_;
		}
	}

	// 将稠密矩阵转成三元组顺序表
	size_t capacity = 0;
	for (size_t i = 0; i < n; i++) {
		if (acc[i] != T()) {
			capacity++;
		}
	}
	SparseMatrix result(rows_, other.cols_, capacity);
	for (size_t i = 0; i < rows_; i++) {
		for (size_t j = 0; j < other.cols_; j++) {
			const T& value = acc[i * other.cols_ + j];
			if (value != T()) {
				result.append(i, j, value);
			}
		}
	}

	delete[] acc;
	return result;
}

// 打印三元组列表（调试用），形如 [(0,1,5), (1,2,3)]。
template<typename T>
void SparseMatrix<T>::print() const {
	std::cout << '[';
	for (size_t i = 0; i < count_; i++) {
		std::cout << '(' << data_[i].row_ << ',' << data_[i].col_ << ',' << data_[i].value_ << ')';
		if (i < count_ - 1) {
			std::cout << ", ";
		}
	}
	std::cout << "]\n";
}

// 按完整网格打印矩阵（调试用），每行一行，元素之间用空格分隔。
template<typename T>
void SparseMatrix<T>::print_grid() const {
	size_t width = 0;
	for (size_t i = 0; i < rows_; i++) {
		for (size_t j = 0; j < cols_; j++) {
			std::ostringstream oss;
			oss << get(i, j);
			if (oss.str().size() > width) {
				width = oss.str().size();
			}
		}
	}

	for (size_t i = 0; i < rows_; i++) {
		std::cout << '[';
		for (size_t j = 0; j < cols_; j++) {
			std::cout << ' ' << std::setw(static_cast<int>(width)) << get(i, j);
		}
		std::cout << " ]\n";
	}
}
