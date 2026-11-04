#pragma once

#include "SequentialString.hpp"

// 构造一个空串，分配指定容量的存储空间。
SequentialString::SequentialString(size_t string_capacity)
	: capacity_(string_capacity), size_(0), data_(new char[string_capacity]) {

}

// 用 C 字符串构造，串长和容量都等于 strlen(text)。
SequentialString::SequentialString(const char* text)
	: capacity_(std::strlen(text)), size_(capacity_), data_(new char[capacity_]) {
	// 将 text 的内容复制到 data_
	for (size_t i = 0; i < size_; i++) {
		data_[i] = text[i];
	}
}

// 用一段字符构造，串长和容量都直接取 count。
SequentialString::SequentialString(const char* text, size_t count)
	: capacity_(count), size_(count), data_(new char[count]) {
	for (size_t i = 0; i < count; i++) {
		data_[i] = text[i];
	}
}

// 析构串，释放动态数组内存。
SequentialString::~SequentialString() {
	delete[] data_;
}

// 拷贝构造，深拷贝另一个串的全部字符。
SequentialString::SequentialString(const SequentialString& other)
	: capacity_(other.capacity_), size_(other.size_), data_(new char[other.capacity_]) {
	for (size_t i = 0; i < size_; i++) {
		data_[i] = other.data_[i];
	}
}

// 拷贝赋值，深拷贝另一个串的内容。
SequentialString& SequentialString::operator=(const SequentialString& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	char* new_arr = new char[other.capacity_];
	for (size_t i = 0; i < other.size_; i++) {
		new_arr[i] = other.data_[i];
	}

	delete[] data_;
	data_ = new_arr;

	capacity_ = other.capacity_;
	size_ = other.size_;

	return *this;
}

// 判断串是否为空串。
bool SequentialString::empty() const {
	return size_ == 0;
}

// 获取串长（字符个数，也就是字节数）。
size_t SequentialString::size() const {
	return size_;
}

// 获取串的最大容量。
size_t SequentialString::capacity() const {
	return capacity_;
}

// 清空串，将串长置为 0（不释放内存）。
void SequentialString::clear() {
	size_ = 0;
}

// 带越界检查的访问字符。
char& SequentialString::at(size_t index) {
	if (index >= size_) {
		throw std::out_of_range("SequentialString::at: index out of range");
	}
	return data_[index];
}

// 带越界检查的访问字符（const 版本）。
const char& SequentialString::at(size_t index) const {
	if (index >= size_) {
		throw std::out_of_range("SequentialString::at: index out of range");
	}
	return data_[index];
}

// 不带越界检查的访问字符。
char& SequentialString::operator[](size_t index) {
	return data_[index];
}

// 不带越界检查的访问字符（const 版本）。
const char& SequentialString::operator[](size_t index) const {
	return data_[index];
}

// 判断两个串是否完全相等，O(n)。
bool SequentialString::equals(const SequentialString& other) const {
	// 首先比较两串的长度
	if (size_ != other.size_) {
		return false;
	}

	// 逐个比较两串的字符
	for (size_t i = 0; i < size_; i++) {
		if (data_[i] != other.data_[i]) {
			return false;
		}
	}
	return true;
}

// 按字典序比较两个串，O(n)。
int SequentialString::compare(const SequentialString& other) const {
	// 计算两个串较短的那个的长度，并确定较短的串是哪个
	size_t len_min;
	int flag;  // -1 表示 this 较短，0 表示二者一样长，1 表示 other 较短
	if (size_ > other.size_) {
		len_min = other.size_;
		flag = 1;
	}
	else if (size_ < other.size_) {
		len_min = size_;
		flag = -1;
	}
	else {
		len_min = size_;
		flag = 0;
	}

	// 逐个比较两串的字符
	for (size_t i = 0; i < len_min; i++) {
		unsigned char this_char = static_cast<unsigned char>(data_[i]);
		unsigned char other_char = static_cast<unsigned char>(other.data_[i]);
		if (this_char > other_char) {
			return 1;
		}
		else if (this_char < other_char) {
			return -1;
		}
	}

	return flag;
}

// 判断两个串是否相等。
bool SequentialString::operator==(const SequentialString& other) const {
	return this->equals(other);
}

// 判断两个串是否不相等。
bool SequentialString::operator!=(const SequentialString& other) const {
	return !this->equals(other);
}

//查找子串第一次出现的位置。
int32_t SequentialString::find(const SequentialString& target, Strategy strategy) const {
	if (strategy == Strategy::Naive) {
		return this->find_naive(target);
	}
	if (strategy == Strategy::Kmp) {
		return this->find_kmp(target);
	}

	// Automatic
	// 模式串很短时朴素更快，因为可以省掉 nextval 的分配
	return target.size_ <= 4 ? this->find_naive(target) : this->find_kmp(target);
}

// 查找字符第一次出现的位置，O(n)。
int32_t SequentialString::find(char ch) const {
	for (size_t i = 0; i < size_; i++) {
		if (data_[i] == ch) {
			return static_cast<int32_t>(i);
		}
	}
	return -1;
}

// 求子串，返回一个新串（容量取实际取到的字符个数）。
SequentialString SequentialString::substr(size_t pos, size_t count) const {
	// 检测 pos 是否越界
	if (pos > size_) {
		throw std::out_of_range("SequentialString::substr: pos out of range");
	}

	// 计算真实的字串长度
	size_t real_len = count < size_ - pos ? count : size_ - pos;

	SequentialString result(real_len);
	for (size_t i = 0; i < real_len; i++) {
		result.data_[i] = data_[pos + i];
	}
	result.size_ = real_len;
	return result;
}

