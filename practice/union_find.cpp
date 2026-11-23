/*
	并查集（Disjoint Set Union）

	用来维护"若干元素分成几个互不相交的集合"这种关系，只支持两类操作：
	  - 合并两个元素所在的集合；
	  - 查询两个元素是否属于同一个集合。
	典型用途：统计连通块个数、Kruskal 最小生成树里判断加边会不会成环。

	思路要点：
	  - parent_ 构成一片森林：根满足 parent_[i] == i，其余结点指向父结点；
	  - find 用路径压缩：找根的路上把每个结点直接挂到根下面，后续查询几乎一步到位；
	  - unite 用按大小合并：把小集合的根挂到大集合的根下面，避免树退化成链；
	  - count_ 维护"当前还有几个集合"，只在真正发生合并时减一
	    （不变量：它等于森林里根的个数）。

	复杂度：
	  - 构造 O(n)；
	  - find / unite / connected 均摊 O(α(n))，α 是阿克曼函数的反函数，实际可视作常数；
	  - count() 是 O(1)；size_of() 是均摊 O(α(n))。

	约定：要求 n >= 0；下标范围 0 .. n-1。
*/

#include <vector>
#include <cstddef>
#include <cassert>
#include <iostream>

class UnionFind {
	std::vector<int> parent_;   // parent_[i] = 父结点；根满足 parent_[i] == i
	std::vector<int> size_;     // 只在根上有意义：该集合的结点数
	int count_;                 // 当前集合个数，构造时 = n，每次真正合并后减 1
public:
	explicit UnionFind(int n);        // 0 .. n-1 各自独立，共 n 个集合
	int  find(int x);                 // 找根，顺手做路径压缩
	bool unite(int x, int y);         // 合并两个集合；返回 false 表示本来就连通
	bool connected(int x, int y);     // 是否同属一个集合
	int  count() const;               // 当前集合个数
	int  size_of(int x);              // x 所在集合的大小
};

// 成员方法实现
UnionFind::UnionFind(int n)
	: parent_(n), size_(n), count_(n) {
	for (int i = 0; i < n; i++) {
		parent_[i] = i;  // 初始时 parent 指向自己
		size_[i] = 1;  // n 个集合，每个集合一个元素
	}
}

int UnionFind::find(int x) {
	if (parent_[x] == x) {
		return x;
	}
	return parent_[x] = find(parent_[x]);  // 路径压缩
}

bool UnionFind::unite(int x, int y) {
	int root_x = find(x), root_y = find(y);
	if (root_x == root_y) {
		return false;
	}

	if (size_[root_x] < size_[root_y]) {
		parent_[root_x] = root_y;
		size_[root_y] += size_[root_x];
	}
	else {
		parent_[root_y] = root_x;
		size_[root_x] += size_[root_y];
	}
	count_--;
	return true;
}

bool UnionFind::connected(int x, int y) {
	return find(x) == find(y);
}

int UnionFind::count() const {
	return count_;
}

int UnionFind::size_of(int x) {
	int root_x = find(x);
	return size_[root_x];
}

// ==================== 测试 ====================

// 参照答案：用邻接矩阵 + DFS 数连通块个数
static int naive_component_count(const std::vector<std::vector<char> >& graph) {
	const int n = static_cast<int>(graph.size());
	std::vector<char> seen(static_cast<size_t>(n), 0);
	int components = 0;
	for (int start = 0; start < n; start++) {
		if (seen[start]) {
			continue;
		}
		components++;
		std::vector<int> stack;
		stack.push_back(start);
		seen[start] = 1;
		while (!stack.empty()) {
			const int v = stack.back();
			stack.pop_back();
			for (int u = 0; u < n; u++) {
				if (graph[static_cast<size_t>(v)][static_cast<size_t>(u)] && !seen[u]) {
					seen[u] = 1;
					stack.push_back(u);
				}
			}
		}
	}
	return components;
}

// 参照答案：a 能不能走到 b
static bool naive_connected(const std::vector<std::vector<char> >& graph, int a, int b) {
	const int n = static_cast<int>(graph.size());
	std::vector<char> seen(static_cast<size_t>(n), 0);
	std::vector<int> stack;
	stack.push_back(a);
	seen[a] = 1;
	while (!stack.empty()) {
		const int v = stack.back();
		stack.pop_back();
		if (v == b) {
			return true;
		}
		for (int u = 0; u < n; u++) {
			if (graph[static_cast<size_t>(v)][static_cast<size_t>(u)] && !seen[u]) {
				seen[u] = 1;
				stack.push_back(u);
			}
		}
	}
	return false;
}

int main() {
	// ---------- 基本操作 ----------
	UnionFind uf(5);
	assert(uf.count() == 5);
	assert(uf.unite(0, 1) && uf.count() == 4);
	assert(uf.unite(2, 3) && uf.count() == 3);
	assert(uf.connected(0, 1));
	assert(!uf.connected(0, 2));
	assert(!uf.unite(1, 0) && uf.count() == 3);   // 已连通：返回 false，count 不变
	assert(!uf.unite(3, 3));                      // 自己和自己：返回 false
	assert(uf.size_of(0) == 2 && uf.size_of(4) == 1);
	assert(uf.unite(1, 3) && uf.count() == 2);
	assert(uf.size_of(2) == 4);

	// ---------- 链式合并：路径压缩后不该退化 ----------
	UnionFind chain(10);
	for (int i = 0; i + 1 < 10; i++) {
		chain.unite(i, i + 1);
	}
	assert(chain.count() == 1);
	assert(chain.size_of(0) == 10 && chain.size_of(9) == 10);

	// ---------- 空集合 ----------
	UnionFind empty(0);
	assert(empty.count() == 0);

	// ---------- 随机对拍：connected 对 DFS，count 对连通块数 ----------
	unsigned seed = 20241123u;
	for (int round = 0; round < 200; round++) {
		seed = seed * 1103515245u + 12345u;
		const int n = 1 + static_cast<int>((seed >> 16) % 30u);
		UnionFind random_uf(n);
		std::vector<std::vector<char> > graph(static_cast<size_t>(n), std::vector<char>(static_cast<size_t>(n), 0));
		for (int op = 0; op < 200; op++) {
			seed = seed * 1103515245u + 12345u;
			const int a = static_cast<int>((seed >> 16) % static_cast<unsigned>(n));
			seed = seed * 1103515245u + 12345u;
			const int b = static_cast<int>((seed >> 16) % static_cast<unsigned>(n));
			if (seed & 1u) {
				random_uf.unite(a, b);
				graph[static_cast<size_t>(a)][static_cast<size_t>(b)] = 1;
				graph[static_cast<size_t>(b)][static_cast<size_t>(a)] = 1;
			}
			else {
				assert(random_uf.connected(a, b) == naive_connected(graph, a, b));
			}
			assert(random_uf.count() == naive_component_count(graph));
		}
	}

	// ---------- 交叉校验：所有根所在集合的大小之和应等于 n ----------
	UnionFind cross(20);
	cross.unite(0, 5);
	cross.unite(5, 10);
	cross.unite(3, 7);
	int total = 0;
	int roots = 0;
	for (int i = 0; i < 20; i++) {
		if (cross.find(i) == i) {
			roots++;
			total += cross.size_of(i);
		}
	}
	assert(total == 20);
	assert(roots == cross.count());               // count() 必须等于根的个数

	std::cout << "union_find: 全部用例通过\n";
	return 0;
}
