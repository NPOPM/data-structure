#pragma once

#include "RedBlackTree.hpp"

// 构造一个叶子结点（默认红色，交给 insert 之后的修复处理）。
template<typename T>
RedBlackTree<T>::Node::Node(const T& data, Node* parent)
	: data_(data), left_(nullptr), right_(nullptr),
	parent_(parent), color_(Color::Red) {

}

// 判断一个结点是不是红色。
template<typename T>
bool RedBlackTree<T>::is_red(const Node* node) {
	return node != nullptr && node->color_ == Color::Red;
}

// 左旋：右孩子上位，原结点变成它的左孩子。
template<typename T>
void RedBlackTree<T>::rotate_left(Node* node) {
	Node* pivot = node->right_;
	Node* moved = pivot->left_;

	// 更新 node 的 right
	node->right_ = moved;
	// 更新 moved 的 parent
	if (moved != nullptr) {
		moved->parent_ = node;
	}
	// 更新 pivot 的 parent
	pivot->parent_ = node->parent_;
	// 更新 node->parent 的 left / right
	// 当 node 是根结点时更新 root_
	if (node->parent_ == nullptr) {
		root_ = pivot;
	}
	else if (node == node->parent_->left_) {
		node->parent_->left_ = pivot;
	}
	else {
		node->parent_->right_ = pivot;
	}
	// 更新 pivot 的 left
	pivot->left_ = node;
	// 更新 node 的 parent
	node->parent_ = pivot;
}

// 右旋：左孩子上位，原结点变成它的右孩子。
template<typename T>
void RedBlackTree<T>::rotate_right(Node* node) {
	Node* pivot = node->left_;
	Node* moved = pivot->right_;

	// 更新 node 的 left
	node->left_ = moved;
	// 更新 moved 的 parent
	if (moved != nullptr) {
		moved->parent_ = node;
	}
	// 更新 pivot 的 parent
	pivot->parent_ = node->parent_;
	// 更新 node->parent 的 left / right
	// 当 node 是根结点时更新 root_
	if (node->parent_ == nullptr) {
		root_ = pivot;
	}
	else if (node == node->parent_->right_) {
		node->parent_->right_ = pivot;
	}
	else {
		node->parent_->left_ = pivot;
	}
	// 更新 pivot 的 right
	pivot->right_ = node;
	// 更新 node 的 parent
	node->parent_ = pivot;
}

// 插入之后的颜色修复：从新结点往上，直到不再违反第 4 条性质。
template<typename T>
void RedBlackTree<T>::insert_fixup(Node* node) {
	// 当 node 不为根且其父节点也为红时进行调整
	// 当 node 是根时，条件会短路，防止解引用 nullptr
	while (node != root_ && is_red(node->parent_)) {
		Node* parent = node->parent_;
		Node* grandparent = parent->parent_;  // 由于 parent 为红，grandparent 必存在且为黑
		const bool parent_is_left = parent == grandparent->left_;
		Node* uncle = parent_is_left ? grandparent->right_ : grandparent->left_;

		// 叔叔是红节点，则将父亲、爷爷、叔叔全部变色，然后从爷爷继续检测
		if (is_red(uncle)) {
			parent->color_ = Color::Black;
			uncle->color_ = Color::Black;
			grandparent->color_ = Color::Red;
			node = grandparent;
		}
		// 叔叔是黑节点，根据情况进行旋转，并执行相应的变色
		else {
			if (parent_is_left) {
				if (node == parent->left_) {  // LL
					parent->color_ = Color::Black;
					grandparent->color_ = Color::Red;
					rotate_right(grandparent);
				}
				else {  // LR
					rotate_left(parent);
					node->color_ = Color::Black;
					grandparent->color_ = Color::Red;
					rotate_right(grandparent);
				}
			}
			else {
				if (node == parent->right_) {  // RR
					parent->color_ = Color::Black;
					grandparent->color_ = Color::Red;
					rotate_left(grandparent);
				}
				else {  // RL
					rotate_right(parent);
					node->color_ = Color::Black;
					grandparent->color_ = Color::Red;
					rotate_left(grandparent);
				}
			}
			break;
		}
	}

	// 将根结点置为黑
	root_->color_ = Color::Black;
}

