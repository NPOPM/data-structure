/*
	哈希表（开放定址法）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "Text/AtomText.hpp"

/**
 * @brief 哈希表：开放定址法（open addressing）解决冲突，三种探测方式可选。
 *
 * 内部就是一个**槽数组**（没有链表），所有元素都直接放在槽里。发生冲突时按探测序列
 * 一个个往后试，直到找到空槽（插入）或找到目标（查找）：
 *
 *     线性探测     h, h+1, h+2, …
 *     二次探测     h, h+1², h-1², h+2², h-2², …
 *     双散列       h1, h1+h2, h1+2h2, …
 *
 * 三种方式的**数据布局完全相同**（都是槽数组 + 三态数组），只是"下一格怎么算"不同，
 * 所以探测方式做成本类的**成员属性**（`Probing probing_`）：构造时定下来，之后每次
 * 插入/查找/删除都按它算。为什么必须是"出生时定死"而不是"每次调用传参"——因为
 * **探测序列决定了每个 key 落在哪个槽**，如果一个对象中途换了探测方式，之前放进去
 * 的元素就再也找不到了。
 *
 * ## 删除为什么需要"墓碑"
 *
 * 开放定址法是靠"顺着探测序列一直找，遇到空槽才算没找到"来判定的。如果删除时直接把
 * 槽清成"空"，就会**截断探测链**：后面那些因为冲突而绕过来的元素就找不到了。所以
 * 删除只把槽标成 **Deleted（墓碑）**：
 *
 *     查找：遇到 Occupied 比较；遇到 Deleted 继续往下探；遇到 Empty 才停（没找到）
 *     插入：可以复用 Deleted 的槽（记下第一个墓碑，继续探到 Empty 或表尾再决定）
 *
 * ## 装填因子与失败
 *
 * α = n / capacity。开放定址法的性能随 α 上升急剧下降（α 接近 1 时探测次数爆炸），
 * 教材一般建议 **α 不超过 0.75**。本类就按这个上限工作：
 *
 *     插入前如果 (size_ + 1) > capacity_ * 0.75，直接返回 false（不自动扩容）；
 *
 * 想要更大空间，由调用者调用 `rehash(new_capacity)` 重建表。这样"装填因子越高，
 * 平均探测次数越长"这件事在测试里是能直接量出来的。
 *
 * 约定：
 *  - **不允许重复关键字**：insert 一个已经存在的 key 返回 false，表不变；
 *  - 容量（槽数）在构造时确定，取"不小于请求值、并且**被 4 除余 3 的质数**"
 *    （这样二次探测的 ±i² 交替序列能走遍整个表，见 `probe()` 的说明）；
 *  - 本类不自动扩容。
 *
 * 复杂度（α 是装填因子）：
 *  - 理想情况下 insert / erase / contains 是 O(1 / (1 - α)) 级别（线性探测成功查找约
 *    (1 + 1/(1-α)) / 2 次，二次探测和双散列更好）；
 *  - 最坏情况（大量冲突）退化成 O(n)；
 *  - print 是 O(capacity)。
 *
 * @tparam T 关键字类型，要求是**整型**（int、long、size_t 等），因为哈希函数直接把
 *         关键字当整数取模；负数会先转成 size_t（结果仍然是确定的）。
 */
template<typename T>
class OpenAddressingTable {

public:

	/**
	 * @brief 冲突时的探测方式（构造时定下来，之后不再改变）。
	 */
	enum class Probing {
		Linear,        // 线性探测：h, h+1, h+2, …
		Quadratic,     // 二次探测：h, h+1², h-1², h+2², h-2², …
		DoubleHashing  // 双散列：h1, h1+h2, h1+2h2, …
	};

private:

	/**
	 * @brief 槽的状态。
	 */
	enum class State {
		Empty,     // 从来没放过东西
		Occupied,  // 放着一个关键字
		Deleted    // 曾经放过、已经删掉（墓碑）
	};

