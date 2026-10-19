#pragma once

#include "DoubleLinkedList.hpp"

// 构造一个空链表（同时创建头结点）。
template<typename T>
DoubleLinkedList<T>::DoubleLinkedList()
	: head_(new Node), size_(0) {

}

// 析构链表，释放包括头结点在内的所有结点内存。
template<typename T>
DoubleLinkedList<T>::~DoubleLinkedList() {
	// 循环释放所有链表结点的内存
	Node* temp;
	while (head_->next_ != nullptr) {
		temp = head_->next_;
		head_->next_ = temp->next_;
		delete temp;
	}
	// 释放哨兵结点
	delete head_;
}

// 拷贝构造，深拷贝另一条链表的全部结点（含头结点）。
template<typename T>
DoubleLinkedList<T>::DoubleLinkedList(const DoubleLinkedList& other)
	: head_(new Node), size_(0) {
	// 遍历other的每一个链表结点
	for (Node* ptr = other.head_->next_; ptr != nullptr; ptr = ptr->next_) {
		// 构造新结点
		Node* node = new Node(ptr->data_);
		// 判空
		if (size_ == 0) {
			head_->next_ = node;
			head_->prev_ = node;
			size_++;
			continue;
		}
		// 将新结点接入this链表
		node->prev_ = head_->prev_;
		head_->prev_->next_ = node;
		head_->prev_ = node;
		size_++;
	}
}

// 拷贝赋值，深拷贝另一条链表的内容。
template<typename T>
DoubleLinkedList<T>& DoubleLinkedList<T>::operator=(const DoubleLinkedList& other) {
	// 自赋值检查
	if (this == &other) {
		return *this;
	}

	// 清空原链表
	Node* temp;
	while (head_->next_ != nullptr) {
		temp = head_->next_;
		head_->next_ = temp->next_;
		delete temp;
	}
	head_->prev_ = nullptr;
	size_ = 0;

	// 拷贝得到新链表
	for (Node* ptr = other.head_->next_; ptr != nullptr; ptr = ptr->next_) {
		// 构造新结点
		Node* node = new Node(ptr->data_);
		// 判空
		if (size_ == 0) {
			head_->next_ = node;
			head_->prev_ = node;
			size_++;
			continue;
		}
		// 将新结点接入this链表
		node->prev_ = head_->prev_;
		head_->prev_->next_ = node;
		head_->prev_ = node;
		size_++;
	}
	return *this;

}

// 判断链表是否为空（只有头结点）。
template<typename T>
bool DoubleLinkedList<T>::empty() const {
	if (head_->next_ == nullptr) {
		return true;
	}
	return false;
}

// 获取链表当前长度。
template<typename T>
size_t DoubleLinkedList<T>::size() const {
	return size_;
}

// 清空链表，释放所有数据结点（保留头结点）。
template<typename T>
void DoubleLinkedList<T>::clear() {
	// 循环释放所有链表结点
	Node* temp;
	while (head_->next_ != nullptr) {
		temp = head_->next_;
		head_->next_ = temp->next_;
		delete temp;
	}
	head_->prev_ = nullptr;
	size_ = 0;
}

// 带越界检查的访问元素，O(n)。
template<typename T>
T& DoubleLinkedList<T>::at(size_t index) {
	// 越界检查
	if (index >= size_) {
		throw std::out_of_range("DoubleLinkedList::at: index out of range");
	}

	// 找到index位置的结点，并返回它的值
	Node* temp = head_->next_;
	for (size_t i = 0; i < index; i++) {
		temp = temp->next_;
	}
	return temp->data_;
}

// 带越界检查的访问元素（const 版本），O(n)。
template<typename T>
const T& DoubleLinkedList<T>::at(size_t index) const {
	// 越界检查
	if (index >= size_) {
		throw std::out_of_range("DoubleLinkedList::at: index out of range");
	}

	// 找到index位置的结点，并返回它的值
	const Node* temp = head_->next_;
	for (size_t i = 0; i < index; i++) {
		temp = temp->next_;
	}
	return temp->data_;
}

// 查找指定值的第一个匹配项。
template<typename T>
int32_t DoubleLinkedList<T>::find(const T& target) const {
	int32_t index = 0;
	for (const Node* ptr = head_->next_; ptr != nullptr; ptr = ptr->next_) {
		if (ptr->data_ == target) {
			return index;
		}
		index++;
	}
	return -1;
}

