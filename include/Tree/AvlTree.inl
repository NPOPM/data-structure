#pragma once

#include "AvlTree.hpp"

// 构造一个叶子结点（高度为 1）。
template<typename T>
AvlTree<T>::Node::Node(const T& data)
	: data_(data), left_(nullptr), right_(nullptr), height_(1) {

}

// 求一棵子树的高度。
template<typename T>
size_t AvlTree<T>::height_of(const Node* node) {
	if (node == nullptr) {
		return 0;
	}
	return node->height_;
}

// 按两个孩子的高度重算并写回 node->height_。
template<typename T>
void AvlTree<T>::update_height(Node* node) {
	size_t left_height = height_of(node->left_);
	size_t right_height = height_of(node->right_);
	node->height_ = 1 + (left_height > right_height ? left_height : right_height);
}

// 求平衡因子：左子树高度 - 右子树高度。
template<typename T>
int AvlTree<T>::balance_of(const Node* node) {
	if (node == nullptr) {
		return 0;
	}
	return static_cast<int>(height_of(node->left_)) - static_cast<int>(height_of(node->right_));
}

// 左旋：右孩子上位，原结点变成它的左孩子。
template<typename T>
typename AvlTree<T>::Node* AvlTree<T>::rotate_left(Node* node) {
	Node* pivot = node->right_;  // 失衡结点的右孩子，旋转的中心，最终成为子树的新根
	Node* moved = pivot->left_;  // pivot 原来的左子树，挂到 node 右边

	// 执行旋转
	pivot->left_ = node;
	node->right_ = moved;

	// 更新高度
	update_height(node);
	update_height(pivot);

	return pivot;
}

// 右旋：左孩子上位，原结点变成它的右孩子。
template<typename T>
typename AvlTree<T>::Node* AvlTree<T>::rotate_right(Node* node) {
	Node* pivot = node->left_;
	Node* moved = pivot->right_;

	pivot->right_ = node;
	node->left_ = moved;

	update_height(node);
	update_height(pivot);

	return pivot;
}

// 检查并修复一棵子树的平衡，必要时旋转。
template<typename T>
typename AvlTree<T>::Node* AvlTree<T>::rebalance(Node* node) {
	if (node == nullptr) {
		return nullptr;
	}

	// 更新结点的高度
	update_height(node);

	// 计算 node 的平衡因子
	const int balance = balance_of(node);

	// 根据平衡因子判定是否旋转
	if (balance == 2) {  // L
		// 计算左孩子的平衡因子
		int left_balance = balance_of(node->left_);

		// LL，执行右旋
		if (left_balance >= 0) {
			return rotate_right(node);
		}

		// LR，先左旋再右旋
		else {
			node->left_ = rotate_left(node->left_);
			return rotate_right(node);
		}
	}
	if (balance == -2) {  // R
		// 计算右孩子的平衡因子
		int right_balance = balance_of(node->right_);

		// RR，执行左旋
		if (right_balance <= 0) {
			return rotate_left(node);
		}

		// RL，先右旋再左旋
		else {
			node->right_ = rotate_right(node->right_);
			return rotate_left(node);
		}
	}

	// 不需要调整时直接返回 node
	return node;
}

// 递归释放一棵子树（后序：先删孩子再删自己）。
template<typename T>
void AvlTree<T>::destroy(Node* node) {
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

// 深拷贝一棵子树（连同每个结点的高度）。
template<typename T>
typename AvlTree<T>::Node* AvlTree<T>::clone(const Node* node) {
	if (node == nullptr) {
		return nullptr;
	}
	Node* new_node = new Node(node->data_);
	new_node->left_ = clone(node->left_);
	new_node->right_ = clone(node->right_);
	return new_node;
}

// 找一棵子树里最小的结点。
template<typename T>
typename AvlTree<T>::Node* AvlTree<T>::min_node(Node* node) {
	if (node->left_ == nullptr) {
		return node;
	}
	return min_node(node->left_);
}

// 找一棵子树里最小的结点（const 版本）。
template<typename T>
const typename AvlTree<T>::Node* AvlTree<T>::min_node(const Node* node) {
	if (node->left_ == nullptr) {
		return node;
	}
	return min_node(node->left_);
}

// 找一棵子树里最大的结点。
template<typename T>
const typename AvlTree<T>::Node* AvlTree<T>::max_node(const Node* node) {
	if (node->right_ == nullptr) {
		return node;
	}
	return max_node(node->right_);
}

// 递归插入 + 回溯再平衡。
template<typename T>
typename AvlTree<T>::Node* AvlTree<T>::insert_node(Node* node, const T& value, bool& inserted) {
	if (node == nullptr) {
		// 叶子节点天然平衡，不需要调整
		Node* new_node = new Node(value);
		inserted = true;
		return new_node;
	}
	if (value < node->data_) {
		node->left_ = insert_node(node->left_, value, inserted);
	}
	else if (node->data_ < value) {
		node->right_ = insert_node(node->right_, value, inserted);
	}
	return rebalance(node);
}

// 递归删除 + 回溯再平衡。
template<typename T>
typename AvlTree<T>::Node* AvlTree<T>::erase_node(Node* node, const T& value, bool& erased) {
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
		// node 有两个孩子，此时用中序后继的值进行替换
		Node* successor = min_node(node->right_);
		const T successor_value = successor->data_;
		node->data_ = successor_value;
		// 删去用于替换的结点
		node->right_ = erase_node(node->right_, successor_value, erased);
	}
	return rebalance(node);  // 每一层祖先都会经过调整
}

