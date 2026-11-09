#pragma once

#include "GeneralizedList.hpp"

// 递归释放一条 tail_ 链（连同各自的子表）。
template<typename T>
void GeneralizedList<T>::destroy(Node* node) {
	while (node != nullptr) {
		Node* next = node->tail_;
		// 如果是子表，要先把里面的结点清掉
		if (!node->is_atom_) {
			destroy(node->head_);
		}
		delete node;
		node = next;
	}
}

// 递归深拷贝一条 tail_ 链（连同各自的子表）。
template<typename T>
typename GeneralizedList<T>::Node* GeneralizedList<T>::clone(const Node* node) {
	Node* first = nullptr;
	Node* last = nullptr;
	for (const Node* ptr = node; ptr != nullptr; ptr = ptr->tail_) {
		Node* copy = ptr->is_atom_ ? new Node(ptr->atom_) : new Node(clone(ptr->head_));
		if (last == nullptr) {
			first = copy;
		}
		else {
			last->tail_ = copy;
		}
		last = copy;
	}
	return first;
}

// 求一条 tail_ 链所表示的表的深度。
template<typename T>
size_t GeneralizedList<T>::depth_of(const Node* node) {
	// 空表深度为1
	if (node == nullptr) {
		return 1;
	}
	size_t max_child = 0;  // 子表最大深度
	for (const Node* ptr = node; ptr != nullptr; ptr = ptr->tail_) {
		const size_t temp = ptr->is_atom_ ? 0 : depth_of(ptr->head_);
		max_child = temp > max_child ? temp : max_child;
	}
	return max_child + 1;
}

// 求一条 tail_ 链的元素个数（只数这一层）。
template<typename T>
size_t GeneralizedList<T>::length_of(const Node* node) {
	size_t result = 0;
	for (const Node* ptr = node; ptr != nullptr; ptr = ptr->tail_) {
		result++;
	}
	return result;
}

// 递归统计一条 tail_ 链里的原子总数（含所有子表里的）。
template<typename T>
size_t GeneralizedList<T>::atoms_of(const Node* node) {
	size_t result = 0;
	for (const Node* ptr = node; ptr != nullptr; ptr = ptr->tail_) {
		result += ptr->is_atom_ ? 1 : atoms_of(ptr->head_);
	}
	return result;
}

// 递归打印一条 tail_ 链，形如 (a,(b,c),d)。
template<typename T>
void GeneralizedList<T>::print_node(const Node* node) {
	std::cout << '(';
	for (const Node* ptr = node; ptr != nullptr; ptr = ptr->tail_) {
		if (ptr != node) {
			std::cout << ',';
		}
		if (ptr->is_atom_) {
			std::cout << ptr->atom_;
		}
		else {
			print_node(ptr->head_);
		}
	}
	std::cout << ')';
}

// 跳过空白字符（空格、制表、回车、换行）。
template<typename T>
void GeneralizedList<T>::skip_blank(const char*& cursor) {
	while (*cursor == ' ' || *cursor == '\t' || *cursor == '\n' || *cursor == '\r') {
		cursor++;
	}
}

// 扫描一个引号字面量并把转义解码出来。
template<typename T>
std::string GeneralizedList<T>::scan_quoted(const char*& cursor, char quote) {
	// 光标开始时指向左引号，跳过左引号
	cursor++;

	std::string content;
	while (true) {
		const char c = *cursor;  // 光标指向的字符，我们要对它进行解析
		if (c == '\0') {  // 走到串尾还没遇到右引号
			throw std::invalid_argument("GeneralizedList:unterminated quoted atom");
		}
		if (c == quote) {  // 右引号
			cursor++;
			return content;
		}
		if (c == '\\') {  // 转义
			cursor++;  // 让光标指向反斜杠后面的字符
			switch (*cursor) {
			case '\\':
				content += '\\';
				break;
			case '\'':
				content += '\'';
				break;
			case '"':
				content += '"';
				break;
			case 'n':
				content += '\n';
				break;
			case 't':
				content += '\t';
				break;
			default:
				throw std::invalid_argument("GeneralizedList: bad escape sequence");
			}
			cursor++;
			continue;
		}

		// 普通字符
		content += c;
		cursor++;
	}
}

// 把一段已经去掉引号的文本转成原子值。
template<typename T>
template<typename U>
bool GeneralizedList<T>::to_atom(const std::string& text, U& out, std::false_type) {
	std::istringstream iss(text);
	iss >> std::noskipws >> out;  // noskipws：原子可能是空格、制表符
	if (iss.fail()) {
		return false;
	}
	iss >> std::ws;
	return iss.eof();
}

template<typename T>
template<typename U>
bool GeneralizedList<T>::to_atom(const std::string& text, U& out, std::true_type) {
	out = text;
	return true;
}

