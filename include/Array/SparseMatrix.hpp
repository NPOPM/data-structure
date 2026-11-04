/*
	稀疏矩阵（三元组顺序表）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <sstream>

/**
 * @brief 稀疏矩阵（三元组顺序表，按行优先存放非零元素）。
 *
 * 只存非零元素，每个元素记成 (row, col, value) 三元组，并且按 (行, 列) 严格
 * 递增排列，所以既能省空间，又能像有序表一样归并、转置。
 *
 * 容量在构造时固定，表示"最多能存多少个非零元素"，和顺序表、顺序栈一样：
 * 需要新增非零元素的操作在容量不够时返回 false，并保证对象保持原样。
 *
 * 不变量：
 *  - 三元组按 (row_, col_) 严格递增排列，同一个位置不可能有两个三元组；
 *  - 不存值为 0 的三元组，值为 0 等价于"该位置没有元素"；
 *  - 0 <= count_ <= capacity_。
 *
 * @tparam T 元素类型，要求是算术类型（int、long、double 等），因为用 T() 表示 0。
 */
template<typename T>
class SparseMatrix {

private:

	/**
	 * @brief 三元组，记录一个非零元素的行号、列号和值。
	 * @note 三个成员都是值类型、不含资源，所以拷贝构造和拷贝赋值由编译器自动
	 *       生成（逐成员复制），这里不用手写；数组搬移、结果构造都靠它。
	 */
	struct Triple {
		size_t row_;    // 行号，从 0 开始
		size_t col_;    // 列号，从 0 开始
		T      value_;  // 非 0 的值

		/**
		 * @brief 构造一个三元组。
		 * @param row 行号。
		 * @param col 列号。
		 * @param value 非 0 的值。
		 */
		Triple(size_t row, size_t col, const T& value) : row_(row), col_(col), value_(value) {
		}

		/**
		 * @brief 构造一个空三元组，供 data_ = new Triple[capacity_] 时占位。
		 * @note 数组元素需要默认初始化，所以 T 需要可默认构造（算术类型都满足）。
		 */
		Triple() : row_(0), col_(0), value_() {
		}
	};

	size_t rows_;      // 矩阵的行数
	size_t cols_;      // 矩阵的列数
	size_t count_;     // 非零元素个数
	size_t capacity_;  // 最多能存多少个非零元素
	Triple* data_;     // 按行优先排列的三元组数组

	/**
	 * @brief 二分查找 (row, col) 应该插入的位置，O(log n)。
	 * @param row 行号。
	 * @param col 列号。
	 * @return size_t 第一个大于等于 (row, col) 的三元组下标；都不小于时返回 count_。
	 * @note 供 get 判断"该位置是否存在"、供 set 定位插入点和删除点使用。
	 */
	size_t lower_bound(size_t row, size_t col) const;

	/**
	 * @brief 朴素转置，O(cols * count)，不分配任何临时数组。
	 * @return SparseMatrix 转置后的新矩阵，容量等于非零元素个数。
	 * @note 外层按"原来的列"（也就是新的行）从 0 循环到 cols-1，内层扫一遍全部
	 *       三元组，把列号等于当前值的挑出来输出。内层是按原行号递增扫的，所以
	 *       输出天然按新的 (row, col) 递增，直接用 append 就满足不变量。
	 */
	SparseMatrix transpose_naive() const;

	/**
	 * @brief 快速转置，O(cols + count)，需要 2 * cols 个 size_t 的临时数组。
	 * @return SparseMatrix 转置后的新矩阵，容量等于非零元素个数。
	 * @note 先统计 num[col]（每列非零元个数），再用前缀和求 cpot[col]（每列在
	 *       结果里的起始下标），最后扫一遍三元组直接写到算好的位置上——计数排序
	 *       的思想。因为绕过了 append，写完要自己补 result.count_ = count_。
	 */
	SparseMatrix transpose_fast() const;

