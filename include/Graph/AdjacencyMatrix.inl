#pragma once

#include "AdjacencyMatrix.hpp"

// 检查顶点编号是否越界。
template<typename T>
void AdjacencyMatrix<T>::check_vertex(size_t v) const {
	if (v >= vertex_count_) {
		throw std::out_of_range("AdjacencyMatrix::check_vertex: vertex out of range");
	}
}

// 把 (u, v) 换算成一维下标。
template<typename T>
size_t AdjacencyMatrix<T>::index_of(size_t u, size_t v) const {
	return u * vertex_count_ + v;
}

// 取第 u 行的首地址，让调用处可以写成 row(u)[v]。
template<typename T>
T* AdjacencyMatrix<T>::row(size_t u) {
	return matrix_ + u * vertex_count_;
}

// const 版本的行首地址
template<typename T>
const T* AdjacencyMatrix<T>::row(size_t u) const {
	return matrix_ + u * vertex_count_;
}

// 打印顶点编号，控制遍历输出里的空格。
template<typename T>
void AdjacencyMatrix<T>::print_vertex(size_t v, bool& first) {
	if (!first) {
		std::cout << ' ';
	}
	std::cout << v;
	first = false;
}

// 构造一个有 n 个顶点、没有边的图。
template<typename T>
AdjacencyMatrix<T>::AdjacencyMatrix(size_t vertex_count, const T& no_edge, bool directed)
	: matrix_(new T[vertex_count * vertex_count]), vertex_count_(vertex_count), no_edge_(no_edge), directed_(directed) {
	for (size_t i = 0; i < vertex_count_; i++) {
		for (size_t j = 0; j < vertex_count_; j++) {
			matrix_[index_of(i, j)] = no_edge_;
		}
	}
}

// 析构图，释放矩阵内存。
template<typename T>
AdjacencyMatrix<T>::~AdjacencyMatrix() {
	delete[] matrix_;
}

// 拷贝构造，深拷贝另一个邻接矩阵。
template<typename T>
AdjacencyMatrix<T>::AdjacencyMatrix(const AdjacencyMatrix& other)
	: matrix_(new T[other.vertex_count_ * other.vertex_count_]), vertex_count_(other.vertex_count_),
	no_edge_(other.no_edge_), directed_(other.directed_) {
	for (size_t i = 0; i < vertex_count_; i++) {
		for (size_t j = 0; j < vertex_count_; j++) {
			matrix_[index_of(i, j)] = other.matrix_[index_of(i, j)];
		}
	}
}

// 拷贝赋值，深拷贝另一个邻接矩阵。
template<typename T>
AdjacencyMatrix<T>& AdjacencyMatrix<T>::operator=(const AdjacencyMatrix& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	// 分配新内存，将 other 的值赋给 this
	T* new_matrix = new T[other.vertex_count_ * other.vertex_count_];
	for (size_t i = 0; i < other.vertex_count_; i++) {
		for (size_t j = 0; j < other.vertex_count_; j++) {
			new_matrix[other.index_of(i, j)] = other.matrix_[other.index_of(i, j)];
		}
	}

	// 释放旧内存，然后将 matrix_ 指向新内存
	delete[] matrix_;
	matrix_ = new_matrix;

	vertex_count_ = other.vertex_count_;
	no_edge_ = other.no_edge_;
	directed_ = other.directed_;

	return *this;
}

// 获取顶点数。
template<typename T>
size_t AdjacencyMatrix<T>::vertex_count() const {
	return vertex_count_;
}

// 获取边数。
template<typename T>
size_t AdjacencyMatrix<T>::edge_count() const {
	size_t result = 0;

	// 有向图
	if (directed_) {
		for (size_t i = 0; i < vertex_count_; i++) {
			for (size_t j = 0; j < vertex_count_; j++) {
				if (matrix_[index_of(i, j)] != no_edge_) {
					result++;
				}
			}
		}
		return result;
	}

	// 无向图
	for (size_t i = 0; i < vertex_count_; i++) {
		for (size_t j = i; j < vertex_count_; j++) {
			if (matrix_[index_of(i, j)] != no_edge_) {
				result++;
			}
		}
	}
	return result;
}

