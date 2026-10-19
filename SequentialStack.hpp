/*
	顺序栈
*/

#pragma once

#include <cstddef>
#include <stdexcept>
#include <iostream>

/**
 * @brief 顺序栈（用一段连续内存实现的栈，后进先出 LIFO）。
 *
 * 容量在构造时固定，因此压栈可能因栈满而失败（返回 false），
 * 和顺序表一样需要调用者检查返回值。
 *
 * @tparam T 栈中存储的元素类型。
 */
template<typename T>
class SequentialStack {

private:
	size_t capacity_;  // 最大容量
	size_t size_;      // 当前元素个数，也就是栈顶下标 + 1
	T* arr_;           // 动态数组，arr_[0] 是栈底，arr_[size_ - 1] 是栈顶

public:
	/**
	 * @brief 构造顺序栈，分配指定容量的存储空间。
	 *
	 * @param stack_size 栈的最大容量。
	 */
	explicit SequentialStack(size_t stack_size);

	/**
	 * @brief 析构顺序栈，释放动态数组内存。
	 */
	~SequentialStack();

	/**
	 * @brief 拷贝构造，深拷贝另一个顺序栈。
	 *
	 * @param other 要拷贝的顺序栈。
	 */
	SequentialStack(const SequentialStack& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个顺序栈的内容。
	 *
	 * @param other 要拷贝的顺序栈。
	 * @return SequentialStack& 自身引用，支持链式赋值。
	 */
	SequentialStack& operator=(const SequentialStack& other);

	/**
	 * @brief 判断栈是否为空。
	 *
	 * @return true  栈中没有任何元素。
	 * @return false 栈非空。
	 */
	bool empty() const;

	/**
	 * @brief 判断栈是否已满。
	 *
	 * @return true  元素个数已达到容量，不能再压栈。
	 * @return false 还有空位。
	 */
	bool full() const;

	/**
	 * @brief 获取栈中当前元素个数。
	 *
	 * @return size_t 元素个数。
	 */
	size_t size() const;

	/**
	 * @brief 获取栈的最大容量。
	 *
	 * @return size_t 最大可容纳的元素个数。
	 */
	size_t capacity() const;

	/**
	 * @brief 清空栈，将元素个数置为 0（不释放内存）。
	 */
	void clear();

	/**
	 * @brief 压栈，把元素放到栈顶。
	 *
	 * @param value 要压入的值。
	 * @return true  压栈成功。
	 * @return false 压栈失败（栈已满）。
	 */
	bool push(const T& value);

	/**
	 * @brief 弹栈，删除栈顶元素。
	 *
	 * @return true  弹栈成功。
	 * @return false 弹栈失败（栈为空）。
	 */
	bool pop();

	/**
	 * @brief 访问栈顶元素。
	 *
	 * @return T& 栈顶元素的引用，可以直接修改。
	 * @throws std::out_of_range 当栈为空时抛出。
	 */
	T& top();

	/**
	 * @brief 访问栈顶元素（const 版本）。
	 *
	 * @return const T& 栈顶元素的常量引用。
	 * @throws std::out_of_range 当栈为空时抛出。
	 */
	const T& top() const;

	/**
	 * @brief 打印栈中所有元素（调试用），从栈底到栈顶。
	 */
	void print() const;
};

#include "SequentialStack.inl"