// 删除之后的颜色修复：处理"双黑"结点。
template<typename T>
void RedBlackTree<T>::erase_fixup(Node* node, Node* parent) {
	// node 是双黑结点，红节点不需要修
	while (node != root_ && !is_red(node)) {
		if (parent == nullptr) {
			break;
		}

		const bool is_left = node == parent->left_;
		Node* brother = is_left ? parent->right_ : parent->left_;

		// 若兄弟为红：兄弟变黑，父亲变红，在父结点上旋转
		// 旋转之后新的兄弟为黑，进入后续情况
		if (is_red(brother)) {
			brother->color_ = Color::Black;
			parent->color_ = Color::Red;
			if (is_left) {
				rotate_left(parent);
			}
			else {
				rotate_right(parent);
			}
			// 更新兄弟
			brother = is_left ? parent->right_ : parent->left_;
		}

		if (brother == nullptr) {
			break;
		}

		// 兄弟为黑，取远近侄子结点
		Node* far_nephew = is_left ? brother->right_ : brother->left_;
		Node* near_nephew = is_left ? brother->left_ : brother->right_;

		// 兄弟为黑，两个侄子都为黑：兄弟变红，双黑上移
		if (!is_red(far_nephew) && !is_red(near_nephew)) {
			brother->color_ = Color::Red;
			node = parent;
			parent = parent->parent_;
			continue;  // 继续往上修
		}

		// 兄弟为黑，远侄黑，近侄红(LR RL)：在兄弟上旋转，转化为最后一种情况
		if (!is_red(far_nephew)) {
			near_nephew->color_ = Color::Black;
			brother->color_ = Color::Red;
			if (is_left) {  // RL
				rotate_right(brother);
			}
			else {  // LR
				rotate_left(brother);
			}
			// 更新兄弟和远侄
			brother = is_left ? parent->right_ : parent->left_;
			far_nephew = is_left ? brother->right_ : brother->left_;
		}

		// 兄弟为黑，远侄红(LL RR)：经过旋转即可完成修复
		far_nephew->color_ = Color::Black;
		brother->color_ = parent->color_;
		parent->color_ = Color::Black;
		if (is_left) {
			rotate_left(parent);
		}
		else {
			rotate_right(parent);
		}
		break;  // 修复完成，直接结束
	}

	// 如果循环因为 node 变红而停止，说明双黑结点上移到了 node 处，将 node 变黑
	// 如果因为 node == root_ 停止，根要染黑
	if (node != nullptr) {
		node->color_ = Color::Black;
	}
}

// 在树里找关键字所在的结点。
template<typename T>
typename RedBlackTree<T>::Node* RedBlackTree<T>::find_node(const T& value) const {
	Node* cur = root_;
	while (cur != nullptr) {
		if (value < cur->data_) {
			cur = cur->left_;
		}
		else if (cur->data_ < value) {
			cur = cur->right_;
		}
		else {
			return cur;
		}
	}
	return nullptr;
}

// 找一棵子树里最小的结点。
template<typename T>
typename RedBlackTree<T>::Node* RedBlackTree<T>::min_node(Node* node) {
	if (node->left_ == nullptr) {
		return node;
	}
	return min_node(node->left_);
}

// 找一棵子树里最大的结点。
template<typename T>
typename RedBlackTree<T>::Node* RedBlackTree<T>::max_node(Node* node) {
	if (node->right_ == nullptr) {
		return node;
	}
	return max_node(node->right_);
}

// 用子树 v 替换子树 u 的位置（u 的父结点接管 v）。
template<typename T>
void RedBlackTree<T>::transplant(Node* u, Node* v) {
	if (u->parent_ == nullptr) {
		root_ = v;
	}
	else if (u == u->parent_->left_) {
		u->parent_->left_ = v;
	}
	else {
		u->parent_->right_ = v;
	}

	// 注意 v 允许为 nullptr
	if (v != nullptr) {
		v->parent_ = u->parent_;
	}
}

