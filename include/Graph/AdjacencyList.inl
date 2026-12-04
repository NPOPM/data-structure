#pragma once

#include "AdjacencyList.hpp"

// 构造一个边结点。
template<typename T>
AdjacencyList<T>::EdgeNode::EdgeNode(size_t to, const T& weight, EdgeNode* next)
	: to_(to), weight_(weight), next_(next) {

}

// 检查顶点编号是否越界。
template<typename T>
void AdjacencyList<T>::check_vertex(size_t v) const {
	if (v >= vertex_count_) {
		throw std::out_of_range("AdjacencyList::check_vertex: vertex index out of range");
	}
}

// 在 u 的出边链表里找指向 v 的结点。
template<typename T>
typename AdjacencyList<T>::EdgeNode* AdjacencyList<T>::find_edge(size_t u, size_t v) const {
	EdgeNode* ptr = heads_[u];
	while (ptr != nullptr) {
		if (ptr->to_ == v) {
			return ptr;
		}
		ptr = ptr->next_;
	}
	return nullptr;
}

// 从 u 的出边链表里摘掉指向 v 的结点并释放它。
template<typename T>
bool AdjacencyList<T>::detach_edge(size_t u, size_t v) {
	EdgeNode* prev = nullptr;
	for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
		if (ptr->to_ == v) {
			// 删除边结点并返回 true
			if (prev == nullptr) {
				heads_[u] = ptr->next_;
			}
			else {
				prev->next_ = ptr->next_;
			}
			delete ptr;
			return true;
		}
		prev = ptr;
	}
	return false;
}

// 释放一整条出边链表（只删结点，不修改 heads_）。
template<typename T>
void AdjacencyList<T>::destroy_list(EdgeNode* head) {
	EdgeNode* next;
	while (head != nullptr) {
		next = head->next_;
		delete head;
		head = next;
	}
}

// 打印顶点编号，控制遍历输出里的空格。
template<typename T>
void AdjacencyList<T>::print_vertex(size_t v, bool& first) {
	if (!first) {
		std::cout << ' ';
	}
	std::cout << v;
	first = false;
}

// 把边表按权值升序排序（kruskal 的入口，稳定归并排序）。
template<typename T>
void AdjacencyList<T>::sort_edges(WeightedEdge* edges, size_t count) {
	if (count <= 1) {
		return;
	}
	WeightedEdge* buffer = new WeightedEdge[count];
	merge_sort_edges(edges, buffer, 0, count);
	delete[] buffer;
}

// 归并排序的递归部分：把 edges[lo, hi) 按权值升序排好。
template<typename T>
void AdjacencyList<T>::merge_sort_edges(WeightedEdge* edges, WeightedEdge* buffer, size_t lo, size_t hi) {
	// 如果区间元素个数为 0 或 1，已经有序
	if (hi - lo <= 1) {
		return;
	}

	const size_t mid = lo + (hi - lo) / 2;
	merge_sort_edges(edges, buffer, lo, mid);
	merge_sort_edges(edges, buffer, mid, hi);

	// 归并排序
	size_t i = lo, j = mid, k = lo;
	while (i < mid && j < hi) {
		if (edges[j].weight_ < edges[i].weight_) {
			buffer[k] = edges[j];
			j++;
		}
		else {
			buffer[k] = edges[i];
			i++;
		}
		k++;
	}
	while (i < mid) {
		buffer[k] = edges[i];
		i++;
		k++;
	}
	while (j < hi) {
		buffer[k] = edges[j];
		j++;
		k++;
	}

	// 将 buffer 复制回 edges
	for (size_t i = lo; i < hi; i++) {
		edges[i] = buffer[i];
	}
}

// 构造一个有 n 个顶点、没有边的图。
template<typename T>
AdjacencyList<T>::AdjacencyList(size_t vertex_count, const T& no_edge, bool directed)
	: heads_(new EdgeNode* [vertex_count]()), vertex_count_(vertex_count),
	edge_count_(0), no_edge_(no_edge), directed_(directed) {

}

