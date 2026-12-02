/*
	并查集（不相交集合）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

/**
 * @brief 并查集（disjoint set / union-find），维护"元素被分成几组"这种关系。
 *
 * 只支持两类操作：合并两个元素所在的组、查询两个元素是否同组。典型用途：
 *  - Kruskal 最小生成树里判断"加这条边会不会成环"；
 *  - 统计连通块个数；
 *  - 等价类合并。
 *
 * 内部用两个定长数组表示一片森林（下标 0 .. n-1，n 在构造时给出、不再改变）：
 *  - parent_[i] = i 的父结点；根满足 parent_[i] == i；
 *  - size_[根] = 该集合的元素个数，非根位置的值无意义。
 *
 * 两个优化（缺一个都会退化）：
 *  - 路径压缩：find 时把沿途结点直接挂到根下面，之后的查询几乎一步到位；
 *  - 按大小合并：unite 时把元素少的根挂到元素多的根下面，保证树高不退化。
 * 两个一起用时，find / unite 的均摊复杂度是 O(α(n))，α 是阿克曼函数的反函数，
 * 实际可视作常数。
 *
 * 不变量：
 *  - parent_ 构成森林：每个结点沿 parent_ 一路向上必然走到某个满足 parent_[x] == x 的根；
 *  - size_[根] 等于该集合的元素个数，各集合大小之和等于 n；
 *  - count_ 等于森林里根的个数，也就是当前集合个数。
 *
 * @note find / connected / size_of 会顺带做路径压缩（会修改 parent_），所以它们是
 *       非 const 成员函数；只有 size()、count()、print() 是 const 的。
 */
class UnionFind {

private:

	size_t* parent_;     // parent_[i] = i 的父结点；根是 parent_[i] == i
	size_t* size_;       // 只在根上有效：该集合的元素个数
	size_t count_;       // 当前集合个数，构造时 = n，每次真正合并后减一
	size_t vertex_size_; // 元素个数 n（构造时固定）

	/**
	 * @brief 检查下标是否越界。
	 * @param x 元素下标。
	 * @throws std::out_of_range x >= 元素个数时抛出。
	 */
	void check_index(size_t x) const;

public:

	/**
	 * @brief 构造 n 个元素，每个元素各成一个集合。
	 * @param n 元素个数，允许为 0（此时任何操作都会抛出越界）。
	 */
	explicit UnionFind(size_t n);

	/**
	 * @brief 析构并查集，释放两个数组。
	 */
	~UnionFind();

	/**
	 * @brief 拷贝构造，深拷贝另一个并查集的森林。
	 * @param other 要拷贝的并查集。
	 */
	UnionFind(const UnionFind& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个并查集的森林。
	 * @param other 要拷贝的并查集。
	 * @return UnionFind& 自身引用，支持链式赋值。
	 */
	UnionFind& operator=(const UnionFind& other);

	/**
	 * @brief 获取元素个数。
	 * @return size_t 元素个数 n。
	 */
	size_t size() const;

	/**
	 * @brief 获取当前集合个数。
	 * @return size_t 集合个数，初值为 n，每次真正合并后减一，O(1)。
	 */
	size_t count() const;

	/**
	 * @brief 找到 x 所在集合的根，并做路径压缩。
	 * @param x 元素下标。
	 * @return size_t 根的下标。
	 * @throws std::out_of_range x 越界时抛出。
	 * @note 会修改 parent_（把沿途结点直接挂到根下面），所以不是 const 成员函数。
	 */
	size_t find(size_t x);

	/**
	 * @brief 合并 x 和 y 所在的集合（按大小合并）。
	 * @param x 第一个元素下标。
	 * @param y 第二个元素下标。
	 * @return bool true 表示真的合并了；false 表示两者本来就在同一个集合里。
	 * @throws std::out_of_range 下标越界时抛出。
	 */
	bool unite(size_t x, size_t y);

	/**
	 * @brief 判断 x 和 y 是否属于同一个集合。
	 * @param x 第一个元素下标。
	 * @param y 第二个元素下标。
	 * @return bool 同集合返回 true。
	 * @throws std::out_of_range 下标越界时抛出。
	 */
	bool connected(size_t x, size_t y);

	/**
	 * @brief 求 x 所在集合的元素个数。
	 * @param x 元素下标。
	 * @return size_t 该集合的元素个数（至少为 1）。
	 * @throws std::out_of_range x 越界时抛出。
	 */
	size_t size_of(size_t x);

	/**
	 * @brief 恢复成 n 个单元素集合（等价于重新构造，但保留已分配的内存）。
	 */
	void clear();

	/**
	 * @brief 打印每个元素的父结点和每个集合的大小，O(n)。
	 * @note 第一行是 parent_ 数组，第二行是 size_ 数组（只有根的位置有意义），
	 *       第三行是当前集合个数。
	 */
	void print() const;
};

#include "UnionFind.inl"
