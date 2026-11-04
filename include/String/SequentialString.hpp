/*
	顺序串（定长、紧缩格式）
*/

#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>

/**
 * @brief 顺序串（用一段连续的 char 数组存储字符，定长、紧缩格式）。
 *
 * 一个 char 存一个字符，1 字节/字符，是教材里说的紧缩格式；非紧缩格式让一个
 * 字符独占一个 int 单元，只为早期按字寻址方便，白浪费 4 倍空间，这里不采用。
 *
 * 串长由 size_ 记录，不依赖结尾的 '\0'：数组里可以存任意字符，'\0' 也行。
 * 只有 SequentialString(const char*) 这一个入口按 C 字符串处理，长度取到
 * 第一个 '\0' 为止。
 *
 * 容量在构造时固定，和顺序表、顺序栈一样：会让串变长的操作（concat、insert、
 * replace）在容量不够时返回 false，并保证 *this 保持原样；下标越界这类错误
 * 仍然抛 std::out_of_range。
 *
 * 不变量：
 *  - 0 <= size_ <= capacity_，有效字符是 data_[0 .. size_) 这一段；
 *  - 串内容不保证以 '\0' 结尾，data_ 也不保证可当 C 字符串使用。
 *
 * @note size() 是字节数，不是"字数"。UTF-8 下一个汉字占 3 字节，所以中文串的
 *       size() 会比肉眼看到的字数大。
 */
class SequentialString {

private:
	size_t capacity_;  // 最大容量（可存的字符个数，不含任何结束符）
	size_t size_;      // 当前串长
	char* data_;       // 字符数组，data_[0 .. size_) 是有效字符

public:
	/**
	 * @brief 构造一个空串，分配指定容量的存储空间。
	 * @param string_capacity 串的最大容量，允许为 0（此时任何写操作都失败）。
	 * @note 容量为 0 请写 SequentialString(static_cast<size_t>(0))。直接写
	 *       SequentialString(0) 会与 const char* 构造函数产生歧义（0 既能当整数
	 *       又能当空指针常量），编译器会报 ambiguous。
	 */
	explicit SequentialString(size_t string_capacity);

	/**
	 * @brief 用 C 字符串构造，串长和容量都等于 strlen(text)。
	 * @param text 以 '\0' 结尾的字符数组，不能是 nullptr。
	 * @note 长度是从内容里数出来的（数到第一个 '\0'）。容量恰好等于串长，没有
	 *       富余空间，之后 concat、insert、replace 都会因容量不足而失败。
	 */
	SequentialString(const char* text);

	/**
	 * @brief 用一段字符构造，串长和容量都直接取 count。
	 * @param text 字符数组，至少可读 count 个字符，不能是 nullptr。
	 * @param count 要拷贝的字符个数，也就是串长。
	 * @note 不按 '\0' 截断：原样拷贝 count 个字符，中途遇到 '\0' 也照拷，
	 *       所以串里可以包含 '\0'。语义和 std::string(const char*, size_t) 一致。
	 *       容量同样等于串长，没有富余空间。
	 */
	SequentialString(const char* text, size_t count);

	/**
	 * @brief 析构串，释放动态数组内存。
	 */
	~SequentialString();