// 析构图，释放所有边结点和链表头数组。
template<typename T>
AdjacencyList<T>::~AdjacencyList() {
	// 释放所有边节点
	for (size_t i = 0; i < vertex_count_; i++) {
		destroy_list(heads_[i]);
	}

	// 释放链表头数组
	delete[] heads_;
}

// 拷贝构造，深拷贝另一个邻接表。
template<typename T>
AdjacencyList<T>::AdjacencyList(const AdjacencyList& other)
	: heads_(new EdgeNode* [other.vertex_count_]), vertex_count_(other.vertex_count_),
	edge_count_(other.edge_count_), no_edge_(other.no_edge_), directed_(other.directed_) {
	// 拷贝链表头数组，同时拷贝对应的链表
	for (size_t i = 0; i < vertex_count_; i++) {
		// 拷贝头
		heads_[i] = other.heads_[i];

		// 拷贝表
		EdgeNode* tail = nullptr;
		for (EdgeNode* ptr = other.heads_[i]; ptr != nullptr; ptr = ptr->next_) {
			// 构造新结点
			EdgeNode* node = new EdgeNode(ptr->to_, ptr->weight_, nullptr);

			if (tail == nullptr) {
				heads_[i] = node;
			}
			else {
				tail->next_ = node;
			}
			tail = node;
		}
	}
}

// 拷贝赋值，深拷贝另一个邻接表。
template<typename T>
AdjacencyList<T>& AdjacencyList<T>::operator=(const AdjacencyList& other) {
	// 自赋值检测
	if (this == &other) {
		return *this;
	}

	// 清空原邻接表
	for (size_t i = 0; i < vertex_count_; i++) {
		destroy_list(heads_[i]);
	}
	delete[] heads_;

	// 构造新邻接表
	heads_ = new EdgeNode * [other.vertex_count_];
	vertex_count_ = other.vertex_count_;
	edge_count_ = other.edge_count_;
	no_edge_ = other.no_edge_;
	directed_ = other.directed_;
	for (size_t i = 0; i < vertex_count_; i++) {
		heads_[i] = other.heads_[i];
		EdgeNode* tail = nullptr;
		for (EdgeNode* ptr = other.heads_[i]; ptr != nullptr; ptr = ptr->next_) {
			EdgeNode* node = new EdgeNode(ptr->to_, ptr->weight_, nullptr);
			if (tail == nullptr) {
				heads_[i] = node;
			}
			else {
				tail->next_ = node;
			}
			tail = node;
		}
	}

	return *this;
}

// 获取顶点数。
template<typename T>
size_t AdjacencyList<T>::vertex_count() const {
	return vertex_count_;
}

// 获取边数。
template<typename T>
size_t AdjacencyList<T>::edge_count() const {
	return edge_count_;
}

// 判断是否有向图。
template<typename T>
bool AdjacencyList<T>::directed() const {
	return directed_;
}

// 判断 (u, v) 是否有边。
template<typename T>
bool AdjacencyList<T>::has_edge(size_t u, size_t v) const {
	check_vertex(u);
	check_vertex(v);

	for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
		if (ptr->to_ == v) {
			return true;
		}
	}
	return false;
}

// 取边权。
template<typename T>
T AdjacencyList<T>::weight(size_t u, size_t v) const {
	check_vertex(u);
	check_vertex(v);

	for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
		if (ptr->to_ == v) {
			return ptr->weight_;
		}
	}
	return no_edge_;
}

// 加一条边（用头插法；已存在则只更新边权，不新增结点）。
template<typename T>
void AdjacencyList<T>::add_edge(size_t u, size_t v, const T& weight) {
	check_vertex(u);
	check_vertex(v);
	if (weight == no_edge_) {
		throw std::invalid_argument("AdjacencyList::add_edge: weight mustn't be no_edge_");
	}

	// 查重
	EdgeNode* existing = find_edge(u, v);
	if (existing != nullptr) {
		existing->weight_ = weight;
		if (!directed_ && u != v) {
			find_edge(v, u)->weight_ = weight;
		}
		return;
	}

	// 头插新结点
	heads_[u] = new EdgeNode(v, weight, heads_[u]);
	// 无向图还要插入(v, u)
	if (!directed_ && u != v) {
		heads_[v] = new EdgeNode(u, weight, heads_[v]);
	}
	edge_count_++;
}

