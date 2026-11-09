/*
	原子文本的统一约定（广义表、二叉树共用）
*/

#pragma once

#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>

/**
 * @brief 原子（元素值）在文本里的写法约定，广义表和二叉树共用这一份。
 *
 * 规则按 T 严格区分：
 *  - T = char        只能用单引号：'a'、'1'、','、'\''、'\n'
 *  - T = std::string 只能用双引号："abc"、"a b"、"a,b"、"\""
 *  - 算术类型        只能裸写：1、-2.5、45（char 也是算术类型，但它按第一条走）
 *
 * 引号内支持五种转义：\\ \' \" \n \t；其他反斜杠组合、以及缺少右引号都算错误。
 *
 * parse 和 print 互逆：parse(print(x)) 得到同一个值，所以 print 的输出可以再喂回
 * parse（广义表的 print、二叉树的括号表示法都靠这个性质）。
 *
 * 这一层不抛异常，失败时返回 atom_text::Error；**抛什么异常、消息怎么写，由调用者
 * 决定**——规则只有这一份，措辞留给各个类。
 */
namespace atom_text {

	/**
	 * @brief 解析失败的原因。
	 */
	enum class Error {
		None,              // 没有错误
		WrongQuote,        // 引号种类与 T 不匹配（char 用了双引号，或数字/string 用了单引号）
		CharLengthNotOne,  // char 字面量里不是恰好一个字符（''、'ab'）
		NotQuoted,         // 该用引号的类型（char、std::string）却裸写了
		BadEscape,         // 反斜杠后面的转义不合法
		Unterminated,      // 引号没有闭合
		EmptyAtom,         // 该读一个原子，却一个字符都没有
		BadNumber          // 数字解析失败，或没把整个 token 吃完（如把 1.5 给 int）
	};

	/**
	 * @brief 把失败原因翻译成一句英文短语，供调用者拼到自己的异常消息里。
	 * @param err 失败原因。
	 * @return const char* 静态字符串，不需要释放。
	 */
	inline const char* describe(Error err) {
		switch (err) {
		case Error::None:
			return "no error";
		case Error::WrongQuote:
			return "quoted literal of the wrong kind for this element type";
		case Error::CharLengthNotOne:
			return "char literal must hold exactly one character";
		case Error::NotQuoted:
			return "this element type must be written with quotes";
		case Error::BadEscape:
			return "bad escape sequence";
		case Error::Unterminated:
			return "unterminated quoted literal";
		case Error::EmptyAtom:
			return "empty atom";
		case Error::BadNumber:
			return "atom is not a valid value of the element type";
		}
		return "unknown error";
	}

	/**
	 * @brief 跳过空白字符（空格、制表、回车、换行）。
	 * @param cursor 游标引用，返回时指向第一个非空白字符。
	 */
	inline void skip_blank(const char*& cursor) {
		while (*cursor == ' ' || *cursor == '\t' || *cursor == '\n' || *cursor == '\r') {
			cursor++;
		}
	}

	/**
	 * @brief 扫描一个引号字面量，并把转义解开。
	 * @param cursor 游标引用，进入时指向开引号，成功时指向配对的右引号之后。
	 * @param quote 引号字符：'\'' 表示字符字面量，'"' 表示字符串字面量。
	 * @param out 输出参数，写入解开转义后的内容。
	 * @return Error 成功返回 None；否则是 WrongQuote / Unterminated / BadEscape。
	 * @note 失败时 cursor 已经不在可靠位置，调用者应当直接放弃本次解析。
	 */
	inline Error scan_quoted(const char*& cursor, char quote, std::string& out) {
		if (*cursor != quote) {
			return Error::WrongQuote;
		}
		cursor++;
		out.clear();
		while (true) {
			const char c = *cursor;
			if (c == '\0') {
				return Error::Unterminated;
			}
			if (c == quote) {
				cursor++;
				return Error::None;
			}
			if (c == '\\') {
				cursor++;
				switch (*cursor) {
				case '\\':
					out += '\\';
					break;
				case '\'':
					out += '\'';
					break;
				case '"':
					out += '"';
					break;
				case 'n':
					out += '\n';
					break;
				case 't':
					out += '\t';
					break;
				default:
					return Error::BadEscape;
				}
				cursor++;
				continue;
			}
			out += c;
			cursor++;
		}
	}