// 判断是否有向图。
template<typename T>
bool AdjacencyMatrix<T>::directed() const {
	return directed_;
}

// 判断(u, v) 是否有边。
template<typename T>
bool AdjacencyMatrix<T>::has_edge(size_t u, size_t v) const {
	check_vertex(u);
	check_vertex(v);
	return matrix_[index_of(u, v)] != no_edge_;
}

// 取边权。
template<typename T>
T AdjacencyMatrix<T>::weight(size_t u, size_t v) const {
	check_vertex(u);
	check_vertex(v);
	return matrix_[index_of(u, v)];
}

// 加一条边（已存在则覆盖边权）。
template<typename T>
void AdjacencyMatrix<T>::add_edge(size_t u, size_t v, const T& weight) {
	check_vertex(u);
	check_vertex(v);
	if (weight == no_edge_) {
		throw std::invalid_argument("AdjacencyMatrix::add_edge: weight mustn't equal to no_edge_");
	}
	matrix_[index_of(u, v)] = weight;
	// 无向图双向都要改
	if (!directed_) {
		matrix_[index_of(v, u)] = weight;
	}
}

// 删除一条边（不存在时什么也不做）。
template<typename T>
void AdjacencyMatrix<T>::remove_edge(size_t u, size_t v) {
	check_vertex(u);
	check_vertex(v);
	matrix_[index_of(u, v)] = no_edge_;
	// 无向图双向都要删
	if (!directed_) {
		matrix_[index_of(v, u)] = no_edge_;
	}
}

// 求一个顶点的度。
template<typename T>
size_t AdjacencyMatrix<T>::degree(size_t v) const {
	check_vertex(v);
	size_t result = 0;
	for (size_t i = 0; i < vertex_count_; i++) {
		if (matrix_[index_of(v, i)] != no_edge_) {
			result++;
		}
	}
	// 查自环
	if (!directed_ && matrix_[index_of(v, v)] != no_edge_) {
		result++;
	}
	return result;
}

// 删掉所有边，保留顶点数和是否有向。
template<typename T>
void AdjacencyMatrix<T>::clear() {
	for (size_t i = 0; i < vertex_count_; i++) {
		for (size_t j = 0; j < vertex_count_; j++) {
			matrix_[index_of(i, j)] = no_edge_;
		}
	}
}

// 以矩阵形式打印，每行一个顶点，行尾换行，O(n^2)。
template<typename T>
void AdjacencyMatrix<T>::print() const {
	for (size_t i = 0; i < vertex_count_; i++) {
		for (size_t j = 0; j < vertex_count_; j++) {
			if (j > 0) {
				std::cout << ' ';
			}
			std::cout << matrix_[index_of(i, j)];
		}
		std::cout << '\n';
	}
}

// 从 start 出发深度优先遍历，按访问顺序打印顶点编号，行尾换行。
template<typename T>
void AdjacencyMatrix<T>::dfs(size_t start) const {
	check_vertex(start);

	LinkedStack<size_t> st;
	bool* visited = new bool[vertex_count_]();
	bool first = true;

	st.push(start);
	while (!st.empty()) {
		const size_t u = st.top();
		st.pop();
		if (visited[u]) {
			continue;
		}
		visited[u] = true;
		print_vertex(u, first);

		for (size_t i = vertex_count_; i > 0; i--) {
			const size_t v = i - 1;
			if (!visited[v] && matrix_[index_of(u, v)] != no_edge_) {
				st.push(v);
			}
		}
	}
	std::cout << '\n';
	delete[] visited;
}

