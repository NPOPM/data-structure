/*
	图（邻接表）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "Queue/CircularQueue.hpp"
#include "Set/UnionFind.hpp"
#include "Stack/LinkedStack.hpp"

/**
 * @brief 有向/无向图的邻接表存储，以及适合"遍历边"的图算法。
 *
 * 顶点编号固定为 0 .. n-1，n 在构造时给出、不再改变。每个顶点挂一条单链表，
 * 链表里每个结点表示"从该顶点出发的一条边"（终点 + 权值）。所以：
 *  - 空间是 O(n + m)，稀疏图比邻接矩阵的 O(n²) 省得多；
 *  - 遍历一个顶点的所有出边是 O(度数)，而邻接矩阵要 O(n)；
 *  - 反过来，"u 到 v 有没有边"要扫 u 的链表，是 O(度数)，不如矩阵的 O(1)。
 *
 * 因此这个类负责的算法都是"要遍历边"的：kruskal、topological_sort、dfs、bfs；
 * 而需要整张矩阵的 prim、dijkstra、floyd 放在 AdjacencyMatrix 里。这不是随手分的，
 * 而是"存储结构决定算法效率"的直接体现：
 *  - kruskal 要收集全部边：邻接表 O(n + m)，邻接矩阵要扫 O(n²) 个格子；
 *  - 拓扑排序同理；dfs / bfs 在稀疏图上用邻接表省空间；
 *  - prim / dijkstra (O(n²) 版) / floyd 本来就要反复看整行整列，矩阵更合适。
 *
 * @warning 加边用**头插法**，所以遍历一个顶点的邻居时，顺序是**插入的逆序**。
 *          例如 add_edge(0,1) 之后再 add_edge(0,2)，0 的链表是 2 -> 1，
 *          dfs / bfs 会先访问 2。想让输出和邻接矩阵版一致，就按"从大到小"的顺序加边。
 *
 * 关于哨兵值 no_edge：邻接表**存储上并不需要它**——"没有边"就是"链表里没有这个结点"，
 * 不像邻接矩阵那样必须在格子里放一个值来占位。它只用来解决接口上的两个问题：
 *  1. weight(u, v) 声明成返回 T，没有这条边时只能返回一个特定的值（C++ 不能返回"空"），
 *     这个值就是 no_edge；矩阵版的 weight() 语义完全相同，于是两个图类的接口可以互换，
 *     算法代码（包括测试）不用为"两种存储"各写一份；
 *  2. 由 ① 推出来的限制：add_edge 不允许传入等于 no_edge 的权值，否则 weight() 的返回值
 *     就分不清"没有这条边"和"有这条边、权值恰好是哨兵"，所有靠
 *     "weight(u, v) == no_edge 就是没有边"来判断的代码都会出错。
 * 所以这不是"照抄邻接矩阵"，而是 weight() 返回值契约的一部分。
 *
 * 不变量：
 *  - heads_ 有 vertex_count_ 个元素，heads_[v] 指向 v 的出边链表（可能为 nullptr）；
 *  - edge_count_ 等于"边的条数"，无向图的每条边只算一次（自环也只算一次）；
 *  - 无向图里 (u, v) 和 (v, u) 总是同时存在或同时不存在；自环只在 u 自己的链表里出现一次。
 *
 * @tparam T 边权类型，要求是算术类型（int、long、double 等）：需要支持 + < ==，
 *         并且 T() 表示"距离 0"。
 */
template<typename T>
class AdjacencyList {

private:

	/**
	 * @brief 链表里的一个结点，表示一条出边。
	 */
	struct EdgeNode {
		size_t to_;        // 终点编号
		T weight_;         // 边权
		EdgeNode* next_;   // 同一顶点的下一条出边

		/**
		 * @brief 构造一个边结点。
		 * @param to 终点编号。
		 * @param weight 边权。
		 * @param next 下一条出边（头插时传原来的链表头）。
		 */
		EdgeNode(size_t to, const T& weight, EdgeNode* next);
	};

	/**
	 * @brief kruskal 用的边表条目：一条边的两个端点和权值。
	 * @note 三个成员都是值类型、不含资源，拷贝赋值由编译器自动生成。
	 */
	struct WeightedEdge {
		size_t u_;      // 起点编号
		size_t v_;      // 终点编号
		T      weight_; // 边权
	};