// 从游标位置解析一个列表（含最外层的括号），递归下降。
template<typename T>
typename GeneralizedList<T>::Node* GeneralizedList<T>::parse_list(const char*& cursor) {
	// 必须从'('开始
	if (*cursor != '(') {
		throw std::invalid_argument("GeneralizedList: expect '('");
	}
	cursor++;
	skip_blank(cursor);

	Node* first = nullptr;
	Node* last = nullptr;

	try {
		// 空表
		if (*cursor == ')') {
			cursor++;
			return nullptr;
		}

		// 循环解析每个元素
		while (true) {
			skip_blank(cursor);
			Node* element = nullptr;

			// 递归解析子表
			if (*cursor == '(') {
				element = new Node(parse_list(cursor));
			}
			// 带引号的原子
			else if (*cursor == '\'' || *cursor == '"') {
				const char quote = *cursor;
				if (quote == '\'' && !std::is_same<T, char>::value) {
					throw std::invalid_argument("GeneralizedList: single-quoted atom requires T = char");
				}
				if (quote == '"' && !std::is_same<T, std::string>::value) {
					throw std::invalid_argument("GeneralizedList: double-quoted atom requires T = std::string");
				}
				const std::string content = scan_quoted(cursor, quote);
				if (quote == '\'' && content.size() != 1) {
					throw std::invalid_argument("GeneralizedList: char atom must hold exactly one character");
				}
				T value;
				if (!to_atom(content, value, std::is_same<T, std::string>())) {
					throw std::invalid_argument("GeneralizedList: atom cannot be converted to T");
				}
				element = new Node(value);
			}
			// 空元素
			else if (*cursor == '\0' || *cursor == ',' || *cursor == ')') {
				throw std::invalid_argument("GeneralizedList: empty element");
			}
			// 裸写的数字
			else {
				if (std::is_same<T, char>::value || std::is_same<T, std::string>::value || !std::is_arithmetic<T>::value) {
					throw std::invalid_argument("GeneralizedList: bare atom is only for numeric T");
				}
				const char* begin = cursor;
				while (*cursor != '\0' && *cursor != '(' && *cursor != ')' && *cursor != ',' && *cursor != '\'' && *cursor != '"') {
					cursor++;
				}
				const std::string token(begin, static_cast<size_t>(cursor - begin));
				T value;
				if (!to_atom(token, value, std::false_type())) {
					throw std::invalid_argument("GeneralizedList: atom cannot be converted to T");
				}
				element = new Node(value);
			}

			// 将新结点挂到本层的 tail_ 链上
			if (last == nullptr) {
				first = element;
			}
			else {
				last->tail_ = element;
			}
			last = element;

			// 检测后面是否是','或')'
			skip_blank(cursor);
			if (*cursor == ',') {
				cursor++;
				continue;
			}
			if (*cursor == ')') {
				cursor++;
				break;
			}
			throw std::invalid_argument("GeneralizedList: expect ',' or ')'");
		}
	}

	// 如果中途抛出异常，要把已经建好的链还回去
	catch (...) {
		destroy(first);
		throw;
	}

	return first;
}

// 构造一个空表，打印出来是 ()。
template<typename T>
GeneralizedList<T>::GeneralizedList()
	: root_(nullptr) {

}

// 从字符串解析构造，例如 "('a',('b','c'),'d')" 或 "(1,(2,3),45)"。
template<typename T>
GeneralizedList<T>::GeneralizedList(const char* text)
	: root_(nullptr) {
	if (text == nullptr) {
		throw std::invalid_argument("GeneralizedList: null text");
	}

	const char* cursor = text;
	skip_blank(cursor);
	root_ = parse_list(cursor);

	// 如果解析之后后面还有东西，这也是错的
	skip_blank(cursor);
	if (*cursor != '\0') {
		destroy(root_);
		root_ = nullptr;
		throw std::invalid_argument("GeneralizedList: trailing characters");
	}
}

// 析构广义表，递归释放所有结点。
template<typename T>
GeneralizedList<T>::~GeneralizedList() {
	destroy(root_);
}

// 拷贝构造，深拷贝整张表。
template<typename T>
GeneralizedList<T>::GeneralizedList(const GeneralizedList& other)
	: root_(nullptr) {
	root_ = clone(other.root_);
}

// 拷贝赋值，深拷贝整张表。
template<typename T>
GeneralizedList<T>& GeneralizedList<T>::operator=(const GeneralizedList<T>& other) {
	if (this == &other) {
		return *this;
	}
	Node* new_root = clone(other.root_);
	destroy(root_);
	root_ = new_root;
	return *this;
}

// 判断是否为空表，O(1)。
template<typename T>
bool GeneralizedList<T>::empty() const {
	return root_ == nullptr;
}

// 求广义表的深度，O(n)。
template<typename T>
size_t GeneralizedList<T>::depth() const {
	return depth_of(root_);
}

// 求最外层元素个数，O(n)。
template<typename T>
size_t GeneralizedList<T>::length() const {
	return length_of(root_);
}

// 统计原子总数（含所有子表），O(n)。
template<typename T>
size_t GeneralizedList<T>::atom_count() const {
	return atoms_of(root_);
}

// 打印广义表（调试用），输出形如 (a,(b,c),d)。
template<typename T>
void GeneralizedList<T>::print() const {
	print_node(root_);
	std::cout << '\n';
}
