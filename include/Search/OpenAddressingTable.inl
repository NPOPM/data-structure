#pragma once

#include "OpenAddressingTable.hpp"

// 判断一个数是不是质数（试除法，只试到 sqrt(x)）。
template<typename T>
bool OpenAddressingTable<T>::is_prime(size_t x) {
	if (x < 2) {
		return false;
	}
	if (x % 2 == 0) {
		return x == 2;
	}
	if (x % 3 == 0) {
		return x == 3;
	}
	for (size_t i = 5; i <= x / i; i += 6) {
		if (x % i == 0 || x % (i + 2) == 0) {
			return false;
		}
	}
	return true;
}

// 求不小于 n 的、且"被 4 除余 3"的最小质数。
template<typename T>
size_t OpenAddressingTable<T>::next_prime(size_t n) {
	size_t candidate = n + (3 - (n % 4));
	while (!is_prime(candidate)) {
		candidate += 4;
	}
	return candidate;
}

// 哈希函数 h1：除留余数法，把关键字映射到 [0, capacity_)。
template<typename T>
size_t OpenAddressingTable<T>::hash_of(const T& key) const {
	return key % capacity_;
}

// 双散列用的第二个哈希函数 h2。
template<typename T>
size_t OpenAddressingTable<T>::hash2_of(const T& key) const {
	return (key % capacity_) % (capacity_ - 1) + 1;
}

// 算"第 i 次探测"的槽下标。
template<typename T>
size_t OpenAddressingTable<T>::probe(size_t h1, size_t h2, size_t i) const {
	const long long mod = static_cast<long long>(capacity_);
	long long index = static_cast<long long>(h1);

	switch (probing_) {
	case Probing::Linear: {  // 线性探测
		index += static_cast<long long>(i);
		break;
	}

	case Probing::Quadratic: { // 二次探测 
		const long long k = static_cast<long long>((i + 1) / 2);
		const long long offset = k * k;
		if (i % 2 == 1) {
			index += offset;
		}
		else {
			index -= offset;
		}
		break;
	}

	case Probing::DoubleHashing: { // 双散列
		index += static_cast<long long>(i) * static_cast<long long>(h2);
		break;
	}
	}

	index %= mod;
	if (index < 0) {
		index += mod;
	}
	return static_cast<size_t>(index);
}

// 沿探测序列查找 key，顺便算出"没找到时该插到哪里"。
template<typename T>
size_t OpenAddressingTable<T>::find_slot(const T& key, bool& found) const {
	// 计算 h1 和 h2
	const size_t h1 = hash_of(key);
	const size_t h2 = hash2_of(key);

	size_t first_deleted = capacity_;
	size_t first_empty = capacity_;

	for (size_t i = 0; i < capacity_; i++) {
		const size_t index = probe(h1, h2, i);

		if (states_[index] == State::Occupied) {
			// 在表里找到了对应值
			if (slots_[index] == key) {
				found = true;
				return index;
			}
		}
		else if (states_[index] == State::Deleted) {
			// 只记录第一个墓碑
			if (first_deleted == capacity_) {
				first_deleted = index;
			}
		}
		else {
			if (first_empty == capacity_) {
				first_empty = index;
			}
			break;
		}
	}

	found = false;
	return (first_deleted != capacity_) ? first_deleted : first_empty;
}

// 把换成 new_capacity 个槽的新表，把现有元素全部重新插入（rehash 的内部实现）。
template<typename T>
void OpenAddressingTable<T>::rebuild(size_t new_capacity) {
	T* old_slots = slots_;
	State* old_states = states_;
	const size_t old_capacity_ = capacity_;

	slots_ = new T[new_capacity]();
	states_ = new State[new_capacity]();
	capacity_ = new_capacity;
	size_ = 0;

	// 将旧表中 Occupied 的元素插入新表
	for (size_t i = 0; i < old_capacity_; i++) {
		if (old_states[i] != State::Occupied) {
			continue;
		}

		// 找合适的位置插入 old_slots[i]
		const T key = old_slots[i];
		bool found = false;
		const size_t index = find_slot(key, found);

		if (found || index == capacity_) {
			continue;
		}

		slots_[index] = key;
		states_[index] = State::Occupied;
		size_++;
	}

	delete[] old_slots;
	delete[] old_states;
}

// 构造一个空表。
template<typename T>
OpenAddressingTable<T>::OpenAddressingTable(size_t requested_capacity, Probing probing) {
	const size_t capacity = next_prime(requested_capacity);
	slots_ = new T[capacity]();
	states_ = new State[capacity]();
	capacity_ = capacity;
	size_ = 0;
	probing_ = probing;
}

