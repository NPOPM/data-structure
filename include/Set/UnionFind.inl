#pragma once

#include "UnionFind.hpp"

// 检查下标是否越界。
void UnionFind::check_index(size_t x) const {
	// 当 x >= 元素个数 时，抛出异常
	if (x >= vertex_size_) {
		throw std::out_of_range("UnionFind::check_index: index out of range");
	}
}

// 构造 n 个元素，每个元素各成一个集合。
UnionFind::UnionFind(size_t n)
	: parent_(new size_t[n]), size_(new size_t[n]), count_(n), vertex_size_(n) {
	// 初始化 parent_ 和 size_
	for (size_t i = 0; i < n; i++) {
		parent_[i] = i;  // 初始时，parent 指向自己
		size_[i] = 1;  // n 个集合，每个集合一个元素
	}
}

// 析构并查集，释放两个数组。
UnionFind::~UnionFind() {
	delete[] parent_;
	delete[] size_;
}

// 拷贝构造，深拷贝另一个并查集的森林。
UnionFind::UnionFind(const UnionFind& other)
	: parent_(new size_t[other.vertex_size_]), size_(new size_t[other.vertex_size_]),
	count_(other.count_), vertex_size_(other.vertex_size_) {
	// 复制 parent_ 和 size_ 的内容
	for (size_t i = 0; i < vertex_size_; i++) {
		parent_[i] = other.parent_[i];
		size_[i] = other.size_[i];
	}
}

// 拷贝赋值，深拷贝另一个并查集的森林。
UnionFind& UnionFind::operator=(const UnionFind& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	// 构造新的 parent_ 和 size_
	size_t* new_parent = new size_t[other.vertex_size_];
	size_t* new_size = new size_t[other.vertex_size_];
	for (size_t i = 0; i < other.vertex_size_; i++) {
		new_parent[i] = other.parent_[i];
		new_size[i] = other.size_[i];
	}

	// 释放旧内存，并将 parent_ 和 size_ 指向新内存
	delete[] parent_;
	delete[] size_;
	parent_ = new_parent;
	size_ = new_size;

	count_ = other.count_;
	vertex_size_ = other.vertex_size_;

	return *this;
}

// 获取元素个数。
size_t UnionFind::size() const {
	return vertex_size_;
}

// 获取当前集合个数。
size_t UnionFind::count() const {
	return count_;
}

// 找到 x 所在集合的根，并做路径压缩。
size_t UnionFind::find(size_t x) {
	check_index(x);

	if (parent_[x] == x) {
		return x;
	}
	return parent_[x] = find(parent_[x]);
}

//  合并 x 和 y 所在的集合（按大小合并）。
bool UnionFind::unite(size_t x, size_t y) {
	size_t root_x = find(x), root_y = find(y);
	if (root_x == root_y) {
		return false;
	}

	if (size_[root_x] < size_[root_y]) {
		parent_[root_x] = root_y;
		size_[root_y] += size_[root_x];
	}
	else {
		parent_[root_y] = root_x;
		size_[root_x] += size_[root_y];
	}
	count_--;
	return true;
}

// 判断 x 和 y 是否属于同一个集合。
bool UnionFind::connected(size_t x, size_t y) {
	return find(x) == find(y);
}

// 求 x 所在集合的元素个数。
size_t UnionFind::size_of(size_t x) {
	const size_t root_x = find(x);
	return size_[root_x];
}

// 恢复成 n 个单元素集合（等价于重新构造，但保留已分配的内存）。
void UnionFind::clear() {
	for (size_t i = 0; i < vertex_size_; i++) {
		parent_[i] = i;
		size_[i] = 1;
	}
	count_ = vertex_size_;
}

// 打印每个元素的父结点和每个集合的大小，O(n)。
void UnionFind::print() const {
	std::cout << '[';
	for (size_t i = 0; i < vertex_size_; i++) {
		if (i != 0) {
			std::cout << ", ";
		}
		std::cout << parent_[i];
	}
	std::cout << "\n[";
	for (size_t i = 0; i < vertex_size_; i++) {
		if (i != 0) {
			std::cout << ", ";
		}
		std::cout << size_[i];
	}
	std::cout << "\n" << count_ << "\n";
}