// 递归释放一棵子树（后序：先删孩子再删自己）。
template<typename T>
void RedBlackTree<T>::destroy(Node* node) {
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

// 深拷贝一棵子树，并把父子指针接好。
template<typename T>
typename RedBlackTree<T>::Node* RedBlackTree<T>::clone(const Node* node, Node* parent) {
	if (node == nullptr) {
		return nullptr;
	}
	Node* new_node = new Node(node->data_, parent);
	new_node->color_ = node->color_;
	new_node->left_ = clone(node->left_, new_node);
	new_node->right_ = clone(node->right_, new_node);
	return new_node;
}

// 递归求一棵子树的高度（红黑树不存高度，只能现算）。
template<typename T>
size_t RedBlackTree<T>::height_of(const Node* node) {
	if (node == nullptr) {
		return 0;
	}
	size_t left_height = height_of(node->left_);
	size_t right_height = height_of(node->right_);
	return 1 + (left_height > right_height ? left_height : right_height);
}

// 打印一个关键字，控制空格。
template<typename T>
void RedBlackTree<T>::print_value(const T& value, bool& first) {
	if (!first) {
		std::cout << ' ';
	}
	first = false;
	atom_text::print(value);
}

// 中序打印一棵子树（升序）。
template<typename T>
void RedBlackTree<T>::print_inorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	print_inorder(node->left_, first);
	print_value(node->data_, first);
	print_inorder(node->right_, first);
}

// 先序打印一棵子树。
template<typename T>
void RedBlackTree<T>::print_preorder(const Node* node, bool& first) {
	if (node == nullptr) {
		return;
	}

	print_value(node->data_, first);
	print_preorder(node->left_, first);
	print_preorder(node->right_, first);
}

