/*
	图（邻接矩阵）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <iomanip>
#include <stdexcept>

#include "Queue/CircularQueue.hpp"
#include "Stack/LinkedStack.hpp"

/**
 * @brief 有向/无向图的邻接矩阵存储，以及只依赖矩阵本身的图算法。
 *
 * 顶点编号固定为 0 .. n-1，n 在构造时给出并且不再改变；矩阵用一维数组按行优先
 * 存放（n * n 个格子），matrix_[u * n + v] 表示从 u 到 v 的边权。
 *
 * "没有边"用一个哨兵值表示（构造时传入 no_edge）：
 *  - 判断有无边用 has_edge()，它内部和自己比较，所以 no_edge 不会被当成边权用；
 *  - 所有求和的地方都先判 has_edge()，因此 no_edge 不会参与加法、不会溢出；
 *  - 约定调用者传一个"足够大但对加法安全"的值，常见写法是 INT_MAX / 2。
 *
 * 无向图的 add_edge(u, v, w) 会同时写入 (u, v) 和 (v, u) 两个格子，
 * 因此 degree() 返回的是"度"；有向图只写 (u, v)，degree() 返回出度。
 *
 * 支持自环（u == v）：只写对角线上的一个格子。自环在各类算法里的处理方式：
 *  - 遍历（dfs / bfs）会被访问标记自然跳过；
 *  - Prim 只在"未访问顶点"里挑边，自环的目标是自己、早已访问，不会入选；
 *  - Dijkstra 的松弛 dist[u] + w < dist[u] 在 w >= 0 时不成立，不会更新；
 *  - Floyd 的对角线初始化成 T()，只有负权自环才会推翻它（负权本身已超出约定）；
 *  - 拓扑排序里自环会让自己的入度 +1，于是自然被判成"有环"。
 *
 * 不变量：
 *  - 0 <= vertex_count_，matrix_ 至少有 vertex_count_ * vertex_count_ 个格子；
 *  - 无向图时矩阵关于主对角线对称（含对角线上的自环）；
 *  - 主对角线上的格子表示自环，值为 no_edge_ 表示没有自环。
 *
 * @tparam T 边权类型，要求是算术类型（int、long、double 等）：需要支持 + < ==，
 *         并且 T() 表示"距离 0"。
 */
template<typename T>
class AdjacencyMatrix {

private:

	T* matrix_;                 // 行优先的一维数组，n * n 个格子
	size_t vertex_count_;       // 顶点数 n
	T no_edge_;                 // "没有边"的哨兵值
	bool directed_;             // 是否有向

	/**
	 * @brief 检查顶点编号是否越界。
	 * @param v 顶点编号。
	 * @throws std::out_of_range v >= vertex_count_ 时抛出。
	 */
	void check_vertex(size_t v) const;

	/**
	 * @brief 把 (u, v) 换算成一维下标。
	 * @param u 起点编号。
	 * @param v 终点编号。
	 * @return size_t u * vertex_count_ + v。
	 * @note 不检查越界，调用者保证 u、v 合法。
	 */
	size_t index_of(size_t u, size_t v) const;

	/**
	 * @brief 取第 u 行的首地址，让调用处可以写成 row(u)[v]。
	 * @param u 行号（起点编号）。
	 * @return T* 第 u 行的首地址。
	 * @note 不检查越界；只是为了可读性，等价于 matrix_ + u * vertex_count_。
	 */
	T* row(size_t u);

	/**
	 * @brief const 版本的行首地址。
	 * @param u 行号（起点编号）。
	 * @return const T* 第 u 行的首地址。
	 */
	const T* row(size_t u) const;

	/**
	 * @brief 打印顶点编号，控制遍历输出里的空格。
	 * @param v 顶点编号。
	 * @param first 是否还没有打印过顶点，函数返回时置为 false。
	 */
	static void print_vertex(size_t v, bool& first);

public:

	/**
	 * @brief 构造一个有 n 个顶点、没有边的图。
	 * @param vertex_count 顶点数，允许为 0（此时任何 add_edge 都抛出）。
	 * @param no_edge "没有边"的哨兵值，注意要留出加法余量（如 INT_MAX / 2）。
	 * @param directed true 表示有向图，false（默认）表示无向图。
	 */
	explicit AdjacencyMatrix(size_t vertex_count, const T& no_edge, bool directed = false);

	/**
	 * @brief 析构图，释放矩阵内存。
	 */
	~AdjacencyMatrix();

