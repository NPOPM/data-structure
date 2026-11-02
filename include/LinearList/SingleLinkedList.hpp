/*
	不带头结点的单链表
*/

#pragma once

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>

/**
 * @brief 单向链表（链式存储的线性表）。
 *
 * @tparam T 链表中存储的元素类型。
 */
template<typename T>
class SingleLinkedList {
private:

	/**
	 * @brief 链表结点，存储一个元素和指向下一个结点的指针。
	 */
	struct Node {
		T     data_;   // 结点数据
		Node* next_;   // 指向下一个结点，nullptr 表示没有下一个

		/**
		 * @brief 构造一个结点，next 初始化为 nullptr。
		 * @param value 结点存储的数据。
		 */
		explicit Node(const T& value) : data_(value), next_(nullptr) {
		}
	};

	Node* head_;   // 头结点指针，nullptr 表示空链表
	size_t size_;   // 当前元素个数

public:
	/**
	 * @brief 构造一个空链表。
	 */
	SingleLinkedList();

	/**
	 * @brief 析构链表，释放所有结点内存。
	 */
	~SingleLinkedList();

	/**
	 * @brief 拷贝构造，深拷贝另一条链表的全部结点。
	 * @param other 要拷贝的链表。
	 */
	SingleLinkedList(const SingleLinkedList& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一条链表的内容。
	 * @param other 要拷贝的链表。
	 * @return SingleLinkedList& 自身引用，支持链式赋值。
	 */
	SingleLinkedList& operator=(const SingleLinkedList& other);

	/**
	 * @brief 判断链表是否为空。
	 * @return true  链表为空。
	 * @return false 链表非空。
	 */
	bool empty() const;

	/**
	 * @brief 获取链表中当前元素个数。
	 * @return size_t 结点个数。
	 */
	size_t size() const;

	/**
	 * @brief 清空链表，释放所有结点内存。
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
	 * @brief 在链表尾部插入一个元素。
	 * @param value 要插入的值。
	 */
	void push_back(const T& value);

	/**
	 * @brief 在链表头部插入一个元素。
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
	 * @brief 删除尾部元素。
	 * @note 链表为空时不做任何操作。
	 */
	void pop_back();

	/**
	 * @brief 删除头部元素。
	 * @note 链表为空时不做任何操作。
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

#include "SingleLinkedList.inl"