// 连接串，把 other 追加到当前串的末尾，O(m)。
bool SequentialString::concat(const SequentialString& other) {
	// 检测空间是否足够
	if (size_ + other.size_ > capacity_) {
		return false;
	}

	for (size_t i = 0; i < other.size_; i++) {
		data_[size_ + i] = other.data_[i];
	}
	size_ += other.size_;
	return true;
}

// 插入子串，把 other 插到下标 pos 处，其后字符统一后移，O(n + m)。
bool SequentialString::insert(size_t pos, const SequentialString& other) {
	// 检测 pos 是否越界，空间是否足够
	if (pos > size_ || size_ + other.size_ > capacity_) {
		return false;
	}

	// 把 this 的 pos 及之后的元素后移
	for (size_t i = size_; i > pos; i--) {
		data_[other.size_ + i - 1] = data_[i - 1];
	}

	// 把 other 复制到 this 的相应位置
	for (size_t i = 0; i < other.size_; i++) {
		data_[pos + i] = other.data_[i];
	}

	size_ += other.size_;
	return true;
}

// 删除子串，从下标 pos 起删除 count 个字符，其后字符统一前移，O(n)。
bool SequentialString::erase(size_t pos, size_t count) {
	// 检测 pos 是否越界
	if (pos >= size_) {
		return false;
	}

	// 计算真实的删除字符数
	size_t real_count = count < size_ - pos ? count : size_ - pos;

	for (size_t i = pos + real_count; i < size_; i++) {
		data_[i - real_count] = data_[i];
	}
	size_ -= real_count;
	return true;
}

// 替换子串，把所有出现的 target 都换成 replacement，O(n + m)。
bool SequentialString::replace(const SequentialString& target, const SequentialString& replacement) {
	// 检测 target 的长度是否为0
	if (target.size_ == 0) {
		return false;
	}

	// 计算 this 和 target 的长度
	const int m = static_cast<int>(target.size_);  // 子串长度
	const size_t n = size_;  // 主串长度

	// 构造 nextval
	int* nextval = build_nextval(target);

	// 构造缓冲区并进行匹配
	char* buffer = new char[capacity_ > 0 ? capacity_ : 1];
	size_t out = 0, i = 0;
	int j = 0;
	bool replaced = false, ok_flag = true;
	while (i < n) {
		if (j == -1) {
			if (out == capacity_) {
				ok_flag = false;
				break;
			}
			buffer[out++] = data_[i++];
			j = 0;
			continue;
		}
		if (data_[i] == target.data_[j]) {
			if (out == capacity_) {
				ok_flag = false;
				break;
			}
			buffer[out++] = data_[i++];
			j++;
			if (j == m) {
				out -= static_cast<size_t>(m);
				if (out + replacement.size_ > capacity_) {
					ok_flag = false;
					break;
				}
				for (size_t k = 0; k < replacement.size_; k++) {
					buffer[out++] = replacement.data_[k];
				}
				j = 0;
				replaced = true;
			}
		}
		else if (j == 0) {
			if (out == capacity_) {
				ok_flag = false;
				break;
			}
			buffer[out++] = data_[i++];
		}
		else {
			j = nextval[j];
		}
	}

	delete[] nextval;
	if (!ok_flag) {
		delete[] buffer;
		return false;
	}
	if (!replaced) {
		delete[] buffer;
		return true;
	}
	delete[] data_;
	data_ = buffer;
	size_ = out;
	return true;
}

// 打印串（调试用），输出形如 "abc"；空串输出 ""。
void SequentialString::print() const {
	std::cout << "\"";
	for (size_t i = 0; i < size_; i++) {
		std::cout << data_[i];
	}
	std::cout << "\"\n";
}

// 朴素查找（暴力匹配），O(n * m)，不分配额外内存。
int32_t SequentialString::find_naive(const SequentialString& target) const {
	if (target.size_ == 0) {
		return 0;
	}
	if (target.size_ > size_) {
		return -1;
	}

	const size_t n = size_, m = target.size_;
	for (size_t i = 0; i + m <= n; i++) {
		size_t j = 0;
		while (j < m && data_[i + j] == target.data_[j]) {
			j++;
		}
		if (j == m) {
			return static_cast<int32_t>(i);
		}
	}
	return -1;
}

// KMP 查找，O(n + m)，额外占用 m 个 int 的 nextval 表。
int32_t SequentialString::find_kmp(const SequentialString& target) const {
	// 检测 target 串的长度
	if (target.size_ == 0) {
		return 0;
	}
	if (target.size_ > size_) {
		return -1;
	}

	// 构造 nextval
	const int m = static_cast<int>(target.size_);  // 子串长度
	const int n = static_cast<int>(size_);  // 主串长度
	int* nextval = build_nextval(target);

	// 匹配
	int i = 0, j = 0;
	while (i < n && j < m) {
		if (j == -1 || data_[i] == target.data_[j]) {
			i++;
			j++;
		}
		else {
			j = nextval[j];
		}
	}

	// 计算结果并释放 nextval
	const int32_t result = j == m ? static_cast<int32_t>(i - m) : -1;
	delete[] nextval;
	return result;
}

// 构造 KMP 的 nextval 表，O(m)。
int* SequentialString::build_nextval(const SequentialString& target) {
	const int m = static_cast<int>(target.size_);
	int* nextval = new int[m];
	nextval[0] = -1;
	int p = 0, q = -1;
	while (p < m - 1) {
		if (q == -1 || target.data_[p] == target.data_[q]) {
			p++;
			q++;
			if (q == -1 || target.data_[p] != target.data_[q]) {
				nextval[p] = q;
			}
			else {
				nextval[p] = nextval[q];
			}
		}
		else {
			q = nextval[q];
		}
	}
	return nextval;
}