// 从 start 出发广度优先遍历，按访问顺序打印顶点编号，行尾换行。
template<typename T>
void AdjacencyMatrix<T>::bfs(size_t start) const {
	check_vertex(start);

	CircularQueue<size_t> q(vertex_count_);
	bool* visited = new bool[vertex_count_]();
	bool first = true;

	q.push(start);
	visited[start] = true;
	while (!q.empty()) {
		const size_t u = q.front();
		q.pop();
		print_vertex(u, first);

		for (size_t i = 0; i < vertex_count_; i++) {
			if (!visited[i] && matrix_[index_of(u, i)] != no_edge_) {
				q.push(i);
				visited[i] = true;
			}
		}
	}
	std::cout << '\n';
	delete[] visited;
}

// 求最小生成树的总权值（Prim 算法）。
template<typename T>
T AdjacencyMatrix<T>::prim() const {
	// 如果图中只有 0 个或 1 个结点，返回 T()
	if (vertex_count_ <= 1) {
		return T();
	}

	T result = T();

	// 构造 visited 和 min_edge 两个数组
	bool* visited = new bool[vertex_count_]();
	T* min_edge = new T[vertex_count_];
	for (size_t i = 0; i < vertex_count_; i++) {
		// min_edge 的初始值为 no_edge_
		min_edge[i] = no_edge_;
	}

	// 从 0 结点开始构造
	visited[0] = true;
	// 更新 min_edge
	for (size_t i = 0; i < vertex_count_; i++) {
		min_edge[i] = matrix_[index_of(0, i)];
	}

	// 循环 vertex_count_-1 次，每一次向当前树中增加一个结点f
	for (size_t i = 0; i < vertex_count_ - 1; i++) {
		size_t best = vertex_count_;  // 最后如果还为 vertex_count_，说明没找到

		// 找距离当前树的 min_edge 最小的结点
		for (size_t j = 0; j < vertex_count_; j++) {
			if (visited[j] || min_edge[j] == no_edge_) {
				continue;
			}
			if (best == vertex_count_ || min_edge[j] < min_edge[best]) {
				best = j;
			}
		}
		// best == vertex_count_ 说明图不连通
		if (best == vertex_count_) {
			delete[] min_edge;
			delete[] visited;
			return no_edge_;
		}

		// 将 best 结点加入生成树
		visited[best] = true;
		result += min_edge[best];

		// 用新加入的结点更新 min_edge
		for (size_t j = 0; j < vertex_count_; j++) {
			if (!visited[j] && has_edge(best, j) && weight(best, j) < min_edge[j]) {
				min_edge[j] = weight(best, j);
			}
		}
	}

	delete[] min_edge;
	delete[] visited;
	return result;
}

// 求单源最短路（Dijkstra 算法）。
template<typename T>
void AdjacencyMatrix<T>::dijkstra(size_t src, T* dist, size_t* prev) const {
	check_vertex(src);
	if (dist == nullptr) {
		throw std::invalid_argument("AdjacencyMatrix::dijkstra: dist mustn't be nullptr");
	}

	// done 用来标记最短路径是否已确定
	bool* done = new bool[vertex_count_]();

	// 初始化 dist
	for (size_t i = 0; i < vertex_count_; i++) {
		dist[i] = no_edge_;
	}
	// src 到自己的权为 0
	dist[src] = T();

	// 初始化 prev
	if (prev != nullptr) {
		for (size_t i = 0; i < vertex_count_; i++) {
			prev[i] = vertex_count_;
		}
		// prev 自己就是自己的前驱
		prev[src] = src;
	}

	for (size_t i = 0; i < vertex_count_; i++) {
		// 在未确定的结点中，选择 dist 最小的
		size_t best = vertex_count_;

		for (size_t j = 0; j < vertex_count_; j++) {
			if (done[j] || dist[j] == no_edge_) {
				continue;
			}
			if (best == vertex_count_ || dist[j] < dist[best]) {
				best = j;
			}
		}
		// best == vertex_count_ 说明剩下的结点都不可达
		if (best == vertex_count_) {
			break;
		}

		done[best] = true;

		// 用新加入的结点更新 dist 和 prev
		for (size_t j = 0; j < vertex_count_; j++) {
			if (done[j] || !has_edge(best, j)) {
				continue;
			}
			const T candidate = dist[best] + weight(best, j);

			if (dist[j] == no_edge_ || candidate < dist[j]) {
				dist[j] = candidate;
				if (prev != nullptr) {
					prev[j] = best;
				}
			}
		}
	}

	delete[] done;
}

