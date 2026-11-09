/*
	广义表（头尾链表表示法）
*/

#pragma once

#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

/**
 * @brief 广义表（头尾链表表示法）。
 *
 * 广义表要么是空表，要么由若干元素组成，元素可以是原子，也可以是另一个广义表。
 * 从文本构造时的语法：
 *
 *     list    := '(' [ element { ',' element } ] ')'
 *     element := list | atom
 *     atom    := '\'' 一个字符 '\''     单引号：char 原子，如 'a'、'1'、','、'\''
 *              | '"' 若干字符 '"'       双引号：string 原子，如 "abc"、"a b"、"a,b"
 *              | 裸 token               裸写：数字原子，如 1、-2.5、45
 *
 * 引号内支持五种转义：\\ \' \" \n \t；其他反斜杠组合、以及缺少右引号都算语法错误。
 *
 * 哪几种写法合法由 T 决定（严格模式，写错抛 std::invalid_argument）：
 *  - T = char        只能用单引号，且引号内恰好一个字符（'' 和 'ab' 都报错）；
 *  - T = std::string 只能用双引号，内容不限（可以含空格、逗号、括号、另一种引号）；
 *  - T 是算术类型    只能裸写，带引号报错（char 本身也属于算术类型，但它按第一条走）。
 *
 * 存储用教材的头尾链表：每个结点表示"表里的一个元素"，同层元素用 tail_ 串起来，
 * 元素的子表用 head_ 指向子表的第一个结点。所以 ('a',('b','c'),'d') 是这样的：
 *
 *     [原子 'a'] --tail--> [子表] --tail--> [原子 'd'] --tail--> nullptr
 *                            |
 *                            +--head--> [原子 'b'] --tail--> [原子 'c'] --tail--> nullptr
 *
 * 约定：
 *  - 空表的 root_ 为 nullptr，深度算 1（教材约定，所以 () 深度 1、((a)) 深度 2）；
 *  - 原子本身不算表，递归内部记深度为 0；
 *  - length() 只数最外层元素个数，('a',('b','c'),'d') 是 3 而不是 4。
 *
 * @tparam T 原子类型，需要可默认构造、可拷贝构造、可赋值（结点里按值存原子），
 *           并且要能按上面的规则从文本解析出来：算术类型、char、std::string 之一。
 *           print 需要 T 支持 operator<<。
 */
template<typename T>
class GeneralizedList {

private:

	/**
	 * @brief 头尾链表的一个结点，表示表里的一个元素。
	 */
	struct Node {
		bool is_atom_;  // true 表示这个元素是原子，false 表示是子表
		T    atom_;     // is_atom_ 为 true 时有效
		Node* head_;    // is_atom_ 为 false 时有效：子表的第一个元素，空子表为 nullptr
		Node* tail_;    // 同层的下一个元素，nullptr 表示本层到此结束

		/**
		 * @brief 构造一个原子结点。
		 * @param atom 原子的值。
		 */
		Node(const T& atom) : is_atom_(true), atom_(atom), head_(nullptr), tail_(nullptr) {
		}

		/**
		 * @brief 构造一个子表结点。
		 * @param head 子表的第一个元素结点，空子表传 nullptr。
		 */
		Node(Node* head) : is_atom_(false), atom_(), head_(head), tail_(nullptr) {
		}
	};

	Node* root_;  // 最外层表的第一个元素结点，空表为 nullptr

	/**
	 * @brief 递归释放一条 tail_ 链（连同各自的子表）。
	 * @param node 链的第一个结点，可以为 nullptr。
	 * @note 不碰对象状态，所以是 static。
	 */
	static void destroy(Node* node);

	/**
	 * @brief 递归深拷贝一条 tail_ 链（连同各自的子表）。
	 * @param node 链的第一个结点，可以为 nullptr。
	 * @return Node* 新链的第一个结点；输入为 nullptr 时返回 nullptr。
	 * @note 不碰对象状态，所以是 static。
	 */
	static Node* clone(const Node* node);

	/**
	 * @brief 求一条 tail_ 链所表示的表的深度。
	 * @param node 链的第一个结点，可以为 nullptr（表示空表）。
	 * @return size_t 深度：空表返回 1，全是原子的表也返回 1，每多套一层加 1。
	 * @note 不碰对象状态，所以是 static。
	 */
	static size_t depth_of(const Node* node);

	/**
	 * @brief 求一条 tail_ 链的元素个数（只数这一层）。
	 * @param node 链的第一个结点，可以为 nullptr。
	 * @return size_t 元素个数。
	 * @note 不碰对象状态，所以是 static。
	 */
	static size_t length_of(const Node* node);

	/**
	 * @brief 递归统计一条 tail_ 链里的原子总数（含所有子表里的）。
	 * @param node 链的第一个结点，可以为 nullptr。
	 * @return size_t 原子个数。
	 * @note 不碰对象状态，所以是 static。
	 */
	static size_t atoms_of(const Node* node);