	EdgeNode** heads_;       // 每个顶点一条出边链表，长度 vertex_count_
	size_t vertex_count_;    // 顶点数 n
	size_t edge_count_;      // 边的条数（无向图每条边只算一次）
	T no_edge_;              // "没有边"的哨兵值
	bool directed_;          // 是否有向

	/**
	 * @brief 检查顶点编号是否越界。
	 * @param v 顶点编号。
	 * @throws std::out_of_range v >= vertex_count_ 时抛出。
	 */
	void check_vertex(size_t v) const;

	/**
	 * @brief 在 u 的出边链表里找指向 v 的结点。
	 * @param u 起点编号。
	 * @param v 终点编号。
	 * @return EdgeNode* 找到返回结点指针，没有这条边返回 nullptr。
	 * @note 不检查越界，调用者保证 u、v 合法；O(u 的度数)。
	 */
	EdgeNode* find_edge(size_t u, size_t v) const;

	/**
	 * @brief 从 u 的出边链表里摘掉指向 v 的结点并释放它。
	 * @param u 起点编号。
	 * @param v 终点编号（允许和 u 相同，即自环）。
	 * @return bool 找到并摘掉返回 true；没有这条边返回 false。
	 * @note 不检查越界，调用者保证 u、v 合法；O(u 的度数)。
	 * @note 摘掉的是"第一个"匹配的结点。正常状态下同一条链表里不会有两个指向 v 的结点
	 *       （add_edge 会查重），所以不需要考虑重复。
	 * @note 无向图的调用者要记得把 (v, u) 也摘一次——两条链表是两个独立的结点。
	 */
	bool detach_edge(size_t u, size_t v);

	/**
	 * @brief 释放一整条出边链表（只删结点，不修改 heads_）。
	 * @param head 链表头，允许为 nullptr。
	 * @note 析构、clear、拷贝赋值里都要用，抽出来避免同一段循环写三遍。
	 */
	static void destroy_list(EdgeNode* head);

	/**
	 * @brief 打印顶点编号，控制遍历输出里的空格。
	 * @param v 顶点编号。
	 * @param first 是否还没有打印过顶点，函数返回时置为 false。
	 */
	static void print_vertex(size_t v, bool& first);

	/**
	 * @brief 把边表按权值升序排序（kruskal 的入口，稳定归并排序）。
	 * @param edges 边表，允许为 nullptr（此时 count 必须为 0）。
	 * @param count 边的条数。
	 * @note 内部只分配一次 O(count) 的辅助数组并负责释放，所以调用者不用管 buffer。
	 * @note 稳定排序：权值相同的边保持原来的相对顺序（收集时按顶点编号递增，
	 *       所以相同权值的边也按编号有序，输出是确定的）。
	 * @note 复杂度 O(count log count)，最坏情况一致；核心库不能用 STL，所以自己写。
	 */
	static void sort_edges(WeightedEdge* edges, size_t count);

	/**
	 * @brief 归并排序的递归部分：把 edges[lo, hi) 按权值升序排好。
	 * @param edges 边表。
	 * @param buffer 和 edges 等长的临时数组，由 sort_edges 一次性分配、各层递归共用。
	 * @param lo 区间左端（含）。
	 * @param hi 区间右端（不含）。
	 * @note 为什么 buffer 要当参数传：本函数会被递归调用 O(count) 次，
	 *       如果在里面 new/delete，分配次数会从 1 次变成 O(count) 次，开销比比较本身还大。
	 *       所以"分配一次"放进 sort_edges，"反复使用"放在这里。
	 */
	static void merge_sort_edges(WeightedEdge* edges, WeightedEdge* buffer, size_t lo, size_t hi);

public:

	/**
	 * @brief 构造一个有 n 个顶点、没有边的图。
	 * @param vertex_count 顶点数，允许为 0。
	 * @param no_edge "没有边"时 weight() 返回的值（存储上并不用它占位）。
	 *                惯例传 INT_MAX / 2 这类"足够大且做加法不溢出"的值，
	 *                这样算法里可以直接拿它当"无穷"用。
	 * @param directed true 表示有向图，false（默认）表示无向图。
	 */
	explicit AdjacencyList(size_t vertex_count, const T& no_edge, bool directed = false);

	/**
	 * @brief 析构图，释放所有边结点和链表头数组。
	 */
	~AdjacencyList();

