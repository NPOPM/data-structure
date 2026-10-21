#pragma once

#include "CircularQueue.hpp"

// 构造一个空队列，分配指定容量的存储空间。
template<typename T>
CircularQueue<T>::CircularQueue(size_t queue_size)
	: capacity_(queue_size), front_(0), size_(0), arr_(new T[queue_size]) {

}

// 析构队列，释放动态数组内存。
template<typename T>
CircularQueue<T>::~CircularQueue() {
	delete[] arr_;
}

// 拷贝构造，深拷贝另一个循环队列。
template<typename T>
CircularQueue<T>::CircularQueue(const CircularQueue& other)
	: capacity_(other.capacity_), front_(other.front_), size_(other.size_), arr_(new T[capacity_]) {
	for (size_t i = 0; i < capacity_; i++) {
		arr_[i] = other.arr_[i];
	}
}

// 拷贝赋值，深拷贝另一个循环队列的内容。
template<typename T>
CircularQueue<T>& CircularQueue<T>::operator=(const CircularQueue& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	// 分配新内存，然后将other的值赋给this
	T* new_arr = new T[other.capacity_];
	for (size_t i = 0; i < other.capacity_; i++) {
		new_arr[i] = other.arr_[i];
	}

	// 释放旧内存，然后将arr_指向新内存
	delete[] arr_;
	arr_ = new_arr;

	capacity_ = other.capacity_;
	size_ = other.size_;
	front_ = other.front_;

	return *this;
}

// 判断队列是否为空。
template<typename T>
bool CircularQueue<T>::empty() const {
	if (size_ == 0) {
		return true;
	}
	return false;
}

// 判断队列是否已满。
template<typename T>
bool CircularQueue<T>::full() const {
	if (size_ == capacity_) {
		return true;
	}
	return false;
}

// 获取队列中当前元素个数。
template<typename T>
size_t CircularQueue<T>::size() const {
	return size_;
}

// 获取队列的最大容量。
template<typename T>
size_t CircularQueue<T>::capacity() const {
	return capacity_;
}

// 清空队列，将元素个数置为 0（不释放内存）。
template<typename T>
void CircularQueue<T>::clear() {
	size_ = 0;
	front_ = 0;
}

// 入队，把元素放到队尾。
template<typename T>
bool CircularQueue<T>::push(const T& value) {
	// 检查队列是否已满
	if (size_ == capacity_) {
		return false;
	}

	// 将元素放到队尾
	arr_[(front_ + size_) % capacity_] = value;
	size_++;
	return true;
}

// 出队，删除队头元素，O(1)。
template<typename T>
bool CircularQueue<T>::pop() {
	// 检查队列是否为空
	if (size_ == 0) {
		return false;
	}

	// 将队首元素出队
	front_ = (front_ + 1) % capacity_;
	size_--;
	return true;
}

// 访问队头元素。
template<typename T>
T& CircularQueue<T>::front() {
	// 检查队列是否为空
	if (size_ == 0) {
		throw std::out_of_range("CircularQueue::front: empty queue");
	}

	return arr_[front_];
}

// 访问队头元素（const 版本）。
template<typename T>
const T& CircularQueue<T>::front() const {
	// 检查队列是否为空
	if (size_ == 0) {
		throw std::out_of_range("CircularQueue::front: empty queue");
	}

	return arr_[front_];
}

// 访问队尾元素。
template<typename T>
T& CircularQueue<T>::back() {
	// 检查队列是否为空
	if (size_ == 0) {
		throw std::out_of_range("CircularQueue::back: empty queue");
	}

	return arr_[(front_ + size_ - 1) % capacity_];
}

// 访问队尾元素（const 版本）。
template<typename T>
const T& CircularQueue<T>::back() const {
	// 检查队列是否为空
	if (size_ == 0) {
		throw std::out_of_range("CircularQueue::back: empty queue");
	}

	return arr_[(front_ + size_ - 1) % capacity_];
}

// 打印队列中所有元素（调试用），从队头到队尾，也就是元素出队的顺序。
template<typename T>
void CircularQueue<T>::print() const {
	std::cout << '[';
	for (size_t i = 0; i < size_; i++) {
		std::cout << arr_[(front_ + i) % capacity_];
		if (i < size_ - 1) {
			std::cout << ", ";
		}
	}
	std::cout << "]\n";
}