// 打印一个关键字，控制空格。
template<typename T>
void AvlTree<T>::print_value(const T& value, bool& first) {
	if (!first) {
		std::cout << ' ';
	}
	first = false;
	atom_text::print(value);
}

// 中序打印一棵子树（升序）。
template<typename T>
void AvlTree<T>::print_inorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	print_inorder(node->left_, first);
	print_value(node->data_, first);
	print_inorder(node->right_, first);
}

// 先序打印一棵子树。
template<typename T>
void AvlTree<T>::print_preorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	print_value(node->data_, first);
	print_preorder(node->left_, first);
	print_preorder(node->right_, first);
}

// 用括号表示法打印一棵子树，形如 2(1,3)，和 BinarySearchTree 一致。
template<typename T>
void AvlTree<T>::print_structure(const Node* node) {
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
void AvlTree<T>::print_levelorder(const Node* node, size_t count) {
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
void AvlTree<T>::print_range_of(const Node* node, const T& low, const T& high, bool& first) {
	if (node == nullptr) {
		return;
	}

	if (low < node->data_) {
		print_range_of(node->left_, low, high, first);
	}
	if (!(node->data_ < low) && !(high < node->data_)) {
		print_value(node->data_, first);
	}
	if (node->data_ < high) {
		print_range_of(node->right_, low, high, first);
	}
}

// 构造一棵空树。
template<typename T>
AvlTree<T>::AvlTree()
	: root_(nullptr), size_(0) {

}

// 析构树，递归释放所有结点。
template<typename T>
AvlTree<T>::~AvlTree() {
	destroy(root_);
}

// 拷贝构造，深拷贝另一棵树。
template<typename T>
AvlTree<T>::AvlTree(const AvlTree& other)
	: root_(clone(other.root_)), size_(other.size_) {

}

// 拷贝赋值，深拷贝另一棵树。
template<typename T>
AvlTree<T>& AvlTree<T>::operator=(const AvlTree& other) {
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
bool AvlTree<T>::empty() const {
	return root_ == nullptr;
}

// 获取结点个数。
template<typename T>
size_t AvlTree<T>::size() const {
	return size_;
}

// 求树高（空树 0，单结点 1），O(1)。
template<typename T>
size_t AvlTree<T>::height() const {
	return height_of(root_);
}

// 插入一个关键字，必要时旋转保持平衡。
template<typename T>
bool AvlTree<T>::insert(const T& value) {
	bool inserted = false;
	root_ = insert_node(root_, value, inserted);
	if (inserted) {
		size_++;
	}
	return inserted;
}

// 删除一个关键字，必要时旋转保持平衡。
template<typename T>
bool AvlTree<T>::erase(const T& value) {
	bool erased = false;
	root_ = erase_node(root_, value, erased);
	if (erased) {
		size_--;
	}
	return erased;
}

// 判断关键字是否存在。
template<typename T>
bool AvlTree<T>::contains(const T& value) const {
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
bool AvlTree<T>::min(T& out) const {
	if (root_ == nullptr) {
		return false;
	}
	const Node* min = min_node(root_);
	out = min->data_;
	return true;
}

// 取最大值。
template<typename T>
bool AvlTree<T>::max(T& out) const {
	if (root_ == nullptr) {
		return false;
	}
	const Node* max = max_node(root_);
	out = max->data_;
	return true;
}

// 求"比 value 大的最小关键字"（中序后继）。
template<typename T>
bool AvlTree<T>::successor(const T& value, T& out) const {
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
bool AvlTree<T>::predecessor(const T& value, T& out) const {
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
void AvlTree<T>::clear() {
	destroy(root_);
	root_ = nullptr;
	size_ = 0;
}

// 按指定方式打印，行尾带换行。
template<typename T>
void AvlTree<T>::print(PrintMode mode) const {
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
void AvlTree<T>::print_range(const T& low, const T& high) const {
	bool first = true;
	print_range_of(root_, low, high, first);
	std::cout << '\n';
}
