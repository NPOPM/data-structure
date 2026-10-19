#pragma once

#include "SequentialStack.hpp"

// 构造顺序栈，分配指定容量的存储空间。
template<typename T>
SequentialStack<T>::SequentialStack(size_t stack_size)
	: capacity_(stack_size), size_(0), arr_(new T[stack_size]) {

}

// 析构顺序栈，释放动态数组内存。
template<typename T>
SequentialStack<T>::~SequentialStack() {
	delete[] arr_;
}

// 拷贝构造，深拷贝另一个顺序栈。
template<typename T>
SequentialStack<T>::SequentialStack(const SequentialStack& other)
	: capacity_(other.capacity_), size_(other.size_), arr_(new T[other.capacity_]) {
	for (size_t i = 0; i < other.size_; i++) {
		arr_[i] = other.arr_[i];
	}
}

// 拷贝赋值，深拷贝另一个顺序栈的内容。
template<typename T>
SequentialStack<T>& SequentialStack<T>::operator=(const SequentialStack& other) {
	// 自赋值检查
	if (this == &other) {
		return *this;
	}

	// 分配新内存，然后将other的值赋给this
	T* new_arr = new T[other.capacity_];
	for (size_t i = 0; i < other.size_; i++) {
		new_arr[i] = other.arr_[i];
	}

	// 释放旧内存，然后将arr_指向新的内存
	delete[] arr_;
	arr_ = new_arr;

	capacity_ = other.capacity_;
	size_ = other.size_;

	return *this;
}

// 判断栈是否为空。
template<typename T>
bool SequentialStack<T>::empty() const {
	if (size_ == 0) {
		return true;
	}
	return false;
}

// 判断栈是否已满。
template<typename T>
bool SequentialStack<T>::full() const {
	if (capacity_ == size_) {
		return true;
	}
	return false;
}

// 获取栈中当前元素个数。
template<typename T>
size_t SequentialStack<T>::size() const {
	return size_;
}

// 获取栈的最大容量。
template<typename T>
size_t SequentialStack<T>::capacity() const {
	return capacity_;
}

// 清空栈，将元素个数置为 0（不释放内存）。
template<typename T>
void SequentialStack<T>::clear() {
	size_ = 0;
}

// 压栈，把元素放到栈顶。
template<typename T>
bool SequentialStack<T>::push(const T& value) {
	// 若栈已满，压栈失败
	if (size_ == capacity_) {
		return false;
	}

	// 压栈
	arr_[size_] = value;
	size_++;
	return true;
}

// 弹栈，删除栈顶元素。
template<typename T>
bool SequentialStack<T>::pop() {
	// 若栈为空，弹栈失败
	if (size_ == 0) {
		return false;
	}

	// 弹栈
	size_--;
	return true;
}

// 访问栈顶元素。
template<typename T>
T& SequentialStack<T>::top() {
	// 若栈为空，抛异常
	if (size_ == 0) {
		throw std::out_of_range("SequentialStack::top: empty stack");
	}

	// 返回栈顶元素
	return arr_[size_ - 1];
}

// 访问栈顶元素（const 版本）。
template<typename T>
const T& SequentialStack<T>::top() const {
	// 若栈为空，抛异常
	if (size_ == 0) {
		throw std::out_of_range("SequentialStack::top: empty stack");
	}

	//返回栈顶元素
	return arr_[size_ - 1];
}

// 打印栈中所有元素（调试用），从栈底到栈顶。
template<typename T>
void SequentialStack<T>::print() const {
	std::cout << '[';
	for (size_t i = 0; i < size_; i++) {
		std::cout << arr_[i];
		if (i < size_ - 1) {
			std::cout << ", ";
		}
	}
	std::cout << "]\n";
}