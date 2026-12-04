#pragma once

#include "BinarySearchTree.hpp"

// 构造一个叶子结点。
template<typename T>
BinarySearchTree<T>::Node::Node(const T& data)
	: data_(data), left_(nullptr), right_(nullptr) {

}

// 递归释放一棵子树（后序：先删孩子再删自己）。
template<typename T>
void BinarySearchTree<T>::destroy(Node* node) {
	if (node == nullptr) {
		return;
	}
	if (node->left_ != nullptr) {
		destroy(node->left_);
	}
	if (node->right_ != nullptr) {
		destroy(node->right_);
	}
	delete node;
}

// 深拷贝一棵子树。
template<typename T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::clone(const Node* node) {
	if (node == nullptr) {
		return nullptr;
	}
	Node* new_node = new Node(node->data_);
	new_node->left_ = clone(node->left_);
	new_node->right_ = clone(node->right_);
	return new_node;
}

// 递归求一棵子树的高度。
template<typename T>
size_t BinarySearchTree<T>::height_of(const Node* node) {
	if (node == nullptr) {
		return 0;
	}
	size_t left_height = height_of(node->left_);
	size_t right_height = height_of(node->right_);
	return 1 + (left_height > right_height ? left_height : right_height);
}

// 找一棵子树里最小的结点。
template<typename T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::min_node(Node* node) {
	if (node->left_ == nullptr) {
		return node;
	}
	return min_node(node->left_);
}

// 找一棵子树里最小的结点（const 版本）。
template<typename T>
const typename BinarySearchTree<T>::Node* BinarySearchTree<T>::min_node(const Node* node) {
	if (node->left_ == nullptr) {
		return node;
	}
	return min_node(node->left_);
}

// 找一棵子树里最大的结点。
template<typename T>
const typename BinarySearchTree<T>::Node* BinarySearchTree<T>::max_node(const Node* node) {
	if (node->right_ == nullptr) {
		return node;
	}
	return max_node(node->right_);
}

// 递归插入。返回插入之后该子树的根（可能因为新建结点而变化）。
template<typename T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::insert_node(Node* node, const T& value, bool& inserted) {
	if (node == nullptr) {
		// 构造叶子节点并插入
		Node* new_node = new Node(value);
		inserted = true;
		return new_node;
	}

	if (value < node->data_) {
		// 插入左子树
		node->left_ = insert_node(node->left_, value, inserted);
	}
	else if (node->data_ < value) {
		// 插入右子树
		node->right_ = insert_node(node->right_, value, inserted);
	}
	// 相等时 inserted 保持 false，什么都不做
	return node;
}

// 递归删除。返回删除之后该子树的根。
template<typename T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::erase_node(Node* node, const T& value, bool& erased) {
	if (node == nullptr) {
		return nullptr;
	}

	if (value < node->data_) {
		node->left_ = erase_node(node->left_, value, erased);
	}
	else if (node->data_ < value) {
		node->right_ = erase_node(node->right_, value, erased);
	}
	else {
		erased = true;
		if (node->left_ == nullptr) {
			Node* right = node->right_;
			delete node;
			return right;
		}
		if (node->right_ == nullptr) {
			Node* left = node->left_;
			delete node;
			return left;
		}
		Node* replace = min_node(node->right_);
		node->data_ = replace->data_;
		node->right_ = erase_node(node->right_, replace->data_, erased);
	}

	return node;
}

// 打印顶点值，控制空格。
template<typename T>
void BinarySearchTree<T>::print_value(const T& value, bool& first) {
	if (!first) {
		std::cout << ' ';
	}
	first = false;
	atom_text::print(value);
}

// 中序打印一棵子树（升序）。
template<typename T>
void BinarySearchTree<T>::print_inorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	print_inorder(node->left_, first);
	print_value(node->data_, first);
	print_inorder(node->right_, first);
}

// 先序打印一棵子树。
template<typename T>
void BinarySearchTree<T>::print_preorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	print_value(node->data_, first);
	print_preorder(node->left_, first);
	print_preorder(node->right_, first);
}

// 用括号表示法打印一棵子树，形如 2(1,3)。
template<typename T>
void BinarySearchTree<T>::print_structure(const Node* node) {
	if (node == nullptr) {
		return;
	}

	atom_text::print(node->data_);

	// 叶子结点直接返回
	if (node->left_ == nullptr && node->right_ == nullptr) {
		return;
	}

	// 打印子树
	std::cout << '(';
	print_structure(node->left_);
	std::cout << ',';
	print_structure(node->right_);
	std::cout << ')';
}

// 层序打印一棵子树（需要队列，容量取结点个数）。
template<typename T>
void BinarySearchTree<T>::print_levelorder(const Node* node, size_t count) {
	if (node == nullptr) {
		return;
	}

	CircularQueue<const Node*> q(count);
	bool first = true;

	q.push(node);
	while (!q.empty()) {
		const Node* temp = q.front();
		q.pop();
		if (temp->left_ != nullptr) {
			q.push(temp->left_);
		}
		if (temp->right_ != nullptr) {
			q.push(temp->right_);
		}
		print_value(temp->data_, first);
	}
}

