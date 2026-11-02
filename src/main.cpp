#include <iostream>

#include "LinearList/DoubleLinkedList.hpp"
#include "LinearList/SingleLinkedList.hpp"
#include "Queue/CircularQueue.hpp"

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

	return 0;
}