// 删除一条边（不存在时什么也不做）。
template<typename T>
void AdjacencyList<T>::remove_edge(size_t u, size_t v) {
	check_vertex(u);
	check_vertex(v);

	if (detach_edge(u, v)) {
		edge_count_--;
		if (!directed_ && u != v) {
			detach_edge(v, u);
		}
	}
}

//求一个顶点的度。
template<typename T>
size_t AdjacencyList<T>::degree(size_t v) const {
	size_t result = 0;
	for (EdgeNode* ptr = heads_[v]; ptr != nullptr; ptr = ptr->next_) {
		result++;
		if (!directed_ && ptr->to_ == v) {
			result++;
		}
	}
	return result;
}

// 删掉所有边，保留顶点数和是否有向。
template<typename T>
void AdjacencyList<T>::clear() {
	for (size_t i = 0; i < vertex_count_; i++) {
		destroy_list(heads_[i]);
		heads_[i] = nullptr;
	}
	edge_count_ = 0;
}

// 打印邻接表，每行一个顶点，形如 "0: (1,2) (2,3)"，行尾换行，O(n + m)。
template<typename T>
void AdjacencyList<T>::print() const {
	for (size_t i = 0; i < vertex_count_; i++) {
		std::cout << i << ':';
		for (EdgeNode* ptr = heads_[i]; ptr != nullptr; ptr = ptr->next_) {
			std::cout << " (" << ptr->to_ << ',' << ptr->weight_ << ')';
		}
		std::cout << '\n';
	}
}

// 从 start 出发深度优先遍历，按访问顺序打印顶点编号，行尾换行。
template<typename T>
void AdjacencyList<T>::dfs(size_t start) const {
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

		for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
			if (!visited[ptr->to_]) {
				st.push(ptr->to_);
			}
		}
	}
	std::cout << '\n';
	delete[] visited;
}

// 从 start 出发广度优先遍历，按访问顺序打印顶点编号，行尾换行。
template<typename T>
void AdjacencyList<T>::bfs(size_t start) const {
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

		for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
			if (!visited[ptr->to_]) {
				q.push(ptr->to_);
				visited[ptr->to_] = true;
			}
		}
	}
	std::cout << '\n';
	delete[] visited;
}

// 拓扑排序（有向无环图），把排好的顶点编号写进调用者给的数组。
template<typename T>
bool AdjacencyList<T>::topological_sort(size_t* order) const {
	// 检测 order 是否合法
	if (order == nullptr) {
		throw std::invalid_argument("AdjacencyList::topological_sort: order mustn't be nullptr");
	}

	// 检测空图
	if (vertex_count_ == 0) {
		return true;
	}

	// 统计入度
	size_t* in_degree = new size_t[vertex_count_]();
	for (size_t i = 0; i < vertex_count_; i++) {
		for (EdgeNode* ptr = heads_[i]; ptr != nullptr; ptr = ptr->next_) {
			in_degree[ptr->to_]++;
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
		for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
			in_degree[ptr->to_]--;
			// 如果更新后的入度为零，入队
			if (in_degree[ptr->to_] == 0) {
				q.push(ptr->to_);
			}
		}
	}

	delete[] in_degree;
	return count == vertex_count_;
}