	/**
	 * @brief 拷贝构造，深拷贝另一个邻接表。
	 * @param other 要拷贝的图。
	 */
	AdjacencyList(const AdjacencyList& other);

	/**
	 * @brief 拷贝赋值，深拷贝另一个邻接表。
	 * @param other 要拷贝的图。
	 * @return AdjacencyList& 自身引用，支持链式赋值。
	 */
	AdjacencyList& operator=(const AdjacencyList& other);

	/**
	 * @brief 获取顶点数。
	 * @return size_t 顶点数 n。
	 */
	size_t vertex_count() const;

	/**
	 * @brief 获取边数。
	 * @return size_t 边的条数（无向图每条边只算一次，自环也算一条），O(1)。
	 * @note 这个值是维护出来的计数器，所以是 O(1)；邻接矩阵版要扫一遍才是 O(n²)。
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
	 * @return bool 有边返回 true。
	 * @throws std::out_of_range 编号越界时抛出。
	 * @note O(u 的度数)：要扫 u 的出边链表；这是邻接表的短板，矩阵版是 O(1)。
	 */
	bool has_edge(size_t u, size_t v) const;

	/**
	 * @brief 取边权。
	 * @param u 起点编号。
	 * @param v 终点编号。
	 * @return T 边权；没有边时返回哨兵值 no_edge。
	 * @throws std::out_of_range 编号越界时抛出。
	 */
	T weight(size_t u, size_t v) const;

	/**
	 * @brief 加一条边（用头插法；已存在则只更新边权，不新增结点）。
	 * @param u 起点编号。
	 * @param v 终点编号，允许和 u 相同（自环）。
	 * @param weight 边权，不能等于哨兵值（否则 weight() 的返回值就分不清
	 *               "没有这条边"和"权值恰好等于哨兵"）。
	 * @throws std::out_of_range 编号越界时抛出。
	 * @throws std::invalid_argument weight 等于哨兵值时抛出。
	 * @note 无向图的 add_edge(u, v, w) 会同时写入 u 和 v 两条链表（自环只写一条）。
	 * @note 因为要先查重，O(u 的度数)；头插本身是 O(1)，查重才是开销。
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
	 * @return size_t 无向图返回度（自环贡献 2，和邻接矩阵版一致），有向图返回出度。
	 * @throws std::out_of_range 编号越界时抛出。
	 * @note 无向图的一个自环在链表里只存一次，所以数出边时额外补一次，才能凑成 2。
	 */
	size_t degree(size_t v) const;

	/**
	 * @brief 删掉所有边，保留顶点数和是否有向。
	 */
	void clear();

	/**
	 * @brief 打印邻接表，每行一个顶点，形如 "0: (1,2) (2,3)"，行尾换行，O(n + m)。
	 * @note 括号里是 (终点, 权值)，顺序就是链表的顺序（也就是插入的逆序）。
	 */
	void print() const;

	/**
	 * @brief 从 start 出发深度优先遍历，按访问顺序打印顶点编号，行尾换行。
	 * @param start 起点编号。
	 * @throws std::out_of_range start 越界时抛出。
	 * @note 用链栈（LinkedStack）实现，不递归；顶点在**出栈时**才标记，所以同一个顶点
	 *       可能被多次入栈，出栈时发现已访问就跳过。
	 * @note 邻居按链表的顺序访问，也就是**插入的逆序**；只访问 start 能到达的顶点。
	 */
	void dfs(size_t start) const;

	/**
	 * @brief 从 start 出发广度优先遍历，按访问顺序打印顶点编号，行尾换行。
	 * @param start 起点编号。
	 * @throws std::out_of_range start 越界时抛出。
	 * @note 队列容量取顶点数（每个顶点只入队一次），所以不会溢出。
	 * @note 邻居按链表的顺序访问，也就是**插入的逆序**。
	 */
	void bfs(size_t start) const;

	/**
	 * @brief 拓扑排序（有向无环图），把排好的顶点编号写进调用者给的数组。
	 * @param order 输出数组，长度至少 vertex_count_；成功时 order[0 .. n-1] 是一个合法拓扑序。
	 * @return bool true 表示成功；false 表示图中有环、不存在拓扑序（此时 order 内容不可用）。
	 * @throws std::invalid_argument order 为 nullptr 时抛出。
	 * @note 入度统计要扫所有边，O(n + m)；邻接矩阵版同样的统计是 O(n²)。
	 * @note 入度为 0 的顶点按编号从小到大入队，所以同一张图的输出是确定的
	 *       （注意这和"邻居顺序由插入顺序决定"是两件事：入队顺序按下标，出队后的
	 *       邻居遍历才按链表顺序）。
	 */
	bool topological_sort(size_t* order) const;

