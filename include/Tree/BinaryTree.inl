#pragma once

#include "BinaryTree.hpp"

// 递归释放一棵子树（后序：先删孩子再删自己）。
template<typename T>
void BinaryTree<T>::destroy(Node* node) {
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

// 递归深拷贝一棵子树。
template<typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::clone(const Node* node) {
	if (node == nullptr) {
		return nullptr;
	}
	Node* root = new Node(node->data_);
	root->left_ = clone(node->left_);
	root->right_ = clone(node->right_);
	return root;
}

// 递归统计一棵子树的结点总数。
template<typename T>
size_t BinaryTree<T>::size_of(const Node* node) {
	if (node == nullptr) {
		return 0;
	}
	return 1 + size_of(node->left_) + size_of(node->right_);
}

// 递归求一棵子树的高度。
template<typename T>
size_t BinaryTree<T>::height_of(const Node* node) {
	if (node == nullptr) {
		return 0;
	}
	size_t left_height = height_of(node->left_);
	size_t right_height = height_of(node->right_);
	return 1 + (left_height > right_height ? left_height : right_height);
}

// 递归统计一棵子树的叶子个数。
template<typename T>
size_t BinaryTree<T>::leaves_of(const Node* node) {
	if (node == nullptr) {
		return 0;
	}
	if (node->left_ == nullptr && node->right_ == nullptr) {
		return 1;
	}
	return leaves_of(node->left_) + leaves_of(node->right_);
}

// 递归统计每个深度上有多少个结点，用来算树宽。
template<typename T>
void BinaryTree<T>::count_levels(const Node* node, size_t depth, size_t* counts) {
	if (node == nullptr) {
		return;
	}
	counts[depth]++;
	count_levels(node->left_, depth + 1, counts);
	count_levels(node->right_, depth + 1, counts);
}

// 用括号表示法递归打印一棵子树。
template<typename T>
void BinaryTree<T>::print_structure(const Node* node) {
	if (node == nullptr) {
		return;
	}

	atom_text::print(node->data_);

	// 叶子节点直接返回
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

// 递归打印先序序列（根、左、右），元素之间用一个空格分隔。
template<typename T>
void BinaryTree<T>::print_preorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	if (!first) {
		std::cout << ' ';
	}
	first = false;
	atom_text::print(node->data_);

	print_preorder(node->left_, first);
	print_preorder(node->right_, first);
}

// 递归打印中序序列（左、根、右），元素之间用一个空格分隔。
template<typename T>
void BinaryTree<T>::print_inorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	print_inorder(node->left_, first);

	if (!first) {
		std::cout << ' ';
	}
	first = false;
	atom_text::print(node->data_);

	print_inorder(node->right_, first);
}

// 递归打印后序序列（左、右、根），元素之间用一个空格分隔。
template<typename T>
void BinaryTree<T>::print_postorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	print_postorder(node->left_, first);
	print_postorder(node->right_, first);

	if (!first) {
		std::cout << ' ';
	}
	first = false;
	atom_text::print(node->data_);
}

// 用队列做层序遍历并打印，元素之间用一个空格分隔。
template<typename T>
void BinaryTree<T>::print_levelorder(const Node* node) {
	if (node == nullptr) {
		return;
	}

	// 构造 BFS 队列
	CircularQueue<const Node*> q(size_of(node));

	q.push(node);
	while (!q.empty()) {
		// 旧结点出栈，新结点进栈
		const Node* temp = q.front();
		q.pop();
		if (temp->left_ != nullptr) {
			q.push(temp->left_);
		}
		if (temp->right_ != nullptr) {
			q.push(temp->right_);
		}

		// 输出出栈结点的内容
		if (temp != node) {
			std::cout << ' ';
		}
		std::cout << temp->data_;
	}
}

