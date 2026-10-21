#pragma once

#include "LinkedStack.hpp"

// 构造一个空栈（同时创建头结点）。
template<typename T>
LinkedStack<T>::LinkedStack()
	: head_(new Node), size_(0) {

}

// 析构栈，释放包括头结点在内的所有结点内存。
template<typename T>
LinkedStack<T>::~LinkedStack() {
	// 循环释放所有结点内存
	Node* temp;
	while (head_ != nullptr) {
		temp = head_;
		head_ = head_->next_;
		delete temp;
	}
}

// 拷贝构造，深拷贝另一个栈的全部结点（含头结点）。
template<typename T>
LinkedStack<T>::LinkedStack(const LinkedStack& other)
	: head_(new Node), size_(0) {
	Node* tail = nullptr;  // 尾指针
	for (Node* ptr = other.head_->next_; ptr != nullptr; ptr = ptr->next_) {
		Node* node = new Node(ptr->data_);
		if (tail == nullptr) {  // 第一个结点
			head_->next_ = node;
		}
		else {
			tail->next_ = node;
		}
		tail = node;
		size_++;
	}
}

// 拷贝赋值，深拷贝另一个链栈的内容。
template<typename T>
LinkedStack<T>& LinkedStack<T>::operator=(const LinkedStack& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	// 清空旧栈
	Node* temp;
	while (head_->next_ != nullptr) {
		temp = head_->next_;
		head_->next_ = temp->next_;
		delete temp;
	}
	size_ = 0;

	// 拷贝得到新栈
	Node* tail = nullptr;
	for (Node* ptr = other.head_->next_; ptr != nullptr; ptr = ptr->next_) {
		Node* node = new Node(ptr->data_);
		if (tail == nullptr) {
			head_->next_ = node;
		}
		else {
			tail->next_ = node;
		}
		tail = node;
		size_++;
	}

	return *this;
}

// 判断栈是否为空（只有头结点）。
template<typename T>
bool LinkedStack<T>::empty() const {
	if (head_->next_ == nullptr) {
		return true;
	}
	return false;
}

// 获取栈中当前元素个数。
template<typename T>
size_t LinkedStack<T>::size() const {
	return size_;
}

// 清空栈，释放所有数据结点（保留头结点）。
template<typename T>
void LinkedStack<T>::clear() {
	Node* temp;
	while (head_->next_ != nullptr) {
		temp = head_->next_;
		head_->next_ = temp->next_;
		delete temp;
	}
	size_ = 0;
}

// 压栈，在 head_ 之后插入一个新结点，O(1)。
template<typename T>
bool LinkedStack<T>::push(const T& value) {
	Node* node = new (std::nothrow) Node(value);
	if (node == nullptr) {
		return false;
	}
	node->next_ = head_->next_;
	head_->next_ = node;
	size_++;
	return true;
}

// 弹栈，摘掉并释放栈顶结点，O(1)。
template<typename T>
bool LinkedStack<T>::pop() {
	if (head_->next_ == nullptr) {
		return false;
	}

	Node* temp = head_->next_;
	head_->next_ = temp->next_;
	delete temp;
	size_--;
	return true;
}

// 访问栈顶元素。
template<typename T>
T& LinkedStack<T>::top() {
	if (head_->next_ == nullptr) {
		throw std::out_of_range("LinkedStack::top: empty stack");
	}
	return head_->next_->data_;
}

// 访问栈顶元素（const 版本）。
template<typename T>
const T& LinkedStack<T>::top() const {
	if (head_->next_ == nullptr) {
		throw std::out_of_range("LinkedStack::top: empty stack");
	}
	return head_->next_->data_;
}

// 打印栈中所有元素（调试用）。
template<typename T>
void LinkedStack<T>::print() const {
	std::cout << '[';
	for (Node* ptr = head_->next_; ptr != nullptr; ptr = ptr->next_) {
		std::cout << ptr->data_;
		if (ptr->next_ != nullptr) {
			std::cout << ", ";
		}
	}
	std::cout << "]\n";
}