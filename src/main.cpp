#include <iostream>

#include "Array/SparseMatrix.hpp"
#include "GeneralizedList/GeneralizedList.hpp"
#include "Graph/AdjacencyList.hpp"
#include "Graph/AdjacencyMatrix.hpp"
#include "LinearList/DoubleLinkedList.hpp"
#include "LinearList/SequentialList.hpp"
#include "LinearList/SingleLinkedList.hpp"
#include "Queue/CircularQueue.hpp"
#include "Queue/LinkedQueue.hpp"
#include "String/SequentialString.hpp"
#include "Search/ChainedHashTable.hpp"
#include "Search/OpenAddressingTable.hpp"
#include "Set/UnionFind.hpp"
#include "Sort/Sort.hpp"
#include "Stack/LinkedStack.hpp"
#include "Stack/SequentialStack.hpp"
#include "Tree/AvlTree.hpp"
#include "Tree/BinarySearchTree.hpp"
#include "Tree/RedBlackTree.hpp"
#include "Tree/BinaryTree.hpp"

int main() {
	std::cout << "========== 单向链表 ==========\n";

	SingleLinkedList<int> single;
	single.print(); // []

	single.push_back(1);
	single.push_back(2);
	single.push_front(0);
	single.insert(2, 99);
	single.print();                   // [0, 1, 99, 2]
	std::cout << single.size() << ' ' << single.empty() << '\n';     // 4 0
	std::cout << single.find(99) << ' ' << single.find(100) << '\n'; // 2 -1

	single.erase(0);
	single.pop_back();
	single.print(); // [1, 99]

	SingleLinkedList<int> single_copy(single);
	single_copy.print(); // [1, 99]

	std::cout << "\n========== 双向链表 ==========\n";

	DoubleLinkedList<int> list;
	list.print(); // []

	// 空表上三条插入路径都要能用
	list.push_back(2);
	list.push_front(1);
	list.push_back(3);
	list.insert(2, 99);
	list.print(); // [1, 2, 99, 3]

	// 头尾两端都是 O(1)
	list.push_front(0);
	list.push_back(4);
	list.print(); // [0, 1, 2, 99, 3, 4]

	// 首、尾、中间各删一个
	list.erase(0);
	list.erase(list.size() - 1);
	list.erase(2);
	list.print(); // [1, 2, 3]

	std::cout << list.size() << ' ' << list.empty() << '\n';    // 3 0
	std::cout << list.at(0) << ' ' << list.at(2) << '\n';       // 1 3
	std::cout << list.find(2) << ' ' << list.find(100) << '\n'; // 1 -1

	list.at(1) = 22; // 通过 at 修改元素
	list.print();    // [1, 22, 3]

	// 拷贝构造 / 拷贝赋值 / 自赋值
	DoubleLinkedList<int> copy(list);
	copy.print(); // [1, 22, 3]

	DoubleLinkedList<int> assigned;
	assigned.push_back(9);
	assigned = list;
	assigned.print(); // [1, 22, 3]

	assigned = assigned;
	assigned.print(); // [1, 22, 3]

	// 逐个删空，再从空表填回
	list.pop_back();
	list.pop_front();
	list.pop_back();
	list.print(); // []

	list.push_back(7);
	list.print(); // [7]

	list.clear();
	list.print(); // []

	// 空表上的越界操作
	std::cout << list.insert(5, 0) << ' ' << list.erase(5) << '\n'; // 0 0
	try {
		list.at(0);
	}
	catch (const std::out_of_range& e) {
		std::cout << "catch: " << e.what() << '\n';
	}

	std::cout << "\n========== 循环队列 ==========\n";

	CircularQueue<int> queue(3);
	queue.print(); // []
	std::cout << queue.empty() << ' ' << queue.full() << ' ' << queue.size() << '\n'; // 1 0 0

	// 容量 3 的格子全部可用，装满三个才算满
	queue.push(1);
	queue.push(2);
	queue.push(3);
	queue.print(); // [1, 2, 3]
	std::cout << queue.front() << ' ' << queue.back() << '\n'; // 1 3
	std::cout << queue.push(4) << '\n';                        // 0
	std::cout << queue.full() << ' ' << queue.size() << '\n';  // 1 3

	// 出队后空出来的格子被后面的入队绕回利用
	std::cout << queue.pop() << '\n';                          // 1
	queue.push(4);
	queue.print(); // [2, 3, 4]
	std::cout << queue.front() << ' ' << queue.back() << '\n'; // 2 4

	// 拷贝构造（环形布局原样复制）/ 拷贝赋值 / 自赋值
	CircularQueue<int> queue_copy(queue);
	queue_copy.print(); // [2, 3, 4]

	CircularQueue<int> queue_assigned(3);
	queue_assigned.push(9);
	queue_assigned = queue;
	queue_assigned.print(); // [2, 3, 4]

	queue_assigned = queue_assigned;
	queue_assigned.print(); // [2, 3, 4]

	// 出队到空，再重新入队
	while (queue.pop()) {
	}
	std::cout << queue.empty() << '\n'; // 1
	std::cout << queue.pop() << '\n';   // 0
	queue.push(7);
	queue.print(); // [7]

	queue.clear();
	std::cout << queue.empty() << ' ' << queue.size() << '\n'; // 1 0

	// 空队上的越界访问
	try {
		queue.front();
	}
	catch (const std::out_of_range& e) {
		std::cout << "catch: " << e.what() << '\n';
	}

	// 容量 0 的队列：永远是满的，任何入队都失败
	CircularQueue<int> zero(0);
	std::cout << zero.full() << '\n';  // 1
	std::cout << zero.push(0) << '\n'; // 0

	std::cout << "\n========== 顺序串 ==========\n";

	SequentialString str("hello world");
	str.print();                                             // "hello world"
	std::cout << str.size() << ' ' << str.capacity() << '\n'; // 11 11
	std::cout << str.find(SequentialString("world")) << ' '   // 6
	          << str.find('o') << '\n';                      // 4
	std::cout << str.compare(SequentialString("hello")) << ' '      // 1（长串更大）
	          << (str == SequentialString("hello world")) << '\n';  // 1

	// 求子串：返回新串，容量等于实际取到的字符数
	str.substr(6, 5).print(); // "world"
	SequentialString part = str.substr(0, 5);
	std::cout << part.capacity() << '\n'; // 5

	// 连接、插入、删除：要预留容量才能变长
	SequentialString text(20);
	text.concat(SequentialString("abc"));
	text.insert(3, SequentialString("def"));
	text.print(); // "abcdef"
	text.erase(1, 2);
	text.print(); // "adef"

	// 替换：换掉所有不重叠的出现，返回是否成功
	SequentialString rep(20);
	rep.concat(SequentialString("a-b-c"));
	std::cout << rep.replace(SequentialString("-"), SequentialString("+")) << '\n'; // 1
	rep.print(); // "a+b+c"

	// 容量不足：失败返回 false，原串不变
	SequentialString tight(3);
	tight.concat(SequentialString("abc"));
	std::cout << tight.concat(SequentialString("d")) << ' '; // 0
	std::cout << tight.replace(SequentialString("a"), SequentialString("xy")) << '\n'; // 0
	tight.print(); // "abc"

	// 拷贝构造 / 拷贝赋值 / 自赋值
	SequentialString str_copy(text);
	str_copy.print(); // "adef"
	str_copy.at(0) = 'A';
	text.print();     // "adef"（深拷贝，互不影响）
	str_copy.print(); // "Adef"

	SequentialString str_assigned(8);
	str_assigned = text;
	str_assigned.print(); // "adef"
	str_assigned = str_assigned;
	str_assigned.print(); // "adef"

	// 空串与越界访问
	SequentialString empty(4);
	empty.print();                                             // ""
	std::cout << empty.size() << ' ' << empty.empty() << '\n'; // 0 1
	try {
		empty.at(0);
	}
	catch (const std::out_of_range& e) {
		std::cout << "catch: " << e.what() << '\n';
	}

	// ==================== 稀疏矩阵 ====================
	std::cout << "\n========== 稀疏矩阵 ==========\n";

	// 从稠密二维数组构造（行优先），自动抽出非零元素，容量等于非零元个数
	int grid[12] = {
		5, 0, 0, 2,
		0, 0, 3, 0,
		4, 0, 0, 0
	};
	SparseMatrix<int> sm(grid, 3, 4);
	std::cout << sm.rows() << ' ' << sm.cols() << ' '
	          << sm.count() << ' ' << sm.capacity() << '\n'; // 3 4 4 4

	sm.print();      // [(0,0,5), (0,3,2), (1,2,3), (2,0,4)]
	sm.print_grid(); // [ 5 0 0 2 ]
	                 // [ 0 0 3 0 ]
	                 // [ 4 0 0 0 ]

	// 取值：没有三元组的位置就是 0
	std::cout << sm.get(0, 0) << ' ' << sm.get(0, 1) << ' '
	          << sm.get(2, 0) << '\n'; // 5 0 4

	// 赋值：改值、插入、写 0 删除（容量 6，留出富余）
	SparseMatrix<int> work(3, 4, 6);
	work.append(0, 0, 5);
	work.append(1, 2, 3);
	work.print();                          // [(0,0,5), (1,2,3)]
	std::cout << work.set(1, 2, 30) << ' '  // 1（改值）
	          << work.set(2, 1, 7) << ' '   // 1（插入）
	          << work.set(0, 0, 0) << '\n'; // 1（写 0 即删除）
	work.print();                          // [(1,2,30), (2,1,7)]

	// 转置：四种调用（自动 + 三种强制策略）结果一致
	SparseMatrix<int> t_auto = sm.transpose();
	SparseMatrix<int> t_naive = sm.transpose(SparseMatrix<int>::Strategy::Naive);
	SparseMatrix<int> t_fast = sm.transpose(SparseMatrix<int>::Strategy::Fast);
	SparseMatrix<int> t_sort = sm.transpose(SparseMatrix<int>::Strategy::Sort);
	t_auto.print();                            // [(0,0,5), (0,2,4), (2,1,3), (3,0,2)]
	t_fast.print();                            // [(0,0,5), (0,2,4), (2,1,3), (3,0,2)]
	std::cout << t_auto.rows() << ' ' << t_auto.cols() << '\n'; // 4 3
	std::cout << t_auto.get(0, 2) << ' '       // 4
	          << t_naive.get(3, 0) << ' '      // 2
	          << t_sort.get(2, 1) << '\n';     // 3

	// 转置两次回到原矩阵
	sm.transpose().transpose().print(); // [(0,0,5), (0,3,2), (1,2,3), (2,0,4)]

	// 加法：位置相同时值相加，和为 0 就不存
	int grid2[12] = {
		-5, 0, 0, 0,
		 0, 7, 0, 0,
		 0, 0, 0, 0
	};
	SparseMatrix<int> sm2(grid2, 3, 4);
	SparseMatrix<int> sum = sm.add(sm2);
	sum.print();                                  // [(0,3,2), (1,1,7), (1,2,3), (2,0,4)]
	std::cout << sum.get(0, 0) << ' ' << sum.count() << '\n'; // 0 4

	// 乘法：3x4 乘 4x2 得 3x2
	int grid3[8] = {
		1, 0,
		0, 1,
		1, 1,
		2, 0
	};
	SparseMatrix<int> sm3(grid3, 4, 2);
	SparseMatrix<int> prod = sm.multiply(sm3);
	prod.print();      // [(0,0,9), (1,0,3), (1,1,3), (2,0,4)]
	prod.print_grid(); // [ 9 0 ]
	                   // [ 3 3 ]
	                   // [ 4 0 ]

	// 越界、维度不匹配、空矩阵
	try {
		sm.get(3, 0);
	}
	catch (const std::out_of_range& e) {
		std::cout << "catch: " << e.what() << '\n';
	}
	try {
		sm.add(SparseMatrix<int>(2, 2, 2));
	}
	catch (const std::invalid_argument& e) {
		std::cout << "catch: " << e.what() << '\n';
	}

	SparseMatrix<int> blank(2, 2, 2);
	blank.print();      // []
	blank.print_grid(); // [ 0 0 ]
	                    // [ 0 0 ]

	// ==================== 广义表 ====================
	std::cout << "\n========== 广义表 ==========\n";

	// 头尾链表存储；原子写法由 T 决定：char 用单引号，string 用双引号，数字裸写
	GeneralizedList<char> gl("('a',('b','c'),'d')");
	gl.print(); // ('a',('b','c'),'d')
	std::cout << gl.length() << ' ' << gl.depth() << ' '
	          << gl.atom_count() << '\n'; // 3 2 4

	// 空表、多层嵌套
	GeneralizedList<char> gl_empty("()");
	gl_empty.print(); // ()
	std::cout << gl_empty.empty() << ' ' << gl_empty.depth() << ' '
	          << gl_empty.length() << '\n'; // 1 1 0

	GeneralizedList<char> gl_deep("((()))");
	gl_deep.print();                                  // ((()))
	std::cout << gl_deep.depth() << ' '
	          << gl_deep.atom_count() << '\n';        // 3 0

	// 数字原子裸写
	GeneralizedList<int> gl_int("(1,(2,3),45)");
	gl_int.print();                                   // (1,(2,3),45)
	std::cout << gl_int.length() << ' ' << gl_int.depth() << ' '
	          << gl_int.atom_count() << '\n';         // 3 2 4

	// 字符串原子用双引号，可以含空格
	GeneralizedList<std::string> gl_str("(\"a b\",(\"c\"))");
	gl_str.print();                                          // ("a b",("c"))
	std::cout << gl_str.length() << ' ' << gl_str.atom_count() << '\n'; // 2 2

	// 解析时空白字符会被跳过
	GeneralizedList<char> gl_ws(" ( 'x' , 'y' ) ");
	gl_ws.print(); // ('x','y')

	// 拷贝构造 / 拷贝赋值 / 自赋值（都是深拷贝）
	GeneralizedList<char> gl_copy(gl);
	gl_copy.print(); // ('a',('b','c'),'d')

	GeneralizedList<char> gl_assigned("('z')");
	gl_assigned = gl;
	gl_assigned = gl_assigned;
	gl_assigned.print(); // ('a',('b','c'),'d')

	// 原子写法与类型不符、或语法错误，都会抛 invalid_argument
	try {
		GeneralizedList<char> bad("(a)"); // char 必须写成 'a'
		(void)bad;
	}
	catch (const std::invalid_argument& e) {
		std::cout << "catch: " << e.what() << '\n';
	}
	try {
		GeneralizedList<int> bad("('1')"); // 数字必须裸写
		(void)bad;
	}
	catch (const std::invalid_argument& e) {
		std::cout << "catch: " << e.what() << '\n';
	}
	try {
		GeneralizedList<char> bad("('a',('b')"); // 括号不匹配
		(void)bad;
	}
	catch (const std::invalid_argument& e) {
		std::cout << "catch: " << e.what() << '\n';
	}

	// ==================== 二叉树 ====================
	std::cout << "\n========== 二叉树 ==========\n";

	// 二叉链表；用括号表示法建树，print() 的输出刚好能再喂回去
	BinaryTree<int> bt;
	std::cout << bt.build_from_structure("1(2(4,5),3)") << '\n'; // 1

	bt.print(); // 1(2(4,5),3)
	std::cout << bt.size() << ' ' << bt.height() << ' '
	          << bt.leaf_count() << ' ' << bt.width() << '\n'; // 5 3 3 2

	// 四种遍历
	bt.print(BinaryTree<int>::PrintMode::Preorder);  // 1 2 4 5 3
	bt.print(BinaryTree<int>::PrintMode::Inorder);   // 4 2 5 1 3
	bt.print(BinaryTree<int>::PrintMode::Postorder); // 4 5 2 3 1
	bt.print(BinaryTree<int>::PrintMode::Levelorder); // 1 2 3 4 5

	// 只有单边孩子：缺的那边留空
	BinaryTree<int> bt_left;
	bt_left.build_from_structure("1(2,)");
	bt_left.print(); // 1(2,)

	BinaryTree<int> bt_right;
	bt_right.build_from_structure("1(,3)");
	bt_right.print(); // 1(,3)

	// 空树与单结点
	BinaryTree<int> bt_empty;
	bt_empty.print(); // ()
	std::cout << bt_empty.empty() << ' ' << bt_empty.size() << ' '
	          << bt_empty.height() << '\n'; // 1 0 0

	// 往返：把打印结果再建一次树，结果应完全一致
	BinaryTree<int> bt_round;
	bt_round.build_from_structure("1(2(4,5),3)");
	bt_round.print(); // 1(2(4,5),3)

	// 拷贝构造 / 拷贝赋值 / 自赋值（深拷贝）
	BinaryTree<int> bt_copy(bt);
	bt_copy.print(); // 1(2(4,5),3)

	BinaryTree<int> bt_assigned;
	bt_assigned = bt;
	bt_assigned = bt_assigned;
	bt_assigned.print(); // 1(2(4,5),3)

	// 非法输入：返回 0，树保持为空
	BinaryTree<int> bt_bad;
	std::cout << bt_bad.build_from_structure("1(2,3))") << ' '
	          << bt_bad.empty() << '\n'; // 0 1

	// ==================== 图 ====================
	std::cout << "\n========== 图 ==========\n";

	// 邻接矩阵；无向图，顶点 0..4。
	// 哨兵值取 9999：既要"足够大"（比任何真实边权都大），又要打印出来能看清；
	// 真实场景一般用 INT_MAX / 2，并注意留出加法余量。
	const int no_edge = 9999;
	AdjacencyMatrix<int> graph(5, no_edge);

	// 加边：无向图的 add_edge 会自动把 (u,v) 和 (v,u) 两个格子都写上
	graph.add_edge(0, 1, 2);
	graph.add_edge(0, 2, 3);
	graph.add_edge(1, 2, 1);
	graph.add_edge(1, 3, 4);
	graph.add_edge(2, 3, 5);
	graph.add_edge(3, 4, 6);

	// 矩阵形式：每行一个顶点，没有边的位置打印哨兵值
	graph.print();
	// 9999 2 3 9999 9999
	// 2 9999 1 4 9999
	// 3 1 9999 5 9999
	// 9999 4 5 9999 6
	// 9999 9999 9999 6 9999

	// 顶点数 / 边数 / 顶点 3 的度
	std::cout << graph.vertex_count() << ' ' << graph.edge_count() << ' '
	          << graph.degree(3) << '\n'; // 5 6 3

	// 遍历：邻接点按编号从小到大访问，所以输出是确定的
	graph.dfs(0); // 0 1 2 3 4
	graph.bfs(0); // 0 1 2 3 4

	// 最小生成树（Prim）：1-2(1) + 0-1(2) + 1-3(4) + 3-4(6) = 13
	std::cout << graph.prim() << '\n'; // 13

	// 单源最短路（Dijkstra）：dist 由调用者提供，不可达的位置写哨兵值
	int dist[5];
	size_t prev[5];
	graph.dijkstra(0, dist, prev);
	std::cout << dist[0] << ' ' << dist[1] << ' ' << dist[2] << ' '
	          << dist[3] << ' ' << dist[4] << '\n'; // 0 2 3 6 12

	// 多源最短路（Floyd）：dist 是 n*n 的数组，按行优先存放
	int all_dist[25];
	graph.floyd(all_dist);
	std::cout << all_dist[0 * 5 + 3] << ' ' << all_dist[0 * 5 + 4] << ' '
	          << all_dist[1 * 5 + 4] << '\n'; // 6 12 10

	// 有向图 + 拓扑排序：0->1, 0->2, 1->3, 2->3
	AdjacencyMatrix<int> dag(4, no_edge, true);
	dag.add_edge(0, 1, 1);
	dag.add_edge(0, 2, 1);
	dag.add_edge(1, 3, 1);
	dag.add_edge(2, 3, 1);

	size_t order[4];
	const bool dag_ok = dag.topological_sort(order);   // 先算，再打印（避免求值顺序问题）
	std::cout << dag_ok << ' ' << order[0] << ' ' << order[1] << ' '
	          << order[2] << ' ' << order[3] << '\n'; // 1 0 1 2 3

	// 有环就没有拓扑序：加一条 3->0 的边
	dag.add_edge(3, 0, 1);
	std::cout << dag.topological_sort(order) << '\n'; // 0

	// ---------- 邻接表 ----------
	// 同样一张无向图，换成邻接表存：空间 O(n + m)，但"有没有边"要扫链表
	AdjacencyList<int> list_graph(5, no_edge);
	list_graph.add_edge(0, 1, 2);
	list_graph.add_edge(0, 2, 3);
	list_graph.add_edge(1, 2, 1);
	list_graph.add_edge(1, 3, 4);
	list_graph.add_edge(2, 3, 5);
	list_graph.add_edge(3, 4, 6);

	// 每行一个顶点，括号里是 (终点, 权值)，顺序是插入的逆序（头插法）
	list_graph.print();
	// 0: (2,3) (1,2)
	// 1: (3,4) (2,1) (0,2)
	// 2: (3,5) (1,1) (0,3)
	// 3: (4,6) (2,5) (1,4)
	// 4: (3,6)

	std::cout << list_graph.edge_count() << ' ' << list_graph.degree(3) << '\n'; // 6 3

	// 遍历：dfs 顺序和矩阵版一致，bfs 因为邻居是插入逆序而不同
	list_graph.dfs(0); // 0 1 2 3 4
	list_graph.bfs(0); // 0 2 1 3 4

	// 最小生成树（Kruskal）：按边权排序 + 并查集判环，结果必须和 prim 相同
	std::cout << list_graph.kruskal() << '\n'; // 13

	// ---------- 关键路径（AOE 网）----------
	// 顶点是事件、弧是活动、权是工期：v0 -> v1(6) / v2(4) / v3(5)，
	// v1 -> v4(1)，v2 -> v4(1)，v3 -> v5(2)，v4 -> v6(9)，v5 -> v6(4)
	AdjacencyList<int> aoe(7, no_edge, true);
	aoe.add_edge(0, 1, 6);
	aoe.add_edge(0, 2, 4);
	aoe.add_edge(0, 3, 5);
	aoe.add_edge(1, 4, 1);
	aoe.add_edge(2, 4, 1);
	aoe.add_edge(3, 5, 2);
	aoe.add_edge(4, 6, 9);
	aoe.add_edge(5, 6, 4);

	int ve[7];
	int vl[7];
	const bool aoe_ok = aoe.critical_path(ve, vl);   // 先算，再打印
	std::cout << aoe_ok << '\n'; // 1
	for (int i = 0; i < 7; i++) {
		std::cout << ve[i] << ' ';
	}
	std::cout << '\n'; // 0 6 4 5 7 7 16
	for (int i = 0; i < 7; i++) {
		std::cout << vl[i] << ' ';
	}
	std::cout << '\n'; // 0 6 6 10 7 12 16

	// 关键活动：满足 e = ve[u] 与 l = vl[v] - w 相等的边（也就是关键路径 v0->v1->v4->v6）
	for (size_t u = 0; u < 7; u++) {
		for (size_t v = 0; v < 7; v++) {
			if (aoe.has_edge(u, v) && ve[u] == vl[v] - aoe.weight(u, v)) {
				std::cout << u << "->" << v << ' ';
			}
		}
	}
	std::cout << '\n'; // 0->1 1->4 4->6

	// ==================== 二叉排序树 ====================
	std::cout << "\n========== 二叉排序树 ==========\n";

	// 中序遍历天然递增，是二叉排序树最重要的性质
	BinarySearchTree<int> bst;
	const int bst_values[] = { 50, 30, 70, 20, 40, 60, 80 };
	for (int i = 0; i < 7; i++) {
		bst.insert(bst_values[i]);
	}

	bst.print(); // 20 30 40 50 60 70 80
	bst.print(BinarySearchTree<int>::PrintMode::Structure); // 50(30(20,40),70(60,80))
	bst.print(BinarySearchTree<int>::PrintMode::Levelorder); // 50 30 70 20 40 60 80
	std::cout << bst.size() << ' ' << bst.height() << '\n'; // 7 3

	// 不允许重复：再插 50 返回 0（false）
	std::cout << bst.insert(50) << '\n'; // 0

	// 查找与最值
	std::cout << bst.contains(40) << ' ' << bst.contains(45) << '\n'; // 1 0
	int bst_min = 0;
	int bst_max = 0;
	bst.min(bst_min);
	bst.max(bst_max);
	std::cout << bst_min << ' ' << bst_max << '\n'; // 20 80

	// 前驱 / 后继：value 不要求一定在树里
	int predecessor = 0;
	int successor = 0;
	bst.predecessor(45, predecessor);
	bst.successor(45, successor);
	std::cout << predecessor << ' ' << successor << '\n'; // 40 50

	// 区间查询：只访问根到区间的那几条路径，O(h + k)
	bst.print_range(35, 65); // 40 50 60

	// 删除：叶子、只有一个孩子、两个孩子（用中序后继替换）
	bst.erase(20); // 叶子
	bst.erase(30); // 只剩右孩子 40
	bst.erase(70); // 两个孩子，用后继 80 替换
	bst.print();   // 40 50 60 80
	bst.print(BinarySearchTree<int>::PrintMode::Structure); // 50(40,80(60,))

	// 按递增顺序插入会让二叉排序树退化成链：高度 = 结点数
	BinarySearchTree<int> chain;
	for (int i = 1; i <= 100; i++) {
		chain.insert(i);
	}
	std::cout << chain.size() << ' ' << chain.height() << '\n'; // 100 100

	// ==================== 顺序表 ====================
	std::cout << "\n========== 顺序表 ==========\n";

	SequentialList<int> seq(5);
	seq.print(); // []
	std::cout << seq.empty() << ' ' << seq.full() << ' ' << seq.size() << ' '
	          << seq.capacity() << '\n'; // 1 0 0 5

	seq.push_back(10);
	seq.push_back(20);
	seq.push_back(30);
	seq.print(); // [10, 20, 30]
	seq.insert(1, 15);
	seq.print(); // [10, 15, 20, 30]
	std::cout << seq.at(2) << ' ' << seq[0] << ' ' << seq.find(20) << ' '
	          << seq.find(99) << '\n'; // 20 10 2 -1
	seq.erase(1);
	seq.pop_back();
	seq.print(); // [10, 20]

	// ==================== 栈 ====================
	std::cout << "\n========== 栈 ==========\n";

	SequentialStack<int> sstack(3);
	sstack.print(); // []
	std::cout << sstack.empty() << ' ' << sstack.full() << ' ' << sstack.size()
	          << '\n'; // 1 0 0
	sstack.push(1);
	sstack.push(2);
	sstack.push(3);
	sstack.print(); // [3, 2, 1]
	std::cout << sstack.top() << '\n';   // 3
	std::cout << sstack.push(4) << '\n'; // 0（满了）
	sstack.pop();
	std::cout << sstack.top() << '\n'; // 2

	LinkedStack<int> lstack;
	lstack.push(1);
	lstack.push(2);
	lstack.push(3);
	lstack.print(); // [3, 2, 1]
	std::cout << lstack.size() << ' ' << lstack.top() << '\n'; // 3 3
	lstack.pop();
	lstack.print(); // [2, 1]

	// ==================== 链队列 ====================
	std::cout << "\n========== 链队列 ==========\n";

	LinkedQueue<int> lqueue;
	lqueue.print(); // []
	lqueue.push(1);
	lqueue.push(2);
	lqueue.push(3);
	lqueue.print(); // [1, 2, 3]
	std::cout << lqueue.front() << ' ' << lqueue.back() << ' ' << lqueue.size()
	          << '\n'; // 1 3 3
	lqueue.pop();
	lqueue.push(4);
	lqueue.print(); // [2, 3, 4]
	while (lqueue.pop()) {
	}
	std::cout << lqueue.empty() << '\n'; // 1
	std::cout << lqueue.pop() << '\n';   // 0

	// ==================== 并查集 ====================
	std::cout << "\n========== 并查集 ==========\n";

	UnionFind uf(6);
	std::cout << uf.count() << ' ' << uf.connected(0, 1) << '\n'; // 6 0
	uf.unite(0, 1);
	uf.unite(2, 3);
	uf.unite(1, 3);
	std::cout << uf.count() << ' ' << uf.connected(0, 3) << ' '
	          << uf.connected(0, 4) << '\n'; // 3 1 0
	std::cout << uf.size_of(0) << ' ' << uf.size_of(4) << '\n'; // 4 1
	uf.unite(4, 5);
	uf.unite(0, 5);
	std::cout << uf.count() << ' ' << uf.connected(0, 5) << '\n'; // 1 1

	// ==================== 平衡二叉树（AVL） ====================
	std::cout << "\n========== 平衡二叉树（AVL） ==========\n";

	AvlTree<int> avl;
	const int avl_values[] = { 50, 30, 70, 20, 40, 60, 80 };
	for (int i = 0; i < 7; i++) {
		avl.insert(avl_values[i]);
	}
	avl.print(); // 20 30 40 50 60 70 80
	avl.print(AvlTree<int>::PrintMode::Structure); // 50(30(20,40),70(60,80))
	std::cout << avl.size() << ' ' << avl.height() << '\n'; // 7 3

	// 递增插入：BST 退化，AVL 保持 O(log n)
	AvlTree<int> avl_chain;
	for (int i = 1; i <= 100; i++) {
		avl_chain.insert(i);
	}
	std::cout << avl_chain.size() << ' ' << avl_chain.height() << '\n'; // 100 7

	// ==================== 红黑树 ====================
	std::cout << "\n========== 红黑树 ==========\n";

	RedBlackTree<int> rbt;
	for (int i = 0; i < 7; i++) {
		rbt.insert(avl_values[i]);
	}
	rbt.print(); // 20 30 40 50 60 70 80
	rbt.print(RedBlackTree<int>::PrintMode::Structure); // 50(30(20,40),70(60,80))
	rbt.print(RedBlackTree<int>::PrintMode::Colored); // 50B(30B(20R,40R),70B(60R,80R))
	std::cout << rbt.size() << ' ' << rbt.height() << '\n'; // 7 3
	rbt.erase(20);
	rbt.print(); // 30 40 50 60 70 80

	RedBlackTree<int> rbt_chain;
	for (int i = 1; i <= 100; i++) {
		rbt_chain.insert(i);
	}
	std::cout << rbt_chain.size() << ' ' << rbt_chain.height() << '\n'; // 100 11

	// ==================== 哈希表 ====================
	std::cout << "\n========== 哈希表 ==========\n";

	ChainedHashTable<int> chained(5); // 桶数取 5
	for (int i = 0; i < 5; i++) {
		chained.insert(i * 5 + 1); // 1 6 11 16 21 全部落进桶 1
	}
	chained.print();
	std::cout << chained.size() << ' ' << chained.bucket_count() << ' '
	          << chained.load_factor() << '\n'; // 5 5 1
	const bool erased = chained.erase(11);
	std::cout << erased << ' ' << chained.contains(11) << '\n'; // 1 0

	OpenAddressingTable<int> open(11, OpenAddressingTable<int>::Probing::Linear);
	for (int i = 0; i < 4; i++) {
		open.insert(i * 11 + 5); // 5 16 27 38 全部落进槽 5
	}
	open.print();
	open.erase(5);
	open.print();
	std::cout << open.size() << ' ' << open.capacity() << ' '
	          << open.load_factor() << '\n'; // 3 11 0.272727

	// 开放定址：放不下时用 rehash 换更大的表
	const bool rehash_ok = open.rehash(23);      // 先算再打印，别和 capacity() 写在同一表达式里
	std::cout << rehash_ok << ' ' << open.capacity() << ' ' << open.load_factor() << '\n'; // 1 23 0.130435

	// ==================== 排序 ====================
	std::cout << "\n========== 排序 ==========\n";

	const int sort_base[] = { 49, 38, 65, 97, 76, 13, 27, 49 };
	int sort_data[8];

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	insert_sort(sort_data, 8);
	std::cout << "insert_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	binary_insert_sort(sort_data, 8);
	std::cout << "binary_insert_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	shell_sort(sort_data, 8);
	std::cout << "shell_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	bubble_sort(sort_data, 8);
	std::cout << "bubble_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	quick_sort(sort_data, 8);
	std::cout << "quick_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	select_sort(sort_data, 8);
	std::cout << "select_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	heap_sort(sort_data, 8);
	std::cout << "heap_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	merge_sort(sort_data, 8);
	std::cout << "merge_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	for (int i = 0; i < 8; i++) { sort_data[i] = sort_base[i]; }
	radix_sort(sort_data, 8);
	std::cout << "radix_sort: ";
	for (int i = 0; i < 8; i++) { std::cout << sort_data[i] << (i + 1 < 8 ? ' ' : '\n'); }

	return 0;}
