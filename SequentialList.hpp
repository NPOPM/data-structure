/*
	顺序表
*/

#pragma once

#include <cstdint>
#include <cstddef>
#include <stdexcept>
#include <iostream>

/**
 * @brief 顺序表（动态数组实现的线性表）。
 *
 * @tparam T 顺序表中存储的元素类型。
 */
template<typename T>
class SequentialList {

private:
	size_t capacity_;  // 最大容量
	size_t size_;      // 当前长度
	T* arr_;           // 动态数组

public:
	/**
	 * @brief 构造顺序表，分配指定容量的存储空间。
	 *
	 * @param list_size 顺序表的最大容量。
	 */
	explicit SequentialList(size_t list_size);

	/**
	 * @brief 析构顺序表，释放动态数组内存。
	 */
	~SequentialList();

	/**
	 * @brief 拷贝构造，深拷贝另一个顺序表。
	 *
	 * @param other 要拷贝的顺序表。
	 */
	SequentialList(const SequentialList& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个顺序表的内容。
	 *
	 * @param other 要拷贝的顺序表。
	 * @return SequentialList& 自身引用，支持链式赋值。
	 */
	SequentialList& operator=(const SequentialList& other);

	/**
	 * @brief 判断顺序表是否为空。
	 *
	 * @return true  顺序表为空。
	 * @return false 顺序表非空。
	 */
	bool empty() const;

	/**
	 * @brief 判断顺序表是否已满。
	 *
	 * @return true  顺序表已满。
	 * @return false 顺序表未满。
	 */
	bool full() const;

	/**
	 * @brief 获取顺序表当前长度。
	 *
	 * @return size_t 当前元素个数。
	 */
	size_t size() const;

	/**
	 * @brief 获取顺序表最大容量。
	 *
	 * @return size_t 最大可存储的元素个数。
	 */
	size_t capacity() const;

	/**
	 * @brief 清空顺序表，将当前长度置为 0（不释放内存）。
	 */
	void clear();

	/**
	 * @brief 带越界检查的访问元素。
	 *
	 * @param index 要访问的元素下标。
	 * @return T& 元素的引用。
	 * @throws std::out_of_range 当 index >= size() 时抛出。
	 */
	T& at(size_t index);

	/**
	 * @brief 带越界检查的访问元素（const 版本）。
	 *
	 * @param index 要访问的元素下标。
	 * @return const T& 元素的常量引用。
	 * @throws std::out_of_range 当 index >= size() 时抛出。
	 */
	const T& at(size_t index) const;

	/**
	 * @brief 不带越界检查的访问元素。
	 *
	 * @param index 要访问的元素下标。
	 * @return T& 元素的引用。
	 * @note 越界时行为未定义，调用者需自行保证 index < size()。
	 */
	T& operator[](size_t index);

	/**
	 * @brief 不带越界检查的访问元素（const 版本）。
	 *
	 * @param index 要访问的元素下标。
	 * @return const T& 元素的常量引用。
	 * @note 越界时行为未定义，调用者需自行保证 index < size()。
	 */
	const T& operator[](size_t index) const;

	/**
	 * @brief 查找指定值的第一个匹配项。
	 *
	 * @param target 要查找的目标值。
	 * @return int32_t 第一个匹配项的下标；未找到返回 -1。
	 */
	int32_t find(const T& target) const;

	/**
	 * @brief 在顺序表尾部插入一个元素。
	 *
	 * @param value 要插入的值。
	 * @return true  插入成功。
	 * @return false 插入失败（顺序表已满）。
	 */
	bool push_back(const T& value);

	/**
	 * @brief 在指定下标位置插入一个元素，其后元素统一后移。
	 *
	 * @param index 插入位置，合法范围 [0, size()]。
	 * @param value 要插入的值。
	 * @return true  插入成功。
	 * @return false 插入失败（顺序表已满或 index 越界）。
	 */
	bool insert(size_t index, const T& value);

	/**
	 * @brief 删除尾部元素。
	 *
	 * @return true  删除成功。
	 * @return false 删除失败（顺序表为空）。
	 */
	bool pop_back();

	/**
	 * @brief 删除指定下标的元素，其后元素统一前移。
	 *
	 * @param index 要删除的元素下标，合法范围 [0, size())。
	 * @return true  删除成功。
	 * @return false 删除失败（index 越界）。
	 */
	bool erase(size_t index);

	/**
	 * @brief 打印顺序表所有元素（调试用）。
	 */
	void print() const;
};

#include "SequentialList.inl"