// 析构表，释放两个数组。
template<typename T>
OpenAddressingTable<T>::~OpenAddressingTable() {
	delete[] slots_;
	delete[] states_;
}

// 拷贝构造，深拷贝另一张表。
template<typename T>
OpenAddressingTable<T>::OpenAddressingTable(const OpenAddressingTable& other)
	: slots_(nullptr), states_(nullptr), capacity_(other.capacity_),
	size_(other.size_), probing_(other.probing_) {
	slots_ = new T[capacity_];
	states_ = new State[capacity_];

	for (size_t i = 0; i < capacity_; i++) {
		slots_[i] = other.slots_[i];
		states_[i] = other.states_[i];
	}
}

// 拷贝赋值，深拷贝另一张表。
template<typename T>
OpenAddressingTable<T>& OpenAddressingTable<T>::operator=(const OpenAddressingTable& other) {
	if (this == &other) {
		return *this;
	}

	OpenAddressingTable<T> copy(other);

	T* old_slots = slots_;
	State* old_states = states_;
	slots_ = copy.slots_;
	states_ = copy.states_;
	capacity_ = copy.capacity_;
	size_ = copy.size_;
	probing_ = copy.probing_;
	copy.slots_ = old_slots;
	copy.states_ = old_states;

	return *this;
}

// 插入一个关键字。
template<typename T>
bool OpenAddressingTable<T>::insert(const T& key) {
	// 若插入后超过装填因子上限，则插入失败
	if (size_ + 1 > capacity_ * 0.75) {
		return false;
	}

	bool found = false;
	const size_t index = find_slot(key, found);

	// 如果在表中找到了相同的 key，不执行插入
	if (found || index == capacity_) {
		return false;
	}

	// 执行插入
	slots_[index] = key;
	states_[index] = State::Occupied;
	size_++;
	return true;
}

// 删除一个关键字（只打墓碑，不真的清空槽）。
template<typename T>
bool OpenAddressingTable<T>::erase(const T& key) {
	bool found = false;
	const size_t index = find_slot(key, found);

	// 要删除的值不在表中
	if (!found) {
		return false;
	}

	// 删除，将对应位置的状态设为墓碑值
	states_[index] = State::Deleted;

	size_--;
	return true;
}

// 判断关键字是否存在。
template<typename T>
bool OpenAddressingTable<T>::contains(const T& key) const {
	bool found = false;
	find_slot(key, found);
	return found;
}

// 判断表是否为空。
template<typename T>
bool OpenAddressingTable<T>::empty() const {
	return size_ == 0;
}

// 获取元素个数（墓碑不算）。
template<typename T>
size_t OpenAddressingTable<T>::size() const {
	return size_;
}

// 获取槽数。
template<typename T>
size_t OpenAddressingTable<T>::capacity() const {
	return capacity_;
}

// 获取装填因子。
template<typename T>
double OpenAddressingTable<T>::load_factor() const {
	return (double)size_ / (double)capacity_;
}

// 获取当前的探测方式。
template<typename T>
typename OpenAddressingTable<T>::Probing OpenAddressingTable<T>::probing() const {
	return probing_;
}

// 清空整张表（所有槽恢复成 Empty，槽数不变）。
template<typename T>
void OpenAddressingTable<T>::clear() {
	for (size_t i = 0; i < capacity_; i++) {
		slots_[i] = T();
		states_[i] = State::Empty;
	}
	size_ = 0;
}

// 换一张更大的表，把所有元素重新插进去。
template<typename T>
bool OpenAddressingTable<T>::rehash(size_t requested_capacity) {
	const size_t new_capacity = next_prime(requested_capacity);

	// 检测新表能不能正确装下现有元素
	if (size_ * 4 > new_capacity * 3) {
		return false;
	}

	rebuild(new_capacity);
	return true;
}

// 打印整张表，每个槽一行，行尾换行，O(capacity)。
template<typename T>
void OpenAddressingTable<T>::print() const {
	for (size_t i = 0; i < capacity_; i++) {
		std::cout << i << ": ";

		switch (states_[i]) {
		case State::Occupied: {
			atom_text::print(slots_[i]);
			break;
		}
		case State::Deleted: {
			std::cout << "(deleted)";
			break;
		}
		case State::Empty: {
			std::cout << "(empty)";
			break;
		}
		}

		std::cout << '\n';
	}
}
