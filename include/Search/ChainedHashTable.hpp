/*
	哈希表（拉链法）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "Text/AtomText.hpp"

/**
 * @brief 哈希表：拉链法（separate chaining，也叫链地址法）解决冲突。
 *
 * 内部是一个"桶数组"，每个桶挂一条链表，放在同一个桶里的关键字都进那条链表：
 *
 *     桶 0: 21 -> 11 -> 1
 *     桶 1: 22
 *     桶 2: （空）
 *
 * 哈希函数用**除留余数法**：`hash = key % bucket_count`（`T` 是整型，直接取模）。
 * 桶数在构造时确定，并**向上取到最近的质数**，这样取模后分布更均匀。
 *
 * 为什么用拉链法（对比 OpenAddressingTable 的开放定址法）：
 *  - 没有"聚集"问题：落进同一个桶的元素按链表排，不会挤占别的桶；
 *  - 装填因子可以大于 1（平均每条链表长于 1 个结点也不影响正确性）；
 *  - 删除简单：从链表里摘掉结点即可，**不需要墓碑**（开放定址法就必须有）。
 *  代价是多一次指针跳转，缓存局部性不如开放定址法。
 *
 * 约定：
 *  - **不允许重复关键字**：insert 一个已经存在的 key 返回 false，表不变；
 *  - 插入用**头插法**（新结点成为该桶链表的第一个），和邻接表的做法一致；
 *  - 容量（桶数）在构造时定死，需要更多空间时由调用者自己决定；本类不自动扩容。
 *
 * 复杂度（n = 元素个数，m = 桶数，α = n/m 是装填因子）：
 *  - 理想情况下（哈希均匀）insert / erase / contains 都是 O(1 + α)；
 *  - 最坏情况（所有 key 落进同一个桶）退化成链表，O(n)；
 *  - print 是 O(n + m)。
 *
 * @tparam T 关键字类型，要求是**整型**（int、long、size_t 等），因为哈希函数直接把
 *         关键字当整数取模；负数会先转成 size_t（结果仍然是确定的）。
 */
template<typename T>
class ChainedHashTable {

private:

	/**
	 * @brief 链表结点：一个关键字 + 指向同桶下一个结点的指针。
	 */
	struct Node {
		T     key_;    // 关键字
		Node* next_;   // 同一个桶里的下一个结点，可能为 nullptr

		/**
		 * @brief 构造一个结点。
		 * @param key 关键字。
		 * @param next 下一个结点。
		 */
		Node(const T& key, Node* next);
	};

	Node** buckets_;       // 桶数组，每个元素是一条链表的头指针（空桶为 nullptr）
	size_t bucket_count_;  // 桶的个数 m（质数）
	size_t size_;          // 元素个数 n

	/**
	 * @brief 判断一个数是不是质数（试除法，只试到 sqrt(x)）。
	 * @param x 待判定的数。
	 * @return bool 是质数返回 true（0 和 1 返回 false）。
	 * @note 只试 6k±1 形式的因子（即 5,7,11,13,17,19…），比逐个试快一半多。
	 * @note 和 OpenAddressingTable 里那份实现相同：只有十几行，重复一次换来两个类
	 *       互不依赖，比硬抽一个公共头文件划算。
	 */
	static bool is_prime(size_t x);

	/**
	 * @brief 求不小于 n 的最小质数。
	 * @param n 下界。
	 * @return size_t 满足条件的质数（n <= 2 时返回 2）。
	 * @note 用来把"请求的桶数"修正成质数；和 OpenAddressingTable 里的版本不同，
	 *       这里没有额外约束（不需要被 4 除余 3）。
	 */
	static size_t next_prime(size_t n);

	/**
	 * @brief 除留余数法：把关键字映射到 [0, bucket_count_) 里的桶下标。
	 * @param key 关键字。
	 * @return size_t 桶下标。
	 */
	size_t hash_of(const T& key) const;

	/**
	 * @brief 在某个桶的链表里查找一个关键字。
	 * @param bucket 桶下标。
	 * @param key 要查的关键字。
	 * @return Node* 找到返回结点指针，找不到返回 nullptr。
	 */
	Node* find_node(size_t bucket, const T& key) const;

	/**
	 * @brief 释放一整条链表。
	 * @param head 链表头，允许为 nullptr。
	 */
	static void destroy_list(Node* head);

public:

	/**
	 * @brief 构造一个空表。
	 * @param requested_capacity 期望的桶数，实际桶数取"不小于它的最小质数"（至少 2）。
	 */
	explicit ChainedHashTable(size_t requested_capacity);

	/**
	 * @brief 析构表，释放所有链表结点和桶数组。
	 */
	~ChainedHashTable();

	/**
	 * @brief 拷贝构造，深拷贝另一张表。
	 * @param other 要拷贝的表。
	 */
	ChainedHashTable(const ChainedHashTable& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一张表。
	 * @param other 要拷贝的表。
	 * @return ChainedHashTable& 自身引用，支持链式赋值。
	 */
	ChainedHashTable& operator=(const ChainedHashTable& other);

	/**
	 * @brief 插入一个关键字（头插到对应桶的链表）。
	 * @param key 要插入的关键字。
	 * @return bool true 表示插入成功；false 表示表里已经有这个关键字。
	 */
	bool insert(const T& key);

	/**
	 * @brief 删除一个关键字。
	 * @param key 要删除的关键字。
	 * @return bool true 表示删除成功；false 表示表里没有这个关键字。
	 */
	bool erase(const T& key);

	/**
	 * @brief 判断关键字是否存在。
	 * @param key 要查的关键字。
	 * @return bool 存在返回 true。
	 */
	bool contains(const T& key) const;

	/**
	 * @brief 判断表是否为空。
	 * @return bool 空表返回 true，O(1)。
	 */
	bool empty() const;

	/**
	 * @brief 获取元素个数。
	 * @return size_t 元素个数 n，O(1)。
	 */
	size_t size() const;

	/**
	 * @brief 获取桶数。
	 * @return size_t 桶数 m（构造时向上取到的质数）。
	 */
	size_t bucket_count() const;

	/**
	 * @brief 获取装填因子。
	 * @return double size / bucket_count，**可以大于 1**（这是拉链法的特性）。
	 */
	double load_factor() const;

	/**
	 * @brief 清空整张表（桶数不变）。
	 */
	void clear();

	/**
	 * @brief 打印整张表，每个桶一行，行尾换行，O(n + m)。
	 * @note 格式是 `桶下标: 关键字 关键字`，桶里没有元素时只打印 `桶下标:`；
	 *       关键字交给 atom_text::print（char 带单引号、std::string 带双引号），
	 *       链表顺序就是头插产生的逆序（最后插入的排在最前面）。
	 */
	void print() const;
};

#include "ChainedHashTable.inl"