	/**
	 * @brief 求最小生成树的总权值（Kruskal 算法：按边权从小到大扫描，用并查集判环）。
	 * @return T 总权值；图不连通时返回哨兵值 no_edge_。
	 * @throws std::invalid_argument 有向图时抛出：最小生成树只对无向图有定义。
	 * @note 顶点数为 0 或 1、或没有边时返回 T()。
	 * @note 自环永远进不了最小生成树（并查集里两端本来就连通），所以收集边时直接跳过。
	 * @note 和 AdjacencyMatrix::prim() 的结果必须相等，这是最好的自检测试。
	 * @note 复杂度：收集边 O(n + m)，排序 O(m log m)，并查集 O(m α(n))；空间 O(m)。
	 */
	T kruskal() const;

	/**
	 * @brief 求 AOE 网的关键路径：算出事件的最早发生时间 ve 和最迟发生时间 vl。
	 *
	 * AOE 网（Activity On Edge）用**顶点表示事件**（某个活动开始/结束的那一刻）、
	 * 用**弧表示活动**、弧上的权表示活动持续时间，整张网有且只有一个源点（入度为 0）
	 * 和一个汇点（出度为 0）。从源点到汇点的**最长**路径叫关键路径，它的长度就是
	 * 整个工程的最短工期；关键路径上的活动叫关键活动——它拖延一天，工期就拖延一天，
	 * 而不在关键路径上的活动有"时间余量"，晚几天不影响总工期。
	 *
	 * 本函数只负责算出两张表，判定关键活动留给调用者：对每条边 u → v，
	 *     e = ve[u]             活动最早开始时间（等 u 的所有前置活动都做完）
	 *     l = vl[v] - w(u, v)   活动最迟开始时间（不推迟工期的最晚时刻）
	 * 若 e == l，这条边上的活动就是关键活动；e 与 l 之差是它的时间余量。
	 * 事件层面同理：ve[i] == vl[i] 的事件一定在关键路径上。
	 *
	 * 算法（全靠拓扑序）：
	 *  1. 顺拓扑序推进 ve：ve[源点] = T()，ve[v] = max(ve[u] + w(u, v))；
	 *  2. 汇点的 vl 等于 ve（工期），再按逆拓扑序倒推：vl[u] = min(vl[v] - w(u, v))。
	 *
	 * @param ve 输出数组，长度至少 vertex_count_，写入每个事件的最早发生时间。
	 * @param vl 输出数组，长度至少 vertex_count_，写入每个事件的最迟发生时间。
	 * @return bool true 表示算好了；false 表示图中有环——有环就不是 AOE 网，
	 *         工程可以无限拖延，也就谈不上工期（此时两个数组的内容不可用）。
	 * @throws std::invalid_argument 以下情况抛出（都不是合法的 AOE 网）：
	 *         - ve 或 vl 为 nullptr；
	 *         - 无向图（AOE 网必须是有向图）；
	 *         - 顶点数为 0；
	 *         - 入度为 0 的顶点不是恰好一个（没有唯一的开始事件）；
	 *         - 出度为 0 的顶点不是恰好一个（没有唯一的完成事件）。
	 * @note 复杂度 O(n + m)：统计出入度一遍、拓扑排序一遍、按逆拓扑序倒推一遍。
	 * @note 有环用返回值报告而不是抛异常：环是"图的性质"，和 topological_sort 保持一致；
	 *       而"没有唯一的源点/汇点"属于"这张图根本不是 AOE 网"，用异常更合适。
	 * @note 自环会让自己入度、出度都不为 0，所以会在拓扑排序那一步被判成有环、返回 false。
	 * @note 检查顺序是"结构 → 环"：如果图既没有唯一汇点、内部又有环（比如全是环、没有
	 *       出度为 0 的顶点），会先抛结构异常，而不是返回 false。
	 */
	bool critical_path(T* ve, T* vl) const;
};

#include "AdjacencyList.inl"