// 按括号表示法递归解析一个结点：原子 [ '(' [左] ',' [右] ')' ]。
template<typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::parse_node_structure(const char*& cursor) {
	T value;
	const atom_text::Error err = atom_text::parse(cursor, value);
	if (err != atom_text::Error::None) {
		throw std::invalid_argument(std::string("BinaryTree::parse_node_structure: ") + atom_text::describe(err));
	}

	Node* node = new Node(value);
	try {
		atom_text::skip_blank(cursor);
		if (*cursor == '(') {
			// 左子结点
			cursor++;
			atom_text::skip_blank(cursor);
			if (*cursor != ',' && *cursor != ')') {
				node->left_ = parse_node_structure(cursor);
			}

			// 检测逗号，逗号不能省
			atom_text::skip_blank(cursor);
			if (*cursor != ',') {
				throw std::invalid_argument("BinaryTree::parse_node_structure: expect ','");
			}

			// 右子节点
			cursor++;
			atom_text::skip_blank(cursor);
			if (*cursor != ')') {
				node->right_ = parse_node_structure(cursor);
			}

			// 检测右括号，右括号不能省
			atom_text::skip_blank(cursor);
			if (*cursor != ')') {
				throw std::invalid_argument("BinaryTree::parse_node_structure: expect ')'");
			}

			cursor++;
		}
	}
	catch (...) {
		destroy(node);
		throw;
	}
	return node;
}

// 构造一棵空树。
template<typename T>
BinaryTree<T>::BinaryTree()
	: root_(nullptr) {

}

// 析构二叉树，递归释放所有结点。
template<typename T>
BinaryTree<T>::~BinaryTree() {
	destroy(root_);
}

// 拷贝构造，深拷贝整棵树。
template<typename T>
BinaryTree<T>::BinaryTree(const BinaryTree<T>& other)
	: root_(nullptr) {
	root_ = clone(other.root_);
}

// 拷贝赋值，深拷贝整棵树。
template<typename T>
BinaryTree<T>& BinaryTree<T>::operator=(const BinaryTree<T>& other) {
	if (this == &other) {
		return *this;
	}
	Node* new_root = clone(other.root_);
	destroy(root_);
	root_ = new_root;
	return *this;
}

// 判断是否为空树，O(1)。
template<typename T>
bool BinaryTree<T>::empty() const {
	return root_ == nullptr;
}

// 求结点总数，O(n)。
template<typename T>
size_t BinaryTree<T>::size() const {
	return size_of(root_);
}

// 求树高，O(n)。
template<typename T>
size_t BinaryTree<T>::height() const {
	return height_of(root_);
}

// 求叶子个数，O(n)。
template<typename T>
size_t BinaryTree<T>::leaf_count() const {
	return leaves_of(root_);
}

// 求树宽（最宽那一层的结点数），O(n)。
template<typename T>
size_t BinaryTree<T>::width() const {
	const size_t height = this->height();
	if (height == 0) {
		return 0;
	}

	size_t* counts = new size_t[height]();
	count_levels(root_, 0, counts);
	size_t max_width = 0;
	for (size_t i = 0; i < height; i++) {
		max_width = max_width > counts[i] ? max_width : counts[i];
	}
	delete[] counts;
	return max_width;
}

// 清空整棵树（释放所有结点），O(n)。
template<typename T>
void BinaryTree<T>::clear() {
	destroy(root_);
	root_ = nullptr;
}

// 按指定方式打印，行尾带换行，O(n)。
template<typename T>
void BinaryTree<T>::print(PrintMode mode) const {
	switch (mode) {
	case PrintMode::Structure:
		if (root_ == nullptr) {
			std::cout << "()";
		}
		else {
			print_structure(root_);
		}
		break;
	case PrintMode::Preorder:
	{
		bool first = true;
		print_preorder(root_, first);
		break;
	}
	case PrintMode::Inorder:
	{
		bool first = true;
		print_inorder(root_, first);
		break;
	}
	case PrintMode::Postorder:
	{
		bool first = true;
		print_postorder(root_, first);
		break;
	}
	case PrintMode::Levelorder:
		print_levelorder(root_);
		break;
	}
	std::cout << '\n';
}

// 按括号表示法建树，会先清空原来的树，O(n)。
template<typename T>
bool BinaryTree<T>::build_from_structure(const char* text) {
	this->clear();
	if (text == nullptr) {
		return false;
	}

	const char* cursor = text;
	atom_text::skip_blank(cursor);

	// 空文本 = 空树
	if (*cursor == '\0') {
		return true;
	}

	try {
		if (*cursor == '(') {
			cursor++;
			atom_text::skip_blank(cursor);
			if (*cursor != ')') {
				throw std::invalid_argument("BinaryTree::build_from_structure: node must start with an atom");
			}
			cursor++;
		}
		else {
			root_ = parse_node_structure(cursor);
		}
		atom_text::skip_blank(cursor);
		if (*cursor != '\0') {
			throw std::invalid_argument("BinaryTree::build_from_structure: trailing characters");
		}
		return true;
	}
	catch (...) {
		destroy(root_);
		root_ = nullptr;
		return false;
	}
}