	/**
	 * @brief 拷贝构造，深拷贝另一个邻接矩阵。
	 * @param other 要拷贝的图。
	 */
	AdjacencyMatrix(const AdjacencyMatrix& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个邻接矩阵。
	 * @param other 要拷贝的图。
	 * @return AdjacencyMatrix& 自身引用，支持链式赋值。
	 */
	AdjacencyMatrix& operator=(const AdjacencyMatrix& other);

	/**
	 * @brief 获取顶点数。
	 * @return size_t 顶点数 n。
	 */
	size_t vertex_count() const;

	/**
	 * @brief 获取边数。
	 * @return size_t 边的条数：无向图的每条边只算一次，自环也算一条。
	 */
	size_t edge_count() const;

	/**
	 * @brief 判断是否有向图。
	 * @return bool true 表示有向图。
	 */
	bool directed() const;

	/**
	 * @brief 判断 (u, v) 是否有边。
	 * @param u 起点编号。
	 * @param v 终点编号。
	 * @return bool 有边返回 true；格子里是哨兵值（没有边）返回 false。
	 * @note 允许 u == v（自环），这时查的是对角线上的格子。
	 * @throws std::out_of_range 编号越界时抛出。
	 */
	bool has_edge(size_t u, size_t v) const;

	/**
	 * @brief 取边权。
	 * @param u 起点编号。
	 * @param v 终点编号，允许和 u 相同（查自环）。
	 * @return T 边权；没有边时返回哨兵值 no_edge。
	 * @throws std::out_of_range 编号越界时抛出。
	 */
	T weight(size_t u, size_t v) const;

	/**
	 * @brief 加一条边（已存在则覆盖边权）。
	 * @param u 起点编号。
	 * @param v 终点编号，允许和 u 相同（加一个自环，只写对角线一个格子）。
	 * @param weight 边权，不能等于哨兵值（否则和"没有边"分不开）。
	 * @throws std::out_of_range 编号越界时抛出。
	 * @throws std::invalid_argument weight 等于哨兵值时抛出。
	 */
	void add_edge(size_t u, size_t v, const T& weight);

	/**
	 * @brief 删除一条边（不存在时什么也不做）。
	 * @param u 起点编号。
	 * @param v 终点编号。
	 * @throws std::out_of_range 编号越界时抛出。
	 */
	void remove_edge(size_t u, size_t v);

	/**
	 * @brief 求一个顶点的度。
	 * @param v 顶点编号。
	 * @return size_t 无向图返回度，有向图返回出度。
	 * @note 按图论惯例，无向图的一条自环对度的贡献是 2（一条边有两个端点）；
	 *       有向图的自环对出度贡献 1。
	 * @throws std::out_of_range 编号越界时抛出。
	 */
	size_t degree(size_t v) const;

	/**
	 * @brief 删掉所有边，保留顶点数和是否有向。
	 * @note 实现上是把每个格子都写成哨兵值，所以 clear() 之后 edge_count() == 0。
	 */
	void clear();

	/**
	 * @brief 以矩阵形式打印，每行一个顶点，行尾换行，O(n^2)。
	 * @note 没有边的位置打印哨兵值，方便核对。
	 */
	void print() const;

	/**
	 * @brief 从 start 出发深度优先遍历，按访问顺序打印顶点编号，行尾换行。
	 * @param start 起点编号。
	 * @throws std::out_of_range start 越界时抛出。
	 * @note 用链栈（LinkedStack）实现，不递归，所以深图也不会爆栈。
	 * @note 访问顺序与"教科书递归定义"完全一致：顶点是**出栈时**才标记并输出，
	 *       因此同一个顶点可能被多次入栈（每个邻点展开时都可能压它一次），
	 *       出栈时发现已访问过就跳过；也正因为入栈次数不定，这里用不限容量的链栈，
	 *       而 bfs 的队列容量固定为顶点数就够（每个顶点只会入队一次）。
	 * @note 只访问 start 能到达的顶点；邻接点按编号从小到大访问（从大到小入栈，
	 *       出栈时小的先出），所以同一张图的输出是确定的。
	 */
	void dfs(size_t start) const;

	/**
	 * @brief 从 start 出发广度优先遍历，按访问顺序打印顶点编号，行尾换行。
	 * @param start 起点编号。
	 * @throws std::out_of_range start 越界时抛出。
	 * @note 只访问 start 能到达的顶点；队列容量取顶点数，不会溢出。
	 * @note 邻接点按编号从小到大入队，所以同一张图的输出是确定的。
	 */
	void bfs(size_t start) const;

	/**
	 * @brief 求最小生成树的总权值（Prim 算法）。
	 * @return T 最小生成树的总权值；图不连通时返回哨兵值 no_edge。
	 * @throws std::invalid_argument 有向图时抛出：最小生成树只对无向图有定义。
	 * @note 顶点数为 0 或 1 时返回 T()（没有边）；自环永远不会被选中。
	 * @note 和 AdjacencyList::kruskal() 的结果必须相等，这是最好的自检测试。
	 */
	T prim() const;

	/**
	 * @brief 求单源最短路（Dijkstra 算法）。
	 * @param src 源点编号。
	 * @param dist 输出数组，长度至少 vertex_count_，写入 src 到每个顶点的最短距离；
	 *             不可达的位置写入哨兵值 no_edge。
	 * @param prev 可选的前驱数组，长度至少 vertex_count_；不为 nullptr 时写入每个顶点
	 *             在最短路上前一个顶点的编号，src 自身写 src，不可达写 vertex_count_。
	 * @throws std::out_of_range src 越界时抛出。
	 * @throws std::invalid_argument dist 为 nullptr 时抛出。
	 * @note 要求边权非负；有负权时结果不保证正确。
	 * @note prev 里"不可达"用 vertex_count_ 表示（不是哨兵边权，下标和边权不该混用）。
	 */
	void dijkstra(size_t src, T* dist, size_t* prev = nullptr) const;

	/**
	 * @brief 求多源最短路（Floyd 算法）。
	 * @param dist 输出数组，长度至少 vertex_count_ * vertex_count_，按行优先写入
	 *             每一对顶点的最短距离：dist[i * n + j] 表示 i 到 j 的距离，
	 *             不可达的位置写入哨兵值 no_edge。
	 * @param prev 可选的前驱数组，长度至少 vertex_count_ * vertex_count_；不为 nullptr 时
	 *             prev[i * n + j] 写入"从 i 到 j 的最短路上，j 的前一个顶点"：
	 *              - i == j 时写 i（自己到自己）；
	 *              - 不可达时写 vertex_count_（和 dijkstra 的约定一致）；
	 *              - 其余情况写路径上 j 的前驱下标。
	 * @throws std::invalid_argument dist 为 nullptr 时抛出。
	 * @note 不修改对象本身；内部直接在建好的 dist 上做三重循环。
	 * @note 对角线初始化成 T()（自己到自己是 0）；只有存在负权自环时才以自环权值为准，
	 *       而负权本身已经超出本类的约定，所以正常输入下对角线就是 0。
	 * @note prev 的语义和 dijkstra 完全一致（都是"j 的前一个顶点"），只是多了一维起点，
	 *       所以回溯 i → j 的写法和单源版一样：
	 *           size_t cur = j;
	 *           while (cur != i && cur != vertex_count_) { cur = prev[i * n + cur]; }
	 *       代价是多占 n * n 个 size_t，不需要路径时传 nullptr 即可。
	 * @note 更新规则：当 dist[i][j] 被"绕道 k"改进时，prev[i * n + j] = prev[k * n + j]
	 *       （新路径是 i → k → … → j，所以 j 的前驱仍然是 k 到 j 那条路径上的前驱）。
	 */
	void floyd(T* dist, size_t* prev = nullptr) const;

	/**
	 * @brief 拓扑排序（有向无环图），把排好的顶点编号写进调用者给的数组。
	 * @param order 输出数组，长度至少 vertex_count_；成功时 order[0 .. n-1] 是一个
	 *              合法的拓扑序（每条边都从前面的顶点指向后面的顶点）。
	 * @return bool true 表示排序成功；false 表示图中有环、不存在拓扑序，
	 *              此时 order 的内容不可用（可能只写了一部分）。
	 * @throws std::invalid_argument order 为 nullptr 时抛出。
	 * @note 只有有向图才有意义；在无向图上调用不会崩，但结果通常无意义。
	 * @note 返回 bool 而不是抛异常：环是"图的性质"，不是"调用方式错"，
	 *       和 prim() 遇到不连通时返回 no_edge 是同一个思路。
	 * @note 入度按"有多少条边指向该顶点"统计；入度为 0 的顶点按编号从小到大入队，
	 *       所以同一张图的输出是确定的；自环会让自己的入度至少为 1，因此被判成有环。
	 */
	bool topological_sort(size_t* order) const;
};

#include "AdjacencyMatrix.inl"
