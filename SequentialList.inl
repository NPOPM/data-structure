#pragma once

#include "SequentialList.hpp"

// 构造顺序表，分配指定容量的存储空间。
template<typename T>
SequentialList<T>::SequentialList(size_t list_size)
	: capacity_(list_size), size_(0), arr_(new T[list_size]) {

}

// 析构顺序表，释放动态数组内存。
template<typename T>
SequentialList<T>::~SequentialList() {
	delete[] arr_;
}

// 拷贝构造，深拷贝另一个顺序表。
template<typename T>
SequentialList<T>::SequentialList(const SequentialList& other)
	: capacity_(other.capacity_), size_(other.size_), arr_(new T[other.capacity_]) {
	for (size_t i = 0; i < other.size_; i++) {
		arr_[i] = other.arr_[i];
	}
}

// 拷贝赋值，深拷贝另一个顺序表的内容。
template<typename T>
SequentialList<T>& SequentialList<T>::operator=(const SequentialList& other) {
	// 自赋值检查
	if (this == &other) {
		return *this;
	}

	// 分配新内存，并将other内的值赋给this
	T* new_arr = new T[other.capacity_];
	for (size_t i = 0; i < other.size_; i++) {
		new_arr[i] = other.arr_[i];
	}

	//释放旧内存，然后将arr_指向新的内存
	delete[] arr_;
	arr_ = new_arr;

	capacity_ = other.capacity_;
	size_ = other.size_;

	return *this;
}

// 判断顺序表是否为空。
template<typename T>
bool SequentialList<T>::empty() const {
	if (size_ == 0) {
		return true;
	}
	else {
		return false;
	}
}

// 判断顺序表是否已满。
template<typename T>
bool SequentialList<T>::full() const {
	if (size_ == capacity_) {
		return true;
	}
	else {
		return false;
	}
}

// 获取顺序表当前长度。
template<typename T>
size_t SequentialList<T>::size() const {
	return size_;
}

// 获取顺序表最大容量。
template<typename T>
size_t SequentialList<T>::capacity() const {
	return capacity_;
}

// 清空顺序表，将当前长度置为 0（不释放内存）。
template<typename T>
void SequentialList<T>::clear() {
	size_ = 0;
}

// 带越界检查的访问元素。
template<typename T>
T& SequentialList<T>::at(size_t index) {
	// 越界检查，越界抛异常
	if (index >= size_) {
		throw std::out_of_range("SequentialList::at: index out of range");
	}

	return arr_[index];
}

// 带越界检查的访问元素（const 版本）。
template<typename T>
const T& SequentialList<T>::at(size_t index) const {
	// 越界检查，越界抛异常
	if (index >= size_) {
		throw std::out_of_range("SequentialList::at: index out of range");
	}

	return arr_[index];
}

// 不带越界检查的访问元素。
template<typename T>
T& SequentialList<T>::operator[](size_t index) {
	return arr_[index];
}

// 不带越界检查的访问元素（const 版本）。
template<typename T>
const T& SequentialList<T>::operator[](size_t index) const {
	return arr_[index];
}

// 查找指定值的第一个匹配项。
template<typename T>
int32_t SequentialList<T>::find(const T& target) const {
	for (size_t i = 0; i < size_; i++) {
		if (arr_[i] == target) {
			return static_cast<int32_t>(i);
		}
	}
	return -1;
}

// 在顺序表尾部插入一个元素。
template<typename T>
bool SequentialList<T>::push_back(const T& value) {
	// 如果顺序表已满，插入失败
	if (size_ == capacity_) {
		return false;
	}
	// 将value插入arr_末尾
	arr_[size_] = value;

	size_++;
	return true;
}

// 在指定下标位置插入一个元素，其后元素统一后移。
template<typename T>
bool SequentialList<T>::insert(size_t index, const T& value) {
	// 如果顺序表已满，或者index越界，则插入失败
	if (size_ == capacity_ || index > size_) {
		return false;
	}

	//将下标index及后面的元素后移一位
	for (size_t i = size_; i > index; i--) {
		arr_[i] = arr_[i - 1];
	}
	//将下标index的元素赋值为value
	arr_[index] = value;

	size_++;
	return true;
}

// 删除尾部元素。
template<typename T>
bool SequentialList<T>::pop_back() {
	// 如果顺序表为空，删除失败
	if (size_ == 0) {
		return false;
	}
	size_--;
	return true;
}

// 删除指定下标的元素，其后元素统一前移。
template<typename T>
bool SequentialList<T>::erase(size_t index) {
	// 如果顺序表为空，或index不合法，删除失败
	// index合法范围 [0, size())
	if (size_ == 0 || index >= size_) {
		return false;
	}

	//将下标index+1及之后的元素往前移一位
	for (size_t i = index + 1; i < size_; i++) {
		arr_[i - 1] = arr_[i];
	}
	size_--;
	return true;
}

// 打印顺序表所有元素（调试用）。
template<typename T>
void SequentialList<T>::print() const {
	std::cout << '[';
	for (size_t i = 0; i < size_; i++) {
		std::cout << arr_[i];
		if (i + 1 < size_) {
			std::cout << ", ";
		}
	}
	std::cout << "]\n";
}