	/**
	 * @brief 打印一个字符，必要时加转义（给 print 用）。
	 * @param c 要打印的字符。
	 */
	inline void print_escaped_char(char c) {
		switch (c) {
		case '\\':
			std::cout << "\\\\";
			break;
		case '\'':
			std::cout << "\\'";
			break;
		case '"':
			std::cout << "\\\"";
			break;
		case '\n':
			std::cout << "\\n";
			break;
		case '\t':
			std::cout << "\\t";
			break;
		default:
			std::cout << c;
			break;
		}
	}

	// 解析：T 是 std::string 时走这个
	template<typename T>
	Error parse_impl(const char*& cursor, T& out, std::true_type) {
		if (*cursor != '"') {
			return (*cursor == '\'') ? Error::WrongQuote : Error::NotQuoted;
		}
		return scan_quoted(cursor, '"', out);
	}

	// 解析：char 和算术类型走这个
	template<typename T>
	Error parse_impl(const char*& cursor, T& out, std::false_type) {
		if (*cursor == '\'') {
			if (!std::is_same<T, char>::value) {
				return Error::WrongQuote;  // 单引号只给 char
			}
			std::string content;
			const Error err = scan_quoted(cursor, '\'', content);
			if (err != Error::None) {
				return err;
			}
			if (content.size() != 1) {
				return Error::CharLengthNotOne;
			}
			out = content[0];  // T = char 时就是那个字符
			return Error::None;
		}
		if (*cursor == '"') {
			return Error::WrongQuote;  // 双引号只给 std::string
		}
		if (std::is_same<T, char>::value) {
			return Error::NotQuoted;  // char 不允许裸写
		}
		const char* begin = cursor;
		while (*cursor != '\0' && *cursor != '(' && *cursor != ')' && *cursor != ',' && *cursor != '\'' && *cursor != '"' && *cursor != ' ' && *cursor != '\t' && *cursor != '\n' && *cursor != '\r') {
			cursor++;
		}
		if (cursor == begin) {
			return Error::EmptyAtom;
		}
		const std::string token(begin, static_cast<size_t>(cursor - begin));
		std::istringstream iss(token);
		iss >> std::noskipws >> out;
		if (iss.fail()) {
			return Error::BadNumber;
		}
		iss >> std::ws;
		if (!iss.eof()) {
			return Error::BadNumber;
		}
		return Error::None;
	}

	/**
	 * @brief 从游标位置解析一个原子，按 T 选择写法。
	 * @param cursor 游标引用，成功时指向原子之后；失败时位置不可靠。
	 * @param out 输出参数，写入解析结果。
	 * @return Error 成功返回 None，否则是失败原因，可以用 describe() 转成文字。
	 * @note char 必须写 'x'，std::string 必须写 "..."，算术类型必须裸写。
	 */
	template<typename T>
	Error parse(const char*& cursor, T& out) {
		return parse_impl(cursor, out, std::is_same<T, std::string>());
	}

	// 打印：char
	template<typename T>
	void print_impl(const T& value, std::true_type, std::false_type) {
		std::cout << '\'';
		print_escaped_char(static_cast<char>(value));
		std::cout << '\'';
	}

	// 打印：std::string
	template<typename T>
	void print_impl(const T& value, std::false_type, std::true_type) {
		std::cout << '"';
		for (size_t i = 0; i < value.size(); i++) {
			print_escaped_char(value[i]);
		}
		std::cout << '"';
	}

	// 打印：算术类型（裸写）
	template<typename T>
	void print_impl(const T& value, std::false_type, std::false_type) {
		std::cout << value;
	}

	/**
	 * @brief 把一个原子按约定打印出来。
	 * @param value 要打印的原子。
	 * @note char 打印成 'x'，std::string 打印成 "..."，算术类型直接打印；
	 *       里面的特殊字符会转义，所以输出总能被 parse 再读回去。
	 */
	template<typename T>
	void print(const T& value) {
		print_impl(value, std::is_same<T, char>(), std::is_same<T, std::string>());
	}

}  // namespace atom_text