	/**
	 * @brief 交换 + 归并排序版转置，O(count log count)，与列数无关。
	 * @return SparseMatrix 转置后的新矩阵，容量等于非零元素个数。
	 * @note 先把每个三元组的 row_ 和 col_ 互换，再用自底向上归并排序按新的
	 *       (row, col) 重排。交换之后数组是按"新列"有序的，只交换不排序会破坏
	 *       有序性、让 lower_bound 失效，所以必须重排。
	 * @note 它是"宽而稀"时的最优实现：快速版要花 O(cols) 建 num/cpot，这里只碰
	 *       O(count) 个元素。实测 4 行 100 万列、100 个非零元：约 1.2 us，快速版
	 *       约 1629 us，朴素版约 30363 us。
	 * @note 排序用归并排序：O(count log count)、额外 count 个 Triple 的临时空间。
	 *       不要用插入排序，它 O(count^2)，count 到几千时就比快速转置还慢一个
	 *       数量级（实测 count=7969：插入 8575 us，归并 434 us）。
	 */
	SparseMatrix transpose_sort() const;

	/**
	 * @brief 判断行列下标是否越界，O(1)。
	 * @param row 行号。
	 * @param col 列号。
	 * @return true  越界，即 row >= rows_ 或 col >= cols_。
	 * @return false 在范围内，可以安全访问。
	 * @note 只做判断、不抛异常，具体怎么处理由调用者决定：get、set、append
	 *       各自抛出带自己函数名的 std::out_of_range。
	 */
	bool check_index(size_t row, size_t col) const;

public:
	/**
	 * @brief 构造一个空矩阵（没有非零元素）。
	 * @param rows 行数。
	 * @param cols 列数。
	 * @param capacity 最多能存多少个非零元素，允许为 0（此时任何新增都失败）。
	 */
	SparseMatrix(size_t rows, size_t cols, size_t capacity);

	/**
	 * @brief 从稠密二维数组构造，自动抽出其中的非零元素。
	 * @param dense 按行优先排列的稠密数组，至少要能读 rows * cols 个元素，不能是 nullptr。
	 * @param rows 行数。
	 * @param cols 列数。
	 * @note 容量取非零元素的个数，因此构造出来的矩阵没有富余容量。
	 */
	SparseMatrix(const T* dense, size_t rows, size_t cols);

	/**
	 * @brief 析构矩阵，释放三元组数组内存。
	 */
	~SparseMatrix();