	T*      slots_;     // 槽数组，只有 Occupied 的位置有意义
	State*  states_;    // 每个槽的状态，长度和 slots_ 相同
	size_t  capacity_;  // 槽数 m（被 4 除余 3 的质数）
	size_t  size_;      // 元素个数 n
	Probing probing_;   // 探测方式（成员属性，构造时定死）

	/**
	 * @brief 判断一个数是不是质数（试除法，只试到 sqrt(x)）。
	 * @param x 待判定的数。
	 * @return bool 是质数返回 true（0 和 1 返回 false）。
	 * @note 只试 6k±1 形式的因子（即 5,7,11,13,17,19…），比逐个试快一半多。
	 * @note 和 ChainedHashTable 里那份实现相同：只有十几行，重复一次换来两个类
	 *       互不依赖，比硬抽一个公共头文件划算。
	 */
	static bool is_prime(size_t x);

	/**
	 * @brief 求不小于 n 的、且"被 4 除余 3"的最小质数。
	 * @param n 下界。
	 * @return size_t 满足条件的质数（n <= 3 时返回 3）。
	 * @note 为什么加"被 4 除余 3"这个约束：二次探测用 ±i² 交替，
	 *       表长 p ≡ 3 (mod 4) 时这个序列恰好能走遍 p 个槽，保证一定能找到空位。
	 */
	static size_t next_prime(size_t n);

	/**
	 * @brief 哈希函数 h1：除留余数法，把关键字映射到 [0, capacity_)。
	 * @param key 关键字。
	 * @return size_t 槽下标。
	 */
	size_t hash_of(const T& key) const;

	/**
	 * @brief 双散列用的第二个哈希函数 h2。
	 * @param key 关键字。
	 * @return size_t 落在 [1, capacity_ - 1] 的步长，保证和质数表长互质，
	 *         所以 h1 + i*h2 能走遍所有槽。
	 */
	size_t hash2_of(const T& key) const;

	/**
	 * @brief 算"第 i 次探测"的槽下标。
	 * @param h1 起始下标（hash_of 的结果）。
	 * @param h2 双散列的步长（hash2_of 的结果；线性/二次探测用不到）。
	 * @param i 第几次探测，从 0 开始。
	 * @return size_t 槽下标，保证落在 [0, capacity_)。
	 * @note 三次探测的公式：
	 *       - Linear：      (h1 + i)
	 *       - Quadratic：   i 为奇数时 h1 + ((i+1)/2)²，i 为偶数时 h1 - (i/2)²
	 *       - DoubleHashing：(h1 + i * h2)
	 *       负数要加足够多个 capacity_ 回正（用"先加 capacity_ 再取模"的写法）。
	 */
	size_t probe(size_t h1, size_t h2, size_t i) const;

	/**
	 * @brief 沿探测序列查找 key，顺便算出"没找到时该插到哪里"。
	 *
	 * insert / erase / contains 三处都要做同样的事：从 h1 开始按探测序列一个槽一个槽
	 * 地看，遇到 Occupied 就比较、遇到 Deleted 就跳过（但记下来）、遇到 Empty 就说明
	 * key 不在表里。把这段逻辑收在这一个函数里，三处调用，就不会出现"某一处漏了墓碑
	 * 处理"这种难以发现的 bug。
	 *
	 * @param key 要查的关键字。
	 * @param found 输出参数：true 表示 key 确实在表里。
	 * @return size_t
	 *         - found 为 true 时：key 所在的那个槽；
	 *         - found 为 false 时：可以插入的槽——**优先复用探测途中最早遇到的墓碑**
	 *           （这样墓碑不会越积越多），没有墓碑才用第一个遇到的空槽；
	 *         - 探测了 capacity_ 次都没找到 key、也没有墓碑和空槽时，返回 capacity_，
	 *           表示"表满了，插不进去"（调用者据此返回 false）。
	 * @note 为什么"优先复用墓碑"：墓碑占着位置又没存数据，越积越多会让探测链变长、
	 *       性能退化；插入时顺手填掉最早的墓碑能缓解这个问题。
	 * @note 为什么"遇到 Empty 才能断定 key 不存在"：因为冲突时元素会绕到后面的槽，
	 *       探测链上的墓碑不能被当成"链的尽头"，否则会漏掉后面的 key。
	 */
	size_t find_slot(const T& key, bool& found) const;

	/**
	 * @brief 换成 new_capacity 个槽的新表，把现有元素全部重新插入（rehash 的内部实现）。
	 * @param new_capacity 新槽数，必须是已经算好的、被 4 除余 3 的质数。
	 * @note **不能 memcpy**：哈希值 `key % capacity_` 依赖表长，容量一变每个 key 的
	 *       位置就全变了，只能对每个 key 重新"算 h1 → 探测 → 落槽"。
	 * @note 只搬 Occupied 的元素，墓碑全部丢弃——所以重建之后探测链变短、
	 *       平均探测次数下降，这正是"装填因子高就扩容"能挽救性能的原因。
	 * @note 会释放旧的两份数组；调用前后 size_ 保持不变（函数内部先清零再累加）。
	 */
	void rebuild(size_t new_capacity);

public:

	/**
	 * @brief 构造一个空表。
	 * @param requested_capacity 期望的槽数，实际取"不小于它、且被 4 除余 3 的最小质数"。
	 * @param probing 探测方式，默认线性探测。
	 */
	explicit OpenAddressingTable(size_t requested_capacity, Probing probing = Probing::Linear);

	/**
	 * @brief 析构表，释放两个数组。
	 */
	~OpenAddressingTable();

	/**
	 * @brief 拷贝构造，深拷贝另一张表。
	 * @param other 要拷贝的表。
	 */
	OpenAddressingTable(const OpenAddressingTable& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一张表。
	 * @param other 要拷贝的表。
	 * @return OpenAddressingTable& 自身引用，支持链式赋值。
	 */
	OpenAddressingTable& operator=(const OpenAddressingTable& other);

	/**
	 * @brief 插入一个关键字。
	 * @param key 要插入的关键字。
	 * @return bool true 表示插入成功；false 表示表里已经有这个关键字，
	 *         或者装填因子已经到 0.75（本表不自动扩容）。
	 */
	bool insert(const T& key);

	/**
	 * @brief 删除一个关键字（只打墓碑，不真的清空槽）。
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
	 * @brief 获取元素个数（墓碑不算）。
	 * @return size_t 元素个数 n，O(1)。
	 */
	size_t size() const;

	/**
	 * @brief 获取槽数。
	 * @return size_t 槽数 m（构造时向上取到的质数）。
	 */
	size_t capacity() const;

	/**
	 * @brief 获取装填因子。
	 * @return double size / capacity，**永远小于 1**（开放定址法的上限）。
	 */
	double load_factor() const;

	/**
	 * @brief 获取当前的探测方式。
	 * @return Probing 构造时定下的探测方式（只读，没有 setter）。
	 */
	Probing probing() const;

	/**
	 * @brief 清空整张表（所有槽恢复成 Empty，槽数不变）。
	 */
	void clear();

	/**
	 * @brief 换一张更大的表，把所有元素重新插进去。
	 * @param requested_capacity 新的期望槽数，实际取质数。
	 * @return bool true 表示成功；false 表示新表放不下现有元素（或新槽数不足）。
	 * @note 重建之后墓碑全部消失，平均探测次数会明显下降——这正是"装填因子影响
	 *       性能"的直接体现。指针、指针内部的元素顺序都不保证保持。
	 */
	bool rehash(size_t requested_capacity);

	/**
	 * @brief 打印整张表，每个槽一行，行尾换行，O(capacity)。
	 * @note 格式是 `槽下标: 关键字` / `槽下标: (empty)` / `槽下标: (deleted)`。
	 *       关键字交给 atom_text::print（char 带单引号、std::string 带双引号）。
	 */
	void print() const;
};

#include "OpenAddressingTable.inl"
