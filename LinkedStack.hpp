/*
	链栈
*/

#pragma once

#include <cstddef>
#include <stdexcept>
#include <iostream>
#include <new>

/**
 * @brief 链栈（链式存储的栈，后进先出 LIFO）。
 *
 * 用一条带头结点的单链表实现：head_ 是一个不存储有效数据的头结点（哨兵），
 * 入栈和出栈都只在表头进行，head_->next_ 就是栈顶结点，沿 next_ 一路走到
 * nullptr 就到达栈底结点。
 *
 * 有了头结点，"空栈"不再是表头指针为空这种特例：push 和 pop 都只需要在
 * head_ 之后接一个结点或摘一个结点，代码完全对称，不用单独判断空栈。
 *
 * 链栈的结点是压栈时逐个申请的，没有容量上限，所以没有 capacity() 和
 * full()；push 返回 false 只可能是申请结点内存失败，而不是像顺序栈那样
 * "栈满"。
 *
 * 不变量：
 *  - head_ 永不为 nullptr，空栈时 head_->next_ == nullptr；
 *  - 非空时 head_->next_ 是栈顶结点，栈底结点的 next_ == nullptr；
 *  - size_ 只统计数据结点个数，不包含头结点。
 *
 * @tparam T 栈中存储的元素类型。
 * @note 头结点用默认值构造，因此 T 需要可默认构造。
 */
template<typename T>
class LinkedStack {

private:

	/**
	 * @brief 栈结点，存储一个数据元素和指向下一个（更靠近栈底）结点的指针。
	 */
	struct Node {
		T     data_;   // 结点数据
		Node* next_;   // 指向下一个结点（更靠近栈底），nullptr 表示当前是栈底

		/**
		 * @brief 构造一个结点，next 初始化为 nullptr。
		 * @param value 结点存储的数据。
		 */
		explicit Node(const T& value) : data_(value), next_(nullptr) {
		}

		/**
		 * @brief 构造一个空结点，仅用于创建头结点（哨兵），data_ 用默认值填充。
		 * @note 因此 T 需要可默认构造。
		 */
		Node() : data_(), next_(nullptr) {
		}
	};

	Node* head_;    // 头结点（哨兵），head_->next_ 指向栈顶结点
	size_t size_;   // 栈中数据结点的个数（不含头结点）

public:
	/**
	 * @brief 构造一个空栈（同时创建头结点）。
	 */
	LinkedStack();

	/**
	 * @brief 析构栈，释放包括头结点在内的所有结点内存。
	 */
	~LinkedStack();

	/**
	 * @brief 拷贝构造，深拷贝另一个栈的全部结点（含头结点）。
	 * @param other 要拷贝的链栈。
	 */
	LinkedStack(const LinkedStack& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个链栈的内容。
	 * @param other 要拷贝的链栈。
	 * @return LinkedStack& 自身引用，支持链式赋值。
	 */
	LinkedStack& operator=(const LinkedStack& other);

	/**
	 * @brief 判断栈是否为空（只有头结点）。
	 * @return true  栈中没有任何元素。
	 * @return false 栈非空。
	 */
	bool empty() const;

	/**
	 * @brief 获取栈中当前元素个数。
	 * @return size_t 数据结点个数（不含头结点）。
	 */
	size_t size() const;

	/**
	 * @brief 清空栈，释放所有数据结点（保留头结点）。
	 */
	void clear();

	/**
	 * @brief 压栈，在 head_ 之后插入一个新结点，O(1)。
	 * @param value 要压入的值。
	 * @return true  压栈成功。
	 * @return false 压栈失败（申请结点内存失败）。
	 * @note 链栈不会"栈满"，false 表示内存耗尽。为了让返回值有真实意义，
	 *       申请结点时应当用 new (std::nothrow) Node(value)，申请不到返回
	 *       nullptr，此时函数返回 false，而不是抛 std::bad_alloc。
	 */
	bool push(const T& value);

	/**
	 * @brief 弹栈，摘掉并释放栈顶结点，O(1)。
	 * @return true  弹栈成功。
	 * @return false 弹栈失败（栈为空）。
	 */
	bool pop();

	/**
	 * @brief 访问栈顶元素。
	 * @return T& 栈顶元素的引用，可以直接修改。
	 * @throws std::out_of_range 当栈为空时抛出。
	 */
	T& top();

	/**
	 * @brief 访问栈顶元素（const 版本）。
	 * @return const T& 栈顶元素的常量引用。
	 * @throws std::out_of_range 当栈为空时抛出。
	 */
	const T& top() const;

	/**
	 * @brief 打印栈中所有元素（调试用），从栈顶到栈底，也就是元素出栈的顺序。
	 * @note 顺着 head_->next_ 一路 next_ 走下来正好是栈顶到栈底，一趟循环即可，
	 *       不用递归；若以后想改成从栈底到栈顶，才需要借助递归或临时容器。
	 */
	void print() const;
};

#include "LinkedStack.inl"
