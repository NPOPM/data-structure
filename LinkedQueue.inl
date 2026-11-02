#pragma once 

#include "LinkedQueue.hpp"

// 构造一个空队列（同时创建头结点，rear_ 指向头结点）。
template<typename T>
LinkedQueue<T>::LinkedQueue()
	: head_(new Node), rear_(head_), size_(0) {

}

// 析构队列，释放包括头结点在内的所有结点内存。
template<typename T>
LinkedQueue<T>::~LinkedQueue() {
	Node* temp;
	while (head_ != nullptr) {
		temp = head_;
		head_ = head_->next_;
		delete temp;
	}
}

// 拷贝构造，深拷贝另一个队列的全部结点（含头结点）。
template<typename T>
LinkedQueue<T>::LinkedQueue(const LinkedQueue<T>& other)
	: head_(new Node), rear_(head_), size_(0) {
	for (Node* temp = other.head_->next_; temp != nullptr; temp = temp->next_) {
		Node* node = new Node(temp->data_);
		rear_->next_ = node;
		rear_ = node;
		size_++;
	}
}

// 拷贝赋值，深拷贝另一个链队的内容。
template<typename T>
LinkedQueue<T>& LinkedQueue<T>::operator=(const LinkedQueue<T>& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	// 清空当前链队
	Node* temp = head_->next_;
	Node* t;
	while (temp != nullptr) {
		t = temp;
		temp = temp->next_;
		delete t;
	}
	head_->next_ = nullptr;
	size_ = 0;
	rear_ = head_;

	// 构造新队列
	for (temp = other.head_->next_; temp != nullptr; temp = temp->next_) {
		Node* node = new Node(temp->data_);
		rear_->next_ = node;
		rear_ = node;
		size_++;
	}

	return *this;
}

// 判断队列是否为空（只有头结点）。
template<typename T>
bool LinkedQueue<T>::empty() const {
	return head_ == rear_;
}

// 获取队列中当前元素个数。
template<typename T>
size_t LinkedQueue<T>::size() const {
	return size_;
}

// 清空队列，释放所有数据结点（保留头结点）。
template<typename T>
void LinkedQueue<T>::clear() {
	Node* temp = head_->next_;
	Node* t;
	while (temp != nullptr) {
		t = temp;
		temp = temp->next_;
		delete t;
	}
	head_->next_ = nullptr;
	size_ = 0;
	rear_ = head_;
}

// 入队，在 rear_ 之后接一个新结点，O(1)。
template<typename T>
bool LinkedQueue<T>::push(const T& value) {
	Node* node = new (std::nothrow) Node(value);
	if (node == nullptr) {
		return false;
	}
	rear_->next_ = node;
	rear_ = node;
	size_++;
	return true;
}

// 出队，摘掉并释放队头结点，O(1)。
template<typename T>
bool LinkedQueue<T>::pop() {
	// 检测队列是否为空
	if (head_ == rear_) {
		return false;
	}

	Node* temp = head_->next_;
	head_->next_ = temp->next_;
	if (rear_ == temp) {
		rear_ = head_;
	}
	delete temp;
	size_--;
	return true;
}

// 访问队头元素。
template<typename T>
T& LinkedQueue<T>::front() {
	if (head_ == rear_) {
		throw std::out_of_range("LinkedQueue::front: empty queue");
	}
	return head_->next_->data_;
}

// 访问队头元素（const 版本）。
template<typename T>
const T& LinkedQueue<T>::front() const {
	if (head_ == rear_) {
		throw std::out_of_range("LinkedQueue::front: empty queue");
	}
	return head_->next_->data_;
}

// 访问队尾元素。
template<typename T>
T& LinkedQueue<T>::back() {
	if (head_ == rear_) {
		throw std::out_of_range("LinkedQueue::back: empty queue");
	}
	return rear_->data_;
}

// 访问队尾元素（const 版本）。
template<typename T>
const T& LinkedQueue<T>::back() const {
	if (head_ == rear_) {
		throw std::out_of_range("LinkedQueue::back: empty queue");
	}
	return rear_->data_;
}

// 打印队列中所有元素（调试用），从队头到队尾，也就是元素出队的顺序。
template<typename T>
void LinkedQueue<T>::print() const {
	std::cout << '[';
	for (Node* ptr = head_->next_; ptr != nullptr; ptr = ptr->next_) {
		std::cout << ptr->data_;
		if (ptr->next_ != nullptr) {
			std::cout << ", ";
		}
	}
	std::cout << "]\n";
}