	/**
	 * @brief 拷贝构造，深拷贝另一个串的全部字符。
	 * @param other 要拷贝的串。
	 */
	SequentialString(const SequentialString& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个串的内容。
	 * @param other 要拷贝的串。
	 * @return SequentialString& 自身引用，支持链式赋值。
	 */
	SequentialString& operator=(const SequentialString& other);

	/**
	 * @brief 判断串是否为空串。
	 * @return true  串长为 0。
	 * @return false 串长不为 0。
	 */
	bool empty() const;

	/**
	 * @brief 获取串长（字符个数，也就是字节数）。
	 * @return size_t 当前字符个数。
	 */
	size_t size() const;

	/**
	 * @brief 获取串的最大容量。
	 * @return size_t 最多可容纳的字符个数。
	 */
	size_t capacity() const;

	/**
	 * @brief 清空串，将串长置为 0（不释放内存）。
	 */
	void clear();

	/**
	 * @brief 带越界检查的访问字符。
	 * @param index 要访问的下标，合法范围 [0, size())。
	 * @return char& 字符的引用，可以直接修改。
	 * @throws std::out_of_range 当 index >= size() 时抛出。
	 */
	char& at(size_t index);

	/**
	 * @brief 带越界检查的访问字符（const 版本）。
	 * @param index 要访问的下标，合法范围 [0, size())。
	 * @return const char& 字符的常量引用。
	 * @throws std::out_of_range 当 index >= size() 时抛出。
	 */
	const char& at(size_t index) const;

	/**
	 * @brief 不带越界检查的访问字符。
	 * @param index 要访问的下标。
	 * @return char& 字符的引用。
	 * @note 越界时行为未定义，调用者需自行保证 index < size()。
	 */
	char& operator[](size_t index);

	/**
	 * @brief 不带越界检查的访问字符（const 版本）。
	 * @param index 要访问的下标。
	 * @return const char& 字符的常量引用。
	 * @note 越界时行为未定义，调用者需自行保证 index < size()。
	 */
	const char& operator[](size_t index) const;

	/**
	 * @brief 判断两个串是否完全相等，O(n)。
	 * @param other 要比较的串。
	 * @return true  长度相同且每个字符都相同。
	 * @return false 长度不同，或存在不同的字符。
	 * @note 只比较逻辑值（串长 + 内容），容量不参与比较：容量 3 的 "abc" 和
	 *       容量 10 里装着的 "abc" 相等。这样 equals 才和 compare() == 0 一致。
	 */
	bool equals(const SequentialString& other) const;

	/**
	 * @brief 按字典序比较两个串，O(n)。
	 * @param other 要比较的串。
	 * @return int 小于 0 表示当前串更小，等于 0 表示相等，大于 0 表示当前串更大。
	 * @note 逐字符按 unsigned char 比较；短串是长串前缀时，短串更小。
	 */
	int compare(const SequentialString& other) const;

	/**
	 * @brief 判断两个串是否相等。
	 * @param other 要比较的串。
	 * @return true  相等。
	 * @return false 不相等。
	 */
	bool operator==(const SequentialString& other) const;

	/**
	 * @brief 判断两个串是否不相等。
	 * @param other 要比较的串。
	 * @return true  不相等。
	 * @return false 相等。
	 */
	bool operator!=(const SequentialString& other) const;

	/**
	 * @brief 查找策略，用来在两种实现之间选择。
	 */
	enum class Strategy {
		Automatic,  // 模式串很短时用朴素匹配，否则用 KMP
		Naive,      // 暴力匹配，最坏 O(n * m)，不需要额外内存
		Kmp         // KMP + nextval，O(n + m)，需要 m 个 int 的临时数组
	};

	/**
	 * @brief 查找子串第一次出现的位置。
	 * @param target 要查找的子串。
	 * @param strategy 查找策略，默认 Automatic。
	 * @return int32_t 第一次出现的起始下标；未找到返回 -1。
	 * @note target 为空串时返回 0；target 比当前串长时返回 -1。
	 * @note 两种实现的结果完全一致，只是代价不同：朴素版最坏 O(n * m)、零分配；
	 *       KMP 版 O(n + m)、额外占用 O(m) 空间，失配时主串指针不回溯。
	 * @note Automatic 的判定规则：target 长度 <= 4 时用朴素（此时建 nextval 表的
	 *       分配开销大于它省下的比较），否则用 KMP。实测 n = 2000、m = 32 的最坏
	 *       情况，KMP 比朴素快约 4.6 倍。
	 * @note nextval 按 0 起始构造，nextval[0] = -1（等于严蔚敏教材里 1 起始的
	 *       next 值减 1）；它比 next 多跳一步：若回退到的字符和当前字符相同，
	 *       必然再次失配，就直接抄那一位的 nextval。
	 */
	int32_t find(const SequentialString& target, Strategy strategy = Strategy::Automatic) const;

	/**
	 * @brief 查找字符第一次出现的位置，O(n)。
	 * @param ch 要查找的字符。
	 * @return int32_t 第一次出现的下标；未找到返回 -1。
	 */
	int32_t find(char ch) const;

	/**
	 * @brief 求子串，返回一个新串（容量取实际取到的字符个数）。
	 * @param pos 子串的起始下标，合法范围 [0, size()]。
	 * @param count 要取的字符个数；超出串尾时自动截断到串尾。
	 * @return SequentialString 子串。
	 * @throws std::out_of_range 当 pos > size() 时抛出。
	 */
	SequentialString substr(size_t pos, size_t count) const;

	/**
	 * @brief 连接串，把 other 追加到当前串的末尾，O(m)。
	 * @param other 要追加的串。
	 * @return true  连接成功。
	 * @return false 连接失败（容量不足），此时当前串保持不变。
	 */
	bool concat(const SequentialString& other);

	/**
	 * @brief 插入子串，把 other 插到下标 pos 处，其后字符统一后移，O(n + m)。
	 * @param pos 插入位置，合法范围 [0, size()]。
	 * @param other 要插入的串。
	 * @return true  插入成功。
	 * @return false 插入失败（pos 越界或容量不足），此时当前串保持不变。
	 */
	bool insert(size_t pos, const SequentialString& other);

	/**
	 * @brief 删除子串，从下标 pos 起删除 count 个字符，其后字符统一前移，O(n)。
	 * @param pos 删除的起始下标，合法范围 [0, size())。
	 * @param count 要删除的字符个数；超出串尾时自动截断到串尾。
	 * @return true  删除成功。
	 * @return false 删除失败（pos 越界），此时当前串保持不变。
	 */
	bool erase(size_t pos, size_t count);

	/**
	 * @brief 替换子串，把所有不重叠出现的 target 都换成 replacement，O(n + m)。
	 * @param target 要被替换的子串。
	 * @param replacement 用来替换的串，允许为空串（等于删除）。
	 * @return true  替换成功（没有出现时也算成功）。
	 * @return false 替换失败（target 为空串，或替换后长度超过容量），
	 *               此时当前串保持不变。
	 * @note 单趟扫描：next 只构造一次，主串指针不回溯；结果先写进缓冲区，成功
	 *       才接管，所以失败不会留下改到一半的串。
	 * @note 匹配按"不重叠"处理："aaa" 把 "aa" 换成 "b" 得到 "ba"。
	 */
	bool replace(const SequentialString& target, const SequentialString& replacement);

	/**
	 * @brief 打印串（调试用），输出形如 "abc"；空串输出 ""。
	 */
	void print() const;

private:
	/**
	 * @brief 朴素查找（暴力匹配），O(n * m)，不分配额外内存。
	 * @param target 要查找的子串，不能为空串。
	 * @return int32_t 第一次出现的起始下标；未找到返回 -1。
	 * @note 从主串每个位置起逐字符比对，失配就整体右移一位重来。
	 */
	int32_t find_naive(const SequentialString& target) const;

	/**
	 * @brief KMP 查找，O(n + m)，额外占用 m 个 int 的 nextval 表。
	 * @param target 要查找的子串，不能为空串。
	 * @return int32_t 第一次出现的起始下标；未找到返回 -1。
	 * @note 失配时主串指针不回溯，靠 nextval 决定模式串跳到哪一位。
	 */
	int32_t find_kmp(const SequentialString& target) const;

	/**
	 * @brief 构造 KMP 的 nextval 表，O(m)。
	 * @param target 要构造表的模式串，长度至少为 1。
	 * @return int* new 出来的 int[target.size()]，调用者负责 delete[]。
	 * @note find_kmp 和 replace 共用这一份实现，改规则只改这里。
	 * @note 0 起始：nextval[0] = -1；若回退到的字符和当前字符相同，说明退过去
	 *       必然再次失配，就直接抄那一位的 nextval。
	 */
	static int* build_nextval(const SequentialString& target);
};

#include "SequentialString.inl"