// 求最小生成树的总权值（Kruskal 算法：按边权从小到大扫描，用并查集判环）。
template<typename T>
T AdjacencyList<T>::kruskal() const {
	if (directed_) {
		throw std::invalid_argument("AdjacencyList::kruskal: only defined for undirected graphs");
	}

	// 如果图中只有 0 个或 1 个结点，返回 T()
	if (vertex_count_ <= 1) {
		return T();
	}

	// 构造边数组
	WeightedEdge* edges = new WeightedEdge[edge_count_];
	size_t count = 0;
	for (size_t i = 0; i < vertex_count_; i++) {
		for (EdgeNode* ptr = heads_[i]; ptr != nullptr; ptr = ptr->next_) {
			// 跳过自环
			// 每条边只要 u < v 的那一半
			if (ptr->to_ <= i) {
				continue;
			}

			edges[count].u_ = i;
			edges[count].v_ = ptr->to_;
			edges[count++].weight_ = ptr->weight_;
		}
	}

	// 按边权排序
	sort_edges(edges, count);

	T result = T();
	UnionFind uf(vertex_count_);
	size_t used = 0;
	for (size_t i = 0; i < count && used < vertex_count_ - 1; i++) {
		if (uf.unite(edges[i].u_, edges[i].v_)) {
			result += edges[i].weight_;
			used++;
		}
	}

	delete[] edges;
	return (used == vertex_count_ - 1 ? result : no_edge_);
}

// 求 AOE 网的关键路径：算出事件的最早发生时间 ve 和最迟发生时间 vl。
template<typename T>
bool AdjacencyList<T>::critical_path(T* ve, T* vl) const {
	// 检测 AOE 网合法性
	if (ve == nullptr) {
		throw std::invalid_argument("AdjacencyList::critical_path: ve mustn't be nullptr");
	}
	if (vl == nullptr) {
		throw std::invalid_argument("AdjacencyList::critical_path: vl mustn't be nullptr");
	}
	if (!directed_) {
		throw std::invalid_argument("AdjacencyList::critical_path: only defined for directed graphs");
	}
	if (vertex_count_ == 0) {
		throw std::invalid_argument("AdjacencyList::critical_path: empty graph");
	}

	// 统计入度、出度，同时找出起点和终点
	size_t* in_degree = new size_t[vertex_count_]();
	size_t* out_degree = new size_t[vertex_count_]();
	for (size_t i = 0; i < vertex_count_; i++) {
		for (EdgeNode* ptr = heads_[i]; ptr != nullptr; ptr = ptr->next_) {
			in_degree[ptr->to_]++;
			out_degree[i]++;
		}
	}
	size_t start = 0, last = 0;
	size_t start_count = 0, last_count = 0;
	for (size_t i = 0; i < vertex_count_; i++) {
		if (in_degree[i] == 0) {
			start = i;
			start_count++;
		}
		if (out_degree[i] == 0) {
			last = i;
			last_count++;
		}
	}
	if (start_count != 1) {
		throw std::invalid_argument("AdjacencyList::critical_path: not one start");
	}
	if (last_count != 1) {
		throw std::invalid_argument("AdjacencyList::critical_path: not one end");
	}

	// 拓扑排序
	size_t* order = new size_t[vertex_count_];
	CircularQueue<size_t> q(vertex_count_);
	size_t count = 0;
	q.push(start);
	while (!q.empty()) {
		const size_t u = q.front();
		q.pop();
		order[count++] = u;
		for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
			in_degree[ptr->to_]--;
			if (in_degree[ptr->to_] == 0) {
				q.push(ptr->to_);
			}
		}
	}
	if (count != vertex_count_) {
		// 有环，返回 false
		delete[] in_degree;
		delete[] out_degree;
		delete[] order;
		return false;
	}

	// 初始化 ve
	for (size_t i = 0; i < vertex_count_; i++) {
		ve[i] = T();
	}
	// 计算 ve
	for (size_t i = 0; i < vertex_count_; i++) {
		const size_t u = order[i];
		for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
			const T candidate = ve[u] + ptr->weight_;
			ve[ptr->to_] = ve[ptr->to_] > candidate ? ve[ptr->to_] : candidate;
		}
	}

	// 初始化 vl
	for (size_t i = 0; i < vertex_count_; i++) {
		vl[i] = ve[last];
	}
	// 计算 vl
	for (size_t i = vertex_count_; i > 0; i--) {
		const size_t u = order[i - 1];
		for (EdgeNode* ptr = heads_[u]; ptr != nullptr; ptr = ptr->next_) {
			const T candidate = vl[ptr->to_] - ptr->weight_;
			vl[u] = vl[u] < candidate ? vl[u] : candidate;
		}
	}

	delete[] in_degree;
	delete[] out_degree;
	delete[] order;
	return true;
}