// 中序打印区间 [low, high] 里的所有关键字，靠剪枝跳过不需要的子树。
template<typename T>
void BinarySearchTree<T>::print_range_of(const Node* node, const T& low, const T& high, bool& first) {
	if (node == nullptr) {
		return;
	}

	// 仅当 data > low 时，左子树里可能有区间中的值
	if (low < node->data_) {
		print_range_of(node->left_, low, high, first);
	}
	if (!(node->data_ < low) && !(high < node->data_)) {
		print_value(node->data_, first);
	}
	// 仅当 data < high 时，右子树里可能有区间中的值
	if (node->data_ < high) {
		print_range_of(node->right_, low, high, first);
	}
}

// 构造一棵空树。
template<typename T>
BinarySearchTree<T>::BinarySearchTree()
	: root_(nullptr), size_(0) {

}

// 析构树，递归释放所有结点。
template<typename T>
BinarySearchTree<T>::~BinarySearchTree() {
	destroy(root_);
}

// 拷贝构造，深拷贝另一棵树。
template<typename T>
BinarySearchTree<T>::BinarySearchTree(const BinarySearchTree<T>& other)
	: root_(clone(other.root_)), size_(other.size_) {

}

// 拷贝赋值，深拷贝另一棵树。
template<typename T>
BinarySearchTree<T>& BinarySearchTree<T>::operator=(const BinarySearchTree<T>& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	Node* new_root = clone(other.root_);
	destroy(root_);
	root_ = new_root;
	size_ = other.size_;

	return *this;
}

// 判断是否为空树。
template<typename T>
bool BinarySearchTree<T>::empty() const {
	return root_ == nullptr;
}

// 获取结点个数。
template<typename T>
size_t BinarySearchTree<T>::size() const {
	return size_;
}

// 求树高（空树 0，单结点 1），O(n)。
template<typename T>
size_t BinarySearchTree<T>::height() const {
	return height_of(root_);
}

// 插入一个关键字。
template<typename T>
bool BinarySearchTree<T>::insert(const T& value) {
	bool inserted = false;
	root_ = insert_node(root_, value, inserted);
	if (inserted) {
		size_++;
	}
	return inserted;
}

// 删除一个关键字。
template<typename T>
bool BinarySearchTree<T>::erase(const T& value) {
	bool erased = false;
	root_ = erase_node(root_, value, erased);
	if (erased) {
		size_--;
	}
	return erased;
}

// 判断关键字是否存在。
template<typename T>
bool BinarySearchTree<T>::contains(const T& value) const {
	Node* ptr = root_;
	while (ptr != nullptr) {
		if (ptr->data_ < value) {
			ptr = ptr->right_;
		}
		else if (value < ptr->data_) {
			ptr = ptr->left_;
		}
		else {
			return true;
		}
	}
	return false;
}

// 取最小值。
template<typename T>
bool BinarySearchTree<T>::min(T& out) const {
	if (root_ == nullptr) {
		return false;
	}
	const Node* min = min_node(root_);
	out = min->data_;
	return true;
}

// 取最大值。
template<typename T>
bool BinarySearchTree<T>::max(T& out) const {
	if (root_ == nullptr) {
		return false;
	}
	const Node* max = max_node(root_);
	out = max->data_;
	return true;
}

// 求"比 value 大的最小关键字"（中序后继）。
template<typename T>
bool BinarySearchTree<T>::successor(const T& value, T& out) const {
	const Node* cur = root_;
	const Node* best = nullptr;  // 候选

	while (cur != nullptr) {
		// cur 比 value 大，则是候选
		if (value < cur->data_) {
			best = cur;
			cur = cur->left_;  // 左边可能有更小的候选
		}
		// cur <= value，说明整个左子树不合格
		else {
			cur = cur->right_;
		}
	}
	if (best == nullptr) {
		return false;
	}
	out = best->data_;
	return true;
}

// 求"比 value 小的最大关键字"（中序前驱）。
template<typename T>
bool BinarySearchTree<T>::predecessor(const T& value, T& out) const {
	const Node* cur = root_;
	const Node* best = nullptr;

	while (cur != nullptr) {
		if (cur->data_ < value) {
			best = cur;
			cur = cur->right_;
		}
		else {
			cur = cur->left_;
		}
	}
	if (best == nullptr) {
		return false;
	}
	out = best->data_;
	return true;
}

// 清空整棵树。
template<typename T>
void BinarySearchTree<T>::clear() {
	destroy(root_);
	root_ = nullptr;
	size_ = 0;
}

// 按指定方式打印，行尾带换行。
template<typename T>
void BinarySearchTree<T>::print(PrintMode mode) const {
	switch (mode) {
	case PrintMode::Inorder: {
		bool first = true;
		print_inorder(root_, first);
		break;
	}
	case PrintMode::Preorder: {
		bool first = true;
		print_preorder(root_, first);
		break;
	}
	case PrintMode::Structure: {
		if (root_ == nullptr) {
			std::cout << "()";
		}
		else {
			print_structure(root_);
		}
		break;
	}
	case PrintMode::Levelorder: {
		print_levelorder(root_, size_);
		break;
	}
	}
	std::cout << '\n';
}

// 打印闭区间 [low, high] 里的所有关键字（按升序），行尾带换行。
template<typename T>
void BinarySearchTree<T>::print_range(const T& low, const T& high) const {
	bool first = true;
	print_range_of(root_, low, high, first);
	std::cout << '\n';
}
