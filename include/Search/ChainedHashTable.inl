#pragma once

#include "ChainedHashTable.hpp"

// 构造一个结点。
template<typename T>
ChainedHashTable<T>::Node::Node(const T& key, Node* next)
	: key_(key), next_(next) {

}

// 判断一个数是不是质数（试除法，只试到 sqrt(x)）。
template<typename T>
bool ChainedHashTable<T>::is_prime(size_t x) {
	if (x < 2) {
		return false;
	}
	if (x % 2 == 0) {
		return x == 2;
	}
	if (x % 3 == 0) {
		return x == 3;
	}
	for (size_t i = 5; i <= x / i; i += 6) {
		if (x % i == 0 || x % (i + 2) == 0) {
			return false;
		}
	}
	return true;
}

// 求不小于 n 的最小质数。
template<typename T>
size_t ChainedHashTable<T>::next_prime(size_t n) {
	if (n <= 2) {
		return 2;
	}
	size_t candidate = (n % 2 == 0) ? n + 1 : n;
	while (!is_prime(candidate)) {
		candidate += 2;
	}
	return candidate;
}

// 除留余数法：把关键字映射到 [0, bucket_count_) 里的桶下标。
template<typename T>
size_t ChainedHashTable<T>::hash_of(const T& key) const {
	return key % bucket_count_;
}

// 在某个桶的链表里查找一个关键字。
template<typename T>
typename ChainedHashTable<T>::Node* ChainedHashTable<T>::find_node(size_t bucket, const T& key) const {
	for (Node* ptr = buckets_[bucket]; ptr != nullptr; ptr = ptr->next_) {
		if (ptr->key_ == key) {
			return ptr;
		}
	}
	return nullptr;
}

// 释放一整条链表。
template<typename T>
void ChainedHashTable<T>::destroy_list(Node* head) {
	Node* ptr = head;
	Node* next;
	while (ptr != nullptr) {
		next = ptr->next_;
		delete ptr;
		ptr = next;
	}
}

// 构造一个空表。
template<typename T>
ChainedHashTable<T>::ChainedHashTable(size_t requested_capacity) {
	size_t bucket_count = next_prime(requested_capacity);
	buckets_ = new Node * [bucket_count]();
	bucket_count_ = bucket_count;
	size_ = 0;
}

// 析构表，释放所有链表结点和桶数组。
template<typename T>
ChainedHashTable<T>::~ChainedHashTable() {
	for (size_t i = 0; i < bucket_count_; i++) {
		destroy_list(buckets_[i]);
	}
	delete[] buckets_;
}

// 拷贝构造，深拷贝另一张表。
template<typename T>
ChainedHashTable<T>::ChainedHashTable(const ChainedHashTable& other)
	: buckets_(nullptr), bucket_count_(0), size_(0) {
	size_t bucket_count = other.bucket_count_;
	buckets_ = new Node * [bucket_count]();
	bucket_count_ = bucket_count;
	size_ = other.size_;

	for (size_t i = 0; i < bucket_count_; i++) {
		Node* this_tail = nullptr;
		Node* other_ptr = other.buckets_[i];
		while (other_ptr != nullptr) {
			Node* new_node = new Node(other_ptr->key_, nullptr);
			if (this_tail == nullptr) {
				buckets_[i] = new_node;
			}
			else {
				this_tail->next_ = new_node;
			}
			this_tail = new_node;
			other_ptr = other_ptr->next_;
		}
	}
}

// 拷贝赋值，深拷贝另一张表。
template<typename T>
ChainedHashTable<T>& ChainedHashTable<T>::operator=(const ChainedHashTable& other) {
	if (this == &other) {
		return *this;
	}

	// 拷贝一份新的
	ChainedHashTable<T> copy(other);

	// 和副本交换
	// 副本拿到旧数据，函数结束时它的析构会释放旧内存
	Node** old_buckets = buckets_;
	const size_t old_count = bucket_count_;
	buckets_ = copy.buckets_;
	bucket_count_ = copy.bucket_count_;
	size_ = copy.size_;
	copy.buckets_ = old_buckets;
	copy.bucket_count_ = old_count;
	copy.size_ = 0;

	return *this;
}

// 插入一个关键字（头插到对应桶的链表）。
template<typename T>
bool ChainedHashTable<T>::insert(const T& key) {
	// 计算 key 的 hash
	const size_t hash = hash_of(key);

	// 检查关键字是否已存在
	if (find_node(hash, key) != nullptr) {
		return false;
	}

	// 构造新结点并头插进入链表
	buckets_[hash] = new Node(key, buckets_[hash]);

	size_++;
	return true;
}

// 删除一个关键字。
template<typename T>
bool ChainedHashTable<T>::erase(const T& key) {
	// 计算 key 的 hash
	const size_t hash = hash_of(key);

	Node* prev = nullptr;
	for (Node* ptr = buckets_[hash]; ptr != nullptr; ptr = ptr->next_) {
		if (ptr->key_ == key) {
			if (prev == nullptr) {
				buckets_[hash] = ptr->next_;
			}
			else {
				prev->next_ = ptr->next_;
			}
			delete ptr;
			size_--;
			return true;
		}
		prev = ptr;
	}
	return false;
}

// 判断关键字是否存在。
template<typename T>
bool ChainedHashTable<T>::contains(const T& key) const {
	return find_node(hash_of(key), key) != nullptr;
}

// 判断表是否为空。
template<typename T>
bool ChainedHashTable<T>::empty() const {
	return size_ == 0;
}

// 获取元素个数。
template<typename T>
size_t ChainedHashTable<T>::size() const {
	return size_;
}

// 获取桶数。
template<typename T>
size_t ChainedHashTable<T>::bucket_count() const {
	return bucket_count_;
}

// 获取装填因子。
template<typename T>
double ChainedHashTable<T>::load_factor() const {
	return (double)size_ / (double)bucket_count_;
}

// 清空整张表（桶数不变）。
template<typename T>
void ChainedHashTable<T>::clear() {
	for (size_t i = 0; i < bucket_count_; i++) {
		destroy_list(buckets_[i]);
		buckets_[i] = nullptr;
	}
	size_ = 0;
}

// 打印整张表，每个桶一行，行尾换行，O(n + m)。
template<typename T>
void ChainedHashTable<T>::print() const {
	for (size_t i = 0; i < bucket_count_; i++) {
		// 打印桶下标
		std::cout << i << ':';

		// 打印链表内容
		for (Node* ptr = buckets_[i]; ptr != nullptr; ptr = ptr->next_) {
			std::cout << ' ';
			atom_text::print(ptr->key_);
		}

		std::cout << '\n';
	}
}
