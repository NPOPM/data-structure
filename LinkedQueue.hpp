/*
	带头结点的链队
*/

#pragma once

#include <cstddef>
#include <stdexcept>
#include <iostream>
#include <new>

/**
 * @brief 链队（链式存储的队列，先进先出 FIFO）。
 *
 * 用一条带头结点的单链表实现：head_ 是一个不存储有效数据的头结点（哨兵），
 * head_->next_ 是队头结点，rear_ 是队尾结点。入队在 rear_ 之后接一个结点，
 * 出队摘掉 head_->next_，两端都是 O(1)。
 *
 * 为什么要单独存 rear_：单链表只能顺着 next_ 往后走，从队头走到队尾是 O(n)，
 * 队尾推不出来。这一点和循环顺序队相反——那里队尾下标可以由 front_ + size_
 * 算出来，所以只存一个指针就够；链表里必须把 rear_ 存下来。
 *
 * 为什么要头结点：出队时不用单独处理"改队头指针"这种特判；更关键的是出队
 * 摘掉最后一个结点之后，rear_ 退回 head_ 就表示空队，不会指向已释放的结点。
 *
 * 不变量：
 *  - head_ 永不为 nullptr；空队时 head_->next_ == nullptr 且 rear_ == head_；
 *  - 非空时 rear_ 指向最后一个数据结点，且 rear_->next_ == nullptr；
 *  - size_ 只统计数据结点个数，不包含头结点。
 *
 * @tparam T 队列中存储的元素类型。
 * @note 头结点用默认值构造，因此 T 需要可默认构造。
 */
template<typename T>
class LinkedQueue {

private:

	/**
	 * @brief 队结点，存储一个数据元素和指向下一个（更靠近队尾）结点的指针。
	 */
	struct Node {
		T     data_;   // 结点数据
		Node* next_;   // 指向下一个结点（更靠近队尾），nullptr 表示当前是队尾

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

	Node* head_;    // 头结点（哨兵），head_->next_ 指向队头结点
	Node* rear_;    // 队尾结点指针，空队时等于 head_
	size_t size_;   // 队列中数据结点的个数（不含头结点）

public:
	/**
	 * @brief 构造一个空队列（同时创建头结点，rear_ 指向头结点）。
	 */
	LinkedQueue();

	/**
	 * @brief 析构队列，释放包括头结点在内的所有结点内存。
	 */
	~LinkedQueue();

	/**
	 * @brief 拷贝构造，深拷贝另一个队列的全部结点（含头结点）。
	 * @param other 要拷贝的链队。
	 * @note 新队列的 rear_ 必须重新指到拷贝出来的尾结点上，不能照抄 other.rear_。
	 */
	LinkedQueue(const LinkedQueue& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个链队的内容。
	 * @param other 要拷贝的链队。
	 * @return LinkedQueue& 自身引用，支持链式赋值。
	 */
	LinkedQueue& operator=(const LinkedQueue& other);

	/**
	 * @brief 判断队列是否为空（只有头结点）。
	 * @return true  队列中没有任何元素。
	 * @return false 队列非空。
	 */
	bool empty() const;

	/**
	 * @brief 获取队列中当前元素个数。
	 * @return size_t 数据结点个数（不含头结点）。
	 */
	size_t size() const;

	/**
	 * @brief 清空队列，释放所有数据结点（保留头结点）。
	 * @note rear_ 要一并退回 head_，否则空队列里会留着一个悬空指针。
	 */
	void clear();

	/**
	 * @brief 入队，在 rear_ 之后接一个新结点，O(1)。
	 * @param value 要入队的值。
	 * @return true  入队成功。
	 * @return false 入队失败（申请结点内存失败）。
	 * @note 链队没有容量上限，false 表示内存耗尽。为了让返回值有真实意义，
	 *       申请结点时应当用 new (std::nothrow) Node(value)，申请不到返回
	 *       nullptr，此时函数返回 false，而不是抛 std::bad_alloc。
	 */
	bool push(const T& value);

	/**
	 * @brief 出队，摘掉并释放队头结点，O(1)。
	 * @return true  出队成功。
	 * @return false 出队失败（队列为空）。
	 * @note 如果摘掉的是最后一个结点，rear_ 必须退回 head_，否则它会指向已经
	 *       被释放的结点；这就是带头结点比不带头结点省事的地方。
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
	 * @note 顺着 head_->next_ 走一遍即可，不用递归，也不用临时容器。
	 */
	void print() const;
};

#include "LinkedQueue.inl"
