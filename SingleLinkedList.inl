#pragma once

#include "SingleLinkedList.hpp"

// 构造一个空链表。
template<typename T>
SingleLinkedList<T>::SingleLinkedList()
	: head_(nullptr), size_(0) {

}

// 析构链表，释放所有节点内存。
template<typename T>
SingleLinkedList<T>::~SingleLinkedList() {
	// 循环释放所有结点的内存
	Node* temp;
	while (head_ != nullptr) {
		temp = head_;
		head_ = head_->next_;
		delete temp;
	}
}

// 拷贝构造，深拷贝另一条链表的全部节点。
template<typename T>
SingleLinkedList<T>::SingleLinkedList(const SingleLinkedList& other)
	: head_(nullptr), size_(0) {

	Node* tail = nullptr;  // 尾指针，指向构造出的新链表的尾结点
	for (Node* ptr = other.head_; ptr != nullptr; ptr = ptr->next_) {
		// 当ptr指向了结点时，用该结点的数据构造新结点
		Node* node = new Node(ptr->data_);
		if (tail == nullptr) {  // 第一个结点
			head_ = node;
		}
		else {
			tail->next_ = node;  // 原来的尾结点指向新结点
		}
		tail = node;  // 新结点成为链表新的尾结点
		size_++;
	}
}

// 拷贝赋值，深拷贝另一条链表的内容。
template<typename T>
SingleLinkedList<T>& SingleLinkedList<T>::operator=(const SingleLinkedList& other) {
	// 自赋值检查
	if (this == &other) {
		return *this;
	}

	// 清空原链表
	Node* temp;
	while (head_ != nullptr) {
		temp = head_;
		head_ = head_->next_;
		delete temp;
	}
	size_ = 0;

	// 拷贝得到新链表
	Node* tail = nullptr;
	for (Node* ptr = other.head_; ptr != nullptr; ptr = ptr->next_) {
		Node* node = new Node(ptr->data_);
		if (tail == nullptr) {
			head_ = node;
		}
		else {
			tail->next_ = node;
		}
		tail = node;
		size_++;
	}
	return *this;
}

// 判断链表是否为空。
template<typename T>
bool SingleLinkedList<T>::empty() const {
	if (head_ == nullptr) {  // 链表为空
		return true;
	}
	return false;
}

// 获取链表当前长度。
template<typename T>
size_t SingleLinkedList<T>::size() const {
	return size_;
}

// 清空链表，释放所有节点内存。
template<typename T>
void SingleLinkedList<T>::clear() {
	// 循环释放所有结点内存
	Node* temp;
	while (head_ != nullptr) {
		temp = head_;
		head_ = head_->next_;
		delete temp;
	}  // 循环结束时，头指针为空指针
	size_ = 0;  // 链表大小置为0
}

// 带越界检查的访问元素，O(n)。
template<typename T>
T& SingleLinkedList<T>::at(size_t index) {
	// 越界检查
	if (index >= size_) {
		throw std::out_of_range("SingleLinkedList::at: index out of range");
	}

	// 找到index位置的结点，并返回它的值
	Node* temp = head_;
	for (size_t i = 0; i < index; i++) {
		temp = temp->next_;
	}
	return temp->data_;
}

// 带越界检查的访问元素（const 版本），O(n)。
template<typename T>
const T& SingleLinkedList<T>::at(size_t index) const {
	// 越界检查
	if (index >= size_) {
		throw std::out_of_range("SingleLinkedList::at: index out of range");
	}

	// 找到index位置的结点，并返回它的值
	const Node* temp = head_;
	for (size_t i = 0; i < index; i++) {
		temp = temp->next_;
	}
	return temp->data_;
}

// 查找指定值的第一个匹配项。
template<typename T>
int32_t SingleLinkedList<T>::find(const T& target) const {
	int32_t index = 0;
	for (const Node* p = head_; p != nullptr; p = p->next_) {
		if (p->data_ == target) {
			return index;
		}
		index++;
	}
	return -1;
}

// 在链表尾部插入一个元素。
template<typename T>
void SingleLinkedList<T>::push_back(const T& value) {
	// 构造新结点
	Node* node = new Node(value);

	// 如果链表当前为空，则新结点作为头结点
	if (size_ == 0) {
		head_ = node;
	}
	// 如果链表当前非空，则把新结点接在尾结点后面
	else {
		Node* temp_ptr = head_;
		while (temp_ptr->next_ != nullptr) {
			temp_ptr = temp_ptr->next_;
		}
		temp_ptr->next_ = node;
	}
	size_++;
}

// 在链表头部插入一个元素。
template<typename T>
void SingleLinkedList<T>::push_front(const T& value) {
	// 构造新结点
	Node* node = new Node(value);

	// 将新结点插入链表头部
	node->next_ = head_;
	head_ = node;
	size_++;
}

// 在指定下标位置插入一个元素。
template<typename T>
bool SingleLinkedList<T>::insert(size_t index, const T& value) {
	// index越界检查
	if (index > size_) {
		return false;
	}

	// 构造新结点
	Node* node = new Node(value);

	// 头插
	if (index == 0) {
		node->next_ = head_;
		head_ = node;
	}
	else {
		// 找到index-1位置的结点（前驱节点）
		Node* prev = head_;
		for (size_t i = 0; i < index - 1; i++) {
			prev = prev->next_;
		}
		// 插入新结点
		node->next_ = prev->next_;
		prev->next_ = node;
	}

	// 插入成功
	size_++;
	return true;
}

// 删除尾部元素。
template<typename T>
void SingleLinkedList<T>::pop_back() {

	// 如果链表为空，直接返回
	if (head_ == nullptr) {
		return;
	}

	// 如果链表只有一个结点，直接删掉，头指针置空
	if (head_->next_ == nullptr) {
		delete head_;
		head_ = nullptr;
		size_--;
		return;
	}

	// 找到倒数第二个结点
	Node* prev = head_;
	for (size_t i = 2; i < size_; i++) {
		prev = prev->next_;
	}
	delete prev->next_;
	prev->next_ = nullptr;
	size_--;
}

// 删除头部元素。
template<typename T>
void SingleLinkedList<T>::pop_front() {
	// 如果链表为空，直接返回
	if (head_ == nullptr) {
		return;
	}

	Node* temp = head_->next_;
	delete head_;
	head_ = temp;
	size_--;
}

// 删除指定下标的元素。
template<typename T>
bool SingleLinkedList<T>::erase(size_t index) {
	// 检查index是否越界
	if (index >= size_) {
		return false;
	}

	// 如果删除头节点
	if (index == 0) {
		Node* temp = head_->next_;
		delete head_;
		head_ = temp;
	}
	else {
		// 找到index-1位置的结点（前驱结点）
		Node* prev = head_;
		for (size_t i = 0; i < index - 1; i++) {
			prev = prev->next_;
		}
		// 删除index位置的结点
		Node* temp = prev->next_;
		prev->next_ = temp->next_;
		delete temp;
	}

	// 删除成功
	size_--;
	return true;
}

// 打印链表所有元素（调试用）。
template<typename T>
void SingleLinkedList<T>::print() const {
	std::cout << '[';
	for (const Node* p = head_; p != nullptr; p = p->next_) {
		std::cout << p->data_;
		if (p->next_ != nullptr) {
			std::cout << ", ";
		}
	}
	std::cout << "]\n";
}