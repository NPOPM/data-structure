/*
	循环顺序队
*/

#pragma once

#include <cstddef>
#include <stdexcept>
#include <iostream>

/**
 * @brief 循环队列（用一段连续内存实现的队列，先进先出 FIFO）。
 *
 * 数组在逻辑上首尾相接成一个环：出队之后空出来的格子会被后面的入队重新
 * 利用，不需要整体搬家，所以 push 和 pop 都是 O(1)。
 *
 * 只维护"队头下标 + 元素个数"两个状态，而不是教材上那种 front/rear 双指针：
 *  - 双指针下，判空的 front == rear 和判满的 (rear + 1) % capacity == front
 *    只差一格，为了区分开就必须永远空出一格，于是容量 N 只能装 N - 1 个元素；
 *  - 这里用 size_ 判空判满（size_ == 0 / size_ == capacity_），零歧义，
 *    N 个格子全部可用，size() 也不必靠两个下标相减算出来。
 * 队尾下标不单独保存，需要时由 (front_ + size_) % capacity_ 推出来。
 *
 * 下标约定：存下来的 front_ 始终归一化在 [0, capacity_) 内；只有"由 front_ 加
 * 偏移推出物理下标"的地方才取模，像 arr_[front_] 这种直接下标不用取模。
 *
 * 不变量：
 *  - 0 <= front_ < capacity_，队头元素在 arr_[front_]；
 *  - 0 <= size_ <= capacity_，队尾元素在 arr_[(front_ + size_ - 1) % capacity_]；
 *  - size_ 是判断空、满的唯一依据。
 *
 * @tparam T 队列中存储的元素类型。
 * @note 容量允许为 0（new T[0] 是合法的），此时队列一直是满的，任何 push
 *       都返回 false，和顺序表、顺序栈的口径一致。
 */
template<typename T>
class CircularQueue {

private:
	size_t capacity_;  // 最大容量，N 个格子全部可用（不用空出一格）
	size_t front_;     // 队头元素下标，始终归一化在 [0, capacity_) 内
	size_t size_;      // 当前元素个数，判空判满的唯一依据
	T* arr_;           // 动态数组，逻辑上首尾相接成环

public:
	/**
	 * @brief 构造一个空队列，分配指定容量的存储空间。
	 * @param queue_size 队列的最大容量，允许为 0。
	 */
	explicit CircularQueue(size_t queue_size);

	/**
	 * @brief 析构队列，释放动态数组内存。
	 */
	~CircularQueue();

	/**
	 * @brief 拷贝构造，深拷贝另一个循环队列。
	 * @param other 要拷贝的循环队列。
	 * @note 整个数组按原样复制，环形布局和 front_ 都保持不变，不需要摊平。
	 */
	CircularQueue(const CircularQueue& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个循环队列的内容。
	 * @param other 要拷贝的循环队列。
	 * @return CircularQueue& 自身引用，支持链式赋值。
	 */
	CircularQueue& operator=(const CircularQueue& other);

	/**
	 * @brief 判断队列是否为空。
	 * @return true  队列中没有任何元素。
	 * @return false 队列非空。
	 */
	bool empty() const;

	/**
	 * @brief 判断队列是否已满。
	 * @return true  元素个数已达到容量，不能再入队。
	 * @return false 还有空位。
	 */
	bool full() const;

	/**
	 * @brief 获取队列中当前元素个数。
	 * @return size_t 元素个数。
	 */
	size_t size() const;

	/**
	 * @brief 获取队列的最大容量。
	 * @return size_t 最大可容纳的元素个数。
	 */
	size_t capacity() const;

	/**
	 * @brief 清空队列，将元素个数置为 0（不释放内存）。
	 * @note 顺便把 front_ 归零，让空队列只有一种状态，便于调试。
	 */
	void clear();

	/**
	 * @brief 入队，把元素放到队尾。
	 * @param value 要入队的值。
	 * @return true  入队成功。
	 * @return false 入队失败（队列已满）。
	 * @note 队尾的物理下标是 (front_ + size_) % capacity_；必须先判断 full()
	 *       再取模，否则容量为 0 时取模就是除零。
	 */
	bool push(const T& value);

	/**
	 * @brief 出队，删除队头元素，O(1)。
	 * @return true  出队成功。
	 * @return false 出队失败（队列为空）。
	 * @note 只把 front_ 往后挪一格并对容量取模，不搬元素；空出来的格子留给
	 *       后面的入队使用。
	 */
	bool pop();

	/**
	 * @brief 访问队头元素。
	 * @return T& 队头元素的引用，可以直接修改。
	 * @throws std::out_of_range 当队列为空时抛出。
	 */
	T& front();

	/**
	 * @brief 访问队头元素（const 版本）。
	 * @return const T& 队头元素的常量引用。
	 * @throws std::out_of_range 当队列为空时抛出。
	 */
	const T& front() const;

	/**
	 * @brief 访问队尾元素。
	 * @return T& 队尾元素的引用，可以直接修改。
	 * @throws std::out_of_range 当队列为空时抛出。
	 */
	T& back();

	/**
	 * @brief 访问队尾元素（const 版本）。
	 * @return const T& 队尾元素的常量引用。
	 * @throws std::out_of_range 当队列为空时抛出。
	 */
	const T& back() const;

	/**
	 * @brief 打印队列中所有元素（调试用），从队头到队尾，也就是元素出队的顺序。
	 * @note 遍历时让 i 从 0 数到 size_，物理下标取 (front_ + i) % capacity_；
	 *       不要从 size_ - 1 往下递减，size_t 减到 0 之后再减会回绕成 SIZE_MAX。
	 */
	void print() const;
};

#include "CircularQueue.inl"