	/**
	 * @brief 拷贝构造，深拷贝另一个稀疏矩阵的三元组。
	 * @param other 要拷贝的稀疏矩阵。
	 */
	SparseMatrix(const SparseMatrix& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个稀疏矩阵的内容。
	 * @param other 要拷贝的稀疏矩阵。
	 * @return SparseMatrix& 自身引用，支持链式赋值。
	 */
	SparseMatrix& operator=(const SparseMatrix& other);

	/**
	 * @brief 获取矩阵的行数。
	 * @return size_t 行数。
	 */
	size_t rows() const;

	/**
	 * @brief 获取矩阵的列数。
	 * @return size_t 列数。
	 */
	size_t cols() const;

	/**
	 * @brief 获取非零元素的个数。
	 * @return size_t 非零元素个数。
	 */
	size_t count() const;

	/**
	 * @brief 获取非零元素个数的上限。
	 * @return size_t 最多能存多少个非零元素。
	 */
	size_t capacity() const;

	/**
	 * @brief 判断矩阵里是否没有非零元素。
	 * @return true  没有非零元素。
	 * @return false 至少有一个非零元素。
	 */
	bool empty() const;

	/**
	 * @brief 清空矩阵，把所有非零元素删掉（不释放内存）。
	 */
	void clear();

	/**
	 * @brief 读取指定位置的元素，O(log n)。
	 * @param row 行号，合法范围 [0, rows())。
	 * @param col 列号，合法范围 [0, cols())。
	 * @return T 该位置的值；没有存三元组时返回 T()，也就是 0。
	 * @throws std::out_of_range 当行号或列号越界时抛出。
	 */
	T get(size_t row, size_t col) const;

	/**
	 * @brief 给指定位置赋值，O(n)。
	 * @param row 行号，合法范围 [0, rows())。
	 * @param col 列号，合法范围 [0, cols())。
	 * @param value 要写入的值；写 0 表示把该位置删掉（本来就没有也算成功）。
	 * @return true  赋值成功。
	 * @return false 赋值失败（需要新增非零元素，但容量已满），此时矩阵保持不变。
	 * @throws std::out_of_range 当行号或列号越界时抛出。
	 * @note 定位、判存在、判容量都在函数内部完成，调用者不需要算下标也不用
	 *       提前判容量；三种情况分别是"已有元素改值"、"没有元素则插入"、
	 *       "写 0 则删除"。
	 */
	bool set(size_t row, size_t col, const T& value);

	/**
	 * @brief 按行优先顺序在末尾追加一个非零元素，O(1)。
	 * @param row 行号，合法范围 [0, rows())。
	 * @param col 列号，合法范围 [0, cols())。
	 * @param value 非 0 的值。
	 * @throws std::out_of_range    当行号或列号越界时抛出。
	 * @throws std::invalid_argument 当 value 为 0 时抛出（稀疏矩阵不存 0）。
	 * @throws std::logic_error     当 (row, col) 不比已有的最后一个元素大时抛出，
	 *                              即必须按 (行, 列) 严格递增的顺序追加。
	 * @throws std::length_error    当非零元素个数已达容量时抛出。
	 * @note 给"手里已有一串按行优先排好的三元组、要批量建矩阵"用：每次 O(1)。
	 *       要往任意位置写、要改值或删除，用 set（O(n)）；或者先 append 建好
	 *       再 set 调整。
	 */
	void append(size_t row, size_t col, const T& value);

	/**
	 * @brief 转置策略，用来在三种实现之间选择。
	 */
	enum class Strategy {
		Automatic,  // 按矩阵形状自动挑一个（见 transpose 的说明）
		Naive,      // 朴素转置，O(cols * count)，不需要额外内存
		Fast,       // 快速转置，O(cols + count)，需要 2 * cols 个 size_t 的临时数组
		Sort        // 交换 + 归并排序，O(count log count)，需要 count 个 Triple 的临时数组
	};

	/**
	 * @brief 转置矩阵。
	 * @param strategy 转置策略，默认 Automatic。
	 * @return SparseMatrix 转置后的新矩阵，容量等于非零元素个数。
	 * @note 三种实现的结果完全一致，只是代价不同：
	 *       朴素   O(cols * count)、无临时内存，适合列数极少的窄矩阵；
	 *       快速   O(cols + count)、2 * cols 临时内存，适合中等列数的常见情况；
	 *       排序   O(count log count)、count 临时内存、与列数无关，适合"宽而稀"
	 *              （列数远大于非零元个数）。实测 4 行 100 万列时比快速版快千倍。
	 * @note Automatic 的判定规则（经验阈值）：
	 *       cols == 0 或 count <= 1 时随便挑一种；
	 *       cols <= 8          选 Naive（省掉分配）；
	 *       cols > count * 8   选 Sort（宽而稀）；
	 *       其余               选 Fast。
	 */
	SparseMatrix transpose(Strategy strategy = Strategy::Automatic) const;

	/**
	 * @brief 矩阵加法，O(count1 + count2)。
	 * @param other 要加的矩阵，行列数必须和当前矩阵相同。
	 * @return SparseMatrix 结果矩阵，容量按最坏情况取 count() + other.count()。
	 * @throws std::invalid_argument 当两个矩阵的行列数不同时抛出。
	 * @note 本质是归并两个按行优先排列的三元组表：位置相同则值相加，
	 *       和为 0 时不放进结果。
	 */
	SparseMatrix add(const SparseMatrix& other) const;

	/**
	 * @brief 矩阵乘法，O(count1 * count2 + rows * other.cols)。
	 * @param other 要乘的矩阵，other 的行数必须等于当前矩阵的列数。
	 * @return SparseMatrix 结果矩阵，容量等于结果中的非零元素个数。
	 * @throws std::invalid_argument 当 cols() != other.rows() 时抛出。
	 * @note 用一个临时的稠密累加数组（rows * other.cols 个元素）算，最后抽出
	 *       非零元素，实现简单但多花了 O(rows * other.cols) 的临时空间。
	 */
	SparseMatrix multiply(const SparseMatrix& other) const;

	/**
	 * @brief 打印三元组列表（调试用），形如 [(0,1,5), (1,2,3)]。
	 */
	void print() const;

	/**
	 * @brief 按完整网格打印矩阵（调试用），每行一行，元素之间用空格分隔。
	 * @note 0 也会打印出来，行数多的时候输出会很长。
	 */
	void print_grid() const;
};

#include "SparseMatrix.inl"
