/*
	带头结点的双向链表
*/

#pragma once

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>

/**
 * @brief 双向链表（带头结点的链式存储线性表，非循环）。
 *
 * 链表中始终存在一个不存储有效数据的头结点（哨兵结点），它兼作首尾描述符：
 * head_->next_ 指向首结点，head_->prev_ 指向尾结点；而首结点的 prev_ 和尾结点
 * 的 next_ 都是 nullptr，首尾并不相接，所以它不是循环链表。
 *
 * 头尾两端的操作因此都是 O(1)：尾结点由 head_->prev_ 直接给出，不必从头遍历。
 *
 * 不变量：
 *  - 空表：head_->next_ == nullptr 且 head_->prev_ == nullptr；
 *  - 非空：head_->next_->prev_ == nullptr，head_->prev_->next_ == nullptr；
 *  - size_ 只统计数据结点个数，不包含头结点。
 *
 * @tparam T 链表中存储的元素类型。
 * @note 头结点用默认值构造，因此 T 需要可默认构造。
 */
template<typename T>
class DoubleLinkedList {
private:

	/**
	 * @brief 链表结点，存储一个元素和指向前驱、后继的两个指针。
	 */
	struct Node {
		T     data_;   // 结点数据
		Node* prev_;   // 指向直接前驱结点
		Node* next_;   // 指向直接后继结点

		/**
		 * @brief 构造一个结点，前驱和后继初始化为 nullptr。
		 * @param value 结点存储的数据。
		 */
		explicit Node(const T& value) : data_(value), prev_(nullptr), next_(nullptr) {
		}

		/**
		 * @brief 构造一个空结点，仅用于创建头结点（哨兵），data_ 用默认值填充。
		 * @note 因此 T 需要可默认构造。
		 */
		Node() : data_(), prev_(nullptr), next_(nullptr) {
		}
	};

	Node* head_;    // 头结点（哨兵）：next_ 指向首结点，prev_ 指向尾结点
	size_t size_;   // 链表中数据结点的个数（不含头结点）

public:
	/**
	 * @brief 构造一个空链表（同时创建头结点）。
	 */
	DoubleLinkedList();

	/**
	 * @brief 析构链表，释放包括头结点在内的所有结点内存。
	 */
	~DoubleLinkedList();

	/**
	 * @brief 拷贝构造，深拷贝另一条链表的全部结点（含头结点）。
	 * @param other 要拷贝的链表。
	 */
	DoubleLinkedList(const DoubleLinkedList& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一条链表的内容。
	 * @param other 要拷贝的链表。
	 * @return DoubleLinkedList& 自身引用，支持链式赋值。
	 */
	DoubleLinkedList& operator=(const DoubleLinkedList& other);

	/**
	 * @brief 判断链表是否为空（只有头结点）。
	 * @return true  链表为空。
	 * @return false 链表非空。
	 */
	bool empty() const;

	/**
	 * @brief 获取链表中当前元素个数。
	 * @return size_t 数据结点个数（不含头结点）。
	 */
	size_t size() const;

	/**
	 * @brief 清空链表，释放所有数据结点（保留头结点）。
	 */
	void clear();

	/**
	 * @brief 带越界检查的访问元素，O(n)。
	 * @param index 要访问的元素下标，合法范围 [0, size())。
	 * @return T& 元素的引用。
	 * @throws std::out_of_range 当 index >= size() 时抛出。
	 */
	T& at(size_t index);

	/**
	 * @brief 带越界检查的访问元素（const 版本），O(n)。
	 * @param index 要访问的元素下标，合法范围 [0, size())。
	 * @return const T& 元素的常量引用。
	 * @throws std::out_of_range 当 index >= size() 时抛出。
	 */
	const T& at(size_t index) const;

	/**
	 * @brief 查找指定值的第一个匹配项。
	 * @param target 要查找的目标值。
	 * @return int32_t 第一个匹配项的下标；未找到返回 -1。
	 */
	int32_t find(const T& target) const;

	/**
	 * @brief 在链表尾部插入一个元素，O(1)（尾结点由 head_->prev_ 直接得到）。
	 * @param value 要插入的值。
	 */
	void push_back(const T& value);

	/**
	 * @brief 在链表头部插入一个元素（即插入到第一个数据结点之前）。
	 * @param value 要插入的值。
	 */
	void push_front(const T& value);

	/**
	 * @brief 在指定下标位置插入一个元素。
	 * @param index 插入位置，合法范围 [0, size()]。
	 * @param value 要插入的值。
	 * @return true  插入成功。
	 * @return false 插入失败（index 越界）。
	 */
	bool insert(size_t index, const T& value);

	/**
	 * @brief 删除尾部元素，O(1)。
	 * @note 链表为空时不进行任何操作。
	 */
	void pop_back();

	/**
	 * @brief 删除头部元素，O(1)。
	 * @note 链表为空时不进行任何操作。
	 */
	void pop_front();

	/**
	 * @brief 删除指定下标的元素。
	 * @param index 要删除的元素下标，合法范围 [0, size())。
	 * @return true  删除成功。
	 * @return false 删除失败（index 越界或链表为空）。
	 */
	bool erase(size_t index);

	/**
	 * @brief 打印链表所有元素（调试用）。
	 */
	void print() const;
};

#include "DoubleLinkedList.inl"