	/**
	 * @brief 递归打印一条 tail_ 链，形如 (a,(b,c),d)。
	 * @param node 链的第一个结点，nullptr 时打印 "()"。
	 * @note 原子按"正常输出"打印：char 直接打字符、string 直接打内容、数字直接打数字，
	 *       都不带引号。所以打印结果一般不能再解析回去，它只是调试输出。
	 * @note 不碰对象状态，所以是 static。
	 */
	static void print_node(const Node* node);

	/**
	 * @brief 跳过空白字符（空格、制表、回车、换行）。
	 * @param cursor 游标引用，函数返回时指向第一个非空白字符。
	 */
	static void skip_blank(const char*& cursor);

	/**
	 * @brief 扫描一个引号字面量并把转义解码出来。
	 * @param cursor 进入时指向开引号，返回时指向配对的右引号之后。
	 * @param quote 引号字符：'\'' 表示 char 原子，'"' 表示 string 原子。
	 * @return std::string 解码后的内容。
	 * @throws std::invalid_argument 引号没有闭合、或出现 \\ \' \" \n \t 以外的转义时抛出。
	 */
	static std::string scan_quoted(const char*& cursor, char quote);

	/**
	 * @brief 把一段已经去掉引号的文本转成原子值。
	 * @param text 解码后的原子文本。
	 * @param out 输出参数，写入转换结果。
	 * @param tag std::false_type 走 istringstream（数字、char），
	 *            std::true_type 走直接赋值（std::string，可以含空格）。
	 * @return true 转换成功；false 文本不是合法的 T（只有走 istringstream 时才可能失败）。
	 * @note 用 tag 分派而不是 if constexpr：MinGW 的 g++ 6.3 不支持 if constexpr，
	 *       而这两个是函数模板，只会实例化真正被调用的那一个，所以不会因为
	 *       "用不到的分支编译不过"而报错。
	 */
	template<typename U>
	static bool to_atom(const std::string& text, U& out, std::false_type tag);

	template<typename U>
	static bool to_atom(const std::string& text, U& out, std::true_type tag);

	/**
	 * @brief 从游标位置解析一个列表（含最外层的括号），递归下降。
	 * @param cursor 游标引用，进入时指向 '('，返回时指向匹配的 ')' 之后。
	 * @return Node* 本层第一个元素结点，空表返回 nullptr。
	 * @throws std::invalid_argument 括号不匹配、空元素、原子写法与 T 不符、原子无法
	 *         转成 T 时抛出。
	 * @note 语法见类注释：元素可以是子表，也可以是单引号 char、双引号 string、
	 *       或裸写的数字。
	 * @note 解析中途失败时要自己把已建好的链释放掉（局部指针 + try/catch），
	 *       否则异常会漏内存。
	 */
	static Node* parse_list(const char*& cursor);

public:
	/**
	 * @brief 构造一个空表，打印出来是 ()。
	 */
	GeneralizedList();

	/**
	 * @brief 从字符串解析构造，例如 "('a',('b','c'),'d')" 或 "(1,(2,3),45)"。
	 * @param text 要解析的文本，最外层必须是括号，允许首尾有空白字符。
	 * @throws std::invalid_argument 语法错误时抛出（括号不匹配、空元素、顶层不是
	 *         括号、原子写法与 T 不符、原子无法转成 T 等）。
	 * @note 解析失败时当前对象保持为空表（不会留下半成品）。
	 */
	explicit GeneralizedList(const char* text);

	/**
	 * @brief 析构广义表，递归释放所有结点。
	 */
	~GeneralizedList();

	/**
	 * @brief 拷贝构造，深拷贝整张表。
	 * @param other 要拷贝的广义表。
	 */
	GeneralizedList(const GeneralizedList& other);

	/**
	 * @brief 拷贝赋值，深拷贝整张表。
	 * @param other 要拷贝的广义表。
	 * @return GeneralizedList& 自身引用，支持链式赋值。
	 */
	GeneralizedList& operator=(const GeneralizedList& other);

	/**
	 * @brief 判断是否为空表，O(1)。
	 * @return true  空表 ()。
	 * @return false 至少有一个元素。
	 */
	bool empty() const;

	/**
	 * @brief 求广义表的深度，O(n)。
	 * @return size_t 深度：空表 () 为 1，((a)) 为 2，((())) 为 3。
	 */
	size_t depth() const;

	/**
	 * @brief 求最外层元素个数，O(n)。
	 * @return size_t 元素个数：('a',('b','c'),'d') 为 3，() 为 0。
	 */
	size_t length() const;

	/**
	 * @brief 统计原子总数（含所有子表），O(n)。
	 * @return size_t 原子个数：('a',('b','c'),'d') 为 4，((())) 为 0。
	 */
	size_t atom_count() const;

	/**
	 * @brief 打印广义表（调试用），输出形如 (a,(b,c),d)。
	 * @note 原子按"正常输出"打印、不带引号，所以输出一般不能再解析回去。
	 */
	void print() const;
};

#include "GeneralizedList.inl"