// 用括号表示法打印一棵子树（不带颜色），格式和 BinarySearchTree 相同。
template<typename T>
void RedBlackTree<T>::print_structure(const Node* node) {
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

// 用括号表示法打印一棵子树，每个结点后面标上颜色，形如 2B(1R,3R)。
template<typename T>
void RedBlackTree<T>::print_colored(const Node* node) {
	if (node == nullptr) {
		return;
	}

	atom_text::print(node->data_);

	// 打印颜色
	if (node->color_ == Color::Black) {
		std::cout << 'B';
	}
	else {
		std::cout << 'R';
	}

	// 叶子结点直接返回
	if (node->left_ == nullptr && node->right_ == nullptr) {
		return;
	}

	// 打印子树
	std::cout << '(';
	print_colored(node->left_);
	std::cout << ',';
	print_colored(node->right_);
	std::cout << ')';
}

// 层序打印一棵子树（需要队列，容量取结点个数）。
template<typename T>
void RedBlackTree<T>::print_levelorder(const Node* node, size_t count) {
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
void RedBlackTree<T>::print_range_of(const Node* node, const T& low, const T& high, bool& first) {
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
RedBlackTree<T>::RedBlackTree()
	: root_(nullptr), size_(0) {

}

// 析构树，递归释放所有结点。
template<typename T>
RedBlackTree<T>::~RedBlackTree() {
	destroy(root_);
}

// 拷贝构造，深拷贝另一棵树（连同颜色和父子指针）。
template<typename T>
RedBlackTree<T>::RedBlackTree(const RedBlackTree& other)
	: root_(clone(other.root_, nullptr)), size_(other.size_) {

}

// 拷贝赋值，深拷贝另一棵树。
template<typename T>
RedBlackTree<T>& RedBlackTree<T>::operator=(const RedBlackTree& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	Node* new_root = clone(other.root_, nullptr);
	destroy(root_);
	root_ = new_root;
	size_ = other.size_;

	return *this;
}

// 判断是否为空树。
template<typename T>
bool RedBlackTree<T>::empty() const {
	return root_ == nullptr;
}

// 获取结点个数。
template<typename T>
size_t RedBlackTree<T>::size() const {
	return size_;
}

// 求树高（空树 0，单结点 1）。
template<typename T>
size_t RedBlackTree<T>::height() const {
	return height_of(root_);
}

// 插入一个关键字，之后做颜色修复。
template<typename T>
bool RedBlackTree<T>::insert(const T& value) {
	Node* parent = nullptr;
	Node* cur = root_;
	while (cur != nullptr) {
		parent = cur;
		if (value < cur->data_) {
			cur = cur->left_;
		}
		else if (cur->data_ < value) {
			cur = cur->right_;
		}
		else {
			return false;
		}
	}

	// 构造新结点并插入
	Node* node = new Node(value, parent);
	if (parent == nullptr) {
		root_ = node;
	}
	else if (value < parent->data_) {
		parent->left_ = node;
	}
	else {
		parent->right_ = node;
	}

	// 修复颜色
	insert_fixup(node);

	size_++;
	return true;
}

// 删除一个关键字，之后做"双黑"修复。
template<typename T>
bool RedBlackTree<T>::erase(const T& value) {
	// 定位要删除的结点
	Node* z = find_node(value);
	if (z == nullptr) {
		return false;
	}

	Color removed_color = z->color_;  // 删去结点的颜色
	Node* x = nullptr;  // 顶上来替换的结点
	Node* x_parent = nullptr;

	// 只有右孩子或没有孩子，右孩子替换
	if (z->left_ == nullptr) {
		x = z->right_;
		x_parent = z->parent_;
		transplant(z, z->right_);
	}
	// 只有左孩子，左孩子替换
	else if (z->right_ == nullptr) {
		x = z->left_;
		x_parent = z->parent_;
		transplant(z, z->left_);
	}
	// z 有两个孩子，则由 z 的中序后继 y 替换
	else {
		Node* y = min_node(z->right_);
		removed_color = y->color_;  // 真正删去的颜色是 y 的颜色
		x = y->right_;

		if (y->parent_ == z) {
			x_parent = y;
		}
		else {
			x_parent = y->parent_;
			transplant(y, y->right_);
			y->right_ = z->right_;
			if (y->right_ != nullptr) {
				y->right_->parent_ = y;
			}
		}

		transplant(z, y);
		y->left_ = z->left_;
		if (y->left_ != nullptr) {
			y->left_->parent_ = y;
		}
		y->color_ = z->color_;
	}

	delete z;
	size_--;

	// 只有当被移走的颜色是黑时，才需要双黑修复
	if (removed_color == Color::Black) {
		erase_fixup(x, x_parent);
	}
	return true;
}

// 判断关键字是否存在。
template<typename T>
bool RedBlackTree<T>::contains(const T& value) const {
	return find_node(value) != nullptr;
}

// 取最小值。
template<typename T>
bool RedBlackTree<T>::min(T& out) const {
	if (root_ == nullptr) {
		return false;
	}
	out = min_node(root_)->data_;
	return true;
}

// 取最大值。
template<typename T>
bool RedBlackTree<T>::max(T& out) const {
	if (root_ == nullptr) {
		return false;
	}
	out = max_node(root_)->data_;
	return true;
}

// 求"比 value 大的最小关键字"（中序后继）。
template<typename T>
bool RedBlackTree<T>::successor(const T& value, T& out) const {
	const Node* cur = root_;
	const Node* best = nullptr;

	while (cur != nullptr) {
		if (value < cur->data_) {
			best = cur;
			cur = cur->left_;
		}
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
bool RedBlackTree<T>::predecessor(const T& value, T& out) const {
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
void RedBlackTree<T>::clear() {
	destroy(root_);
	root_ = nullptr;
	size_ = 0;
}

// 按指定方式打印，行尾带换行。
template<typename T>
void RedBlackTree<T>::print(PrintMode mode) const {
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
	case PrintMode::Colored: {
		if (root_ == nullptr) {
			std::cout << "()";
		}
		else {
			print_colored(root_);
		}
		break;
	}
	}
	std::cout << '\n';
}

// 打印闭区间 [low, high] 里的所有关键字（按升序），行尾带换行。
template<typename T>
void RedBlackTree<T>::print_range(const T& low, const T& high) const {
	bool first = true;
	print_range_of(root_, low, high, first);
	std::cout << '\n';
}