// 求多源最短路（Floyd 算法）。
template<typename T>
void AdjacencyMatrix<T>::floyd(T* dist, size_t* prev) const {
	if (dist == nullptr) {
		throw std::invalid_argument("AdjacencyMatrix::floyd: dist mustn't be nullptr");
	}

	// 初始化 dist
	for (size_t i = 0; i < vertex_count_; i++) {
		for (size_t j = 0; j < vertex_count_; j++) {
			if (i == j) {
				dist[index_of(i, j)] = T();
			}
			else {
				dist[index_of(i, j)] = has_edge(i, j) ? weight(i, j) : no_edge_;
			}
		}
	}

	// 初始化 prev
	if (prev != nullptr) {
		for (size_t i = 0; i < vertex_count_; i++) {
			for (size_t j = 0; j < vertex_count_; j++) {
				if (i == j) {
					prev[index_of(i, j)] = i;
				}
				else {
					prev[index_of(i, j)] = has_edge(i, j) ? i : vertex_count_;
				}
			}
		}
	}

	for (size_t i = 0; i < vertex_count_; i++) {
		for (size_t j = 0; j < vertex_count_; j++) {
			// 如果 j 到 i 不可达，剪掉
			if (dist[index_of(j, i)] == no_edge_) {
				continue;
			}
			for (size_t k = 0; k < vertex_count_; k++) {
				// 如果 i 到 k 不可达，剪掉
				if (dist[index_of(i, k)] == no_edge_) {
					continue;
				}
				const T candidate = dist[index_of(j, i)] + dist[index_of(i, k)];

				if (dist[index_of(j, k)] == no_edge_ || candidate < dist[index_of(j, k)]) {
					dist[index_of(j, k)] = candidate;
					if (prev != nullptr) {
						prev[index_of(j, k)] = prev[index_of(i, k)];
					}
				}
			}
		}
	}
}

// 拓扑排序（有向无环图），按拓扑序打印顶点编号，行尾换行。
template<typename T>
bool AdjacencyMatrix<T>::topological_sort(size_t* order) const {
	// 检测 order 是否合法
	if (order == nullptr) {
		throw std::invalid_argument("AdjacencyMatrix::topological_sort: order mustn't be nullptr");
	}

	// 检测空图
	if (vertex_count_ == 0) {
		return true;
	}

	// 统计入度
	size_t* in_degree = new size_t[vertex_count_]();
	for (size_t i = 0; i < vertex_count_; i++) {
		for (size_t j = 0; j < vertex_count_; j++) {
			if (matrix_[index_of(j, i)] != no_edge_) {
				in_degree[i]++;
			}
		}
	}

	// 将入度为零的结点入队
	CircularQueue<size_t> q(vertex_count_);
	for (size_t i = 0; i < vertex_count_; i++) {
		if (in_degree[i] == 0) {
			q.push(i);
		}
	}

	// 出队结点写进 order，然后将邻居入度减 1
	size_t count = 0;
	while (!q.empty()) {
		const size_t u = q.front();
		q.pop();
		order[count++] = u;

		// 如果 u 到 v 可达，就将 v 的入度减 1
		for (size_t v = 0; v < vertex_count_; v++) {
			if (matrix_[index_of(u, v)] != no_edge_) {
				in_degree[v]--;

				// 如果更新后的入度为零，入队
				if (in_degree[v] == 0) {
					q.push(v);
				}
			}
		}
	}

	delete[] in_degree;
	// 如果进入 order 的结点数小于 vertex_count_，说明有环
	return count == vertex_count_;
}