// 在链表尾部插入一个元素，O(1)（尾结点由 head_->prev_ 直接得到）。
template<typename T>
void DoubleLinkedList<T>::push_back(const T& value) {
	// 构造新结点
	Node* node = new Node(value);
	// 如果当前链表为空
	if (size_ == 0) {
		head_->next_ = node;
		head_->prev_ = node;
	}
	// 将新结点插入链表尾部
	else {
		node->prev_ = head_->prev_;
		head_->prev_->next_ = node;
		head_->prev_ = node;
	}

	// 插入成功
	size_++;
}

// 在链表头部插入一个元素（即插入到第一个数据结点之前）。
template<typename T>
void DoubleLinkedList<T>::push_front(const T& value) {
	// 构造新结点
	Node* node = new Node(value);
	// 如果当前链表为空
	if (size_ == 0) {
		head_->next_ = node;
		head_->prev_ = node;
	}
	// 将新结点插入链表头部
	else {
		node->next_ = head_->next_;
		head_->next_->prev_ = node;
		head_->next_ = node;
	}

	// 插入成功
	size_++;
}

// 在指定下标位置插入一个元素。
template<typename T>
bool DoubleLinkedList<T>::insert(size_t index, const T& value) {
	// 越界检查
	if (index > size_) {
		return false;
	}

	// 构造新结点
	Node* node = new Node(value);
	// 如果当前链表为空
	if (size_ == 0) {
		head_->next_ = node;
		head_->prev_ = node;
	}
	// 头插
	else if (index == 0) {
		node->next_ = head_->next_;
		head_->next_->prev_ = node;
		head_->next_ = node;
	}
	// 尾插
	else if (index == size_) {
		node->prev_ = head_->prev_;
		head_->prev_->next_ = node;
		head_->prev_ = node;
	}
	// 其他位置
	else {
		Node* temp = head_->next_;
		for (size_t i = 0; i < index; i++) {
			temp = temp->next_;
		}
		node->next_ = temp;
		node->prev_ = temp->prev_;
		temp->prev_->next_ = node;
		temp->prev_ = node;
	}

	// 插入成功
	size_++;
	return true;
}

// 删除尾部元素，O(1)。
template<typename T>
void DoubleLinkedList<T>::pop_back() {
	// 如果链表为空，直接返回
	if (head_->next_ == nullptr) {
		return;
	}

	Node* temp;
	//如果链表只有一个结点
	if (size_ == 1) {
		temp = head_->next_;
		head_->next_ = nullptr;
		head_->prev_ = nullptr;
	}
	// 删掉最后一个结点
	else {
		temp = head_->prev_;
		temp->prev_->next_ = nullptr;
		head_->prev_ = temp->prev_;
	}
	delete temp;

	//删除成功
	size_--;
}

// 删除头部元素，O(1)。
template<typename T>
void DoubleLinkedList<T>::pop_front() {
	// 如果链表为空，直接返回
	if (head_->next_ == nullptr) {
		return;
	}

	Node* temp;
	//如果链表只有一个结点
	if (size_ == 1) {
		temp = head_->next_;
		head_->next_ = nullptr;
		head_->prev_ = nullptr;
	}
	//删掉第一个结点
	else {
		temp = head_->next_;
		temp->next_->prev_ = nullptr;
		head_->next_ = temp->next_;
	}
	delete temp;

	//删除成功
	size_--;
}

// 删除指定下标的元素。
template<typename T>
bool DoubleLinkedList<T>::erase(size_t index) {
	// 越界检查
	if (index >= size_) {
		return false;
	}

	Node* temp;
	// 如果链表只有一个结点
	if (size_ == 1) {
		temp = head_->next_;
		head_->next_ = nullptr;
		head_->prev_ = nullptr;
	}
	// 如果删除首结点
	else if (index == 0) {
		temp = head_->next_;
		temp->next_->prev_ = nullptr;
		head_->next_ = temp->next_;
	}
	// 如果删除尾结点
	else if (index == size_ - 1) {
		temp = head_->prev_;
		temp->prev_->next_ = nullptr;
		head_->prev_ = temp->prev_;
	}
	// 如果删除其他结点
	else {
		temp = head_->next_;
		for (size_t i = 0; i < index; i++) {
			temp = temp->next_;
		}
		temp->next_->prev_ = temp->prev_;
		temp->prev_->next_ = temp->next_;
	}
	delete temp;

	//删除成功
	size_--;
	return true;
}

// 打印链表所有元素（调试用）。
template<typename T>
void DoubleLinkedList<T>::print() const {
	std::cout << '[';
	for (const Node* ptr = head_->next_; ptr != nullptr; ptr = ptr->next_) {
		std::cout << ptr->data_;
		if (ptr->next_ != nullptr) {
			std::cout << ", ";
		}
	}
	std::cout << "]\n";
}