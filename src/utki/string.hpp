/*
The MIT License (MIT)

utki - Utility Kit for C++.

Copyright (c) 2015-2026 Ivan Gagis <igagis@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

/* ================ LICENSE END ================ */

#pragma once

#include <array>
#include <charconv>
#include <locale>
#include <string>
#include <vector>

#include "config.hpp"
#include "span.hpp"
#include "utility.hpp"
#include "views.hpp"

namespace utki {

/**
 * @brief Format string.
 * @param format - printf-like string format.
 * @return formatted string.
 */
#if CFG_COMPILER != CFG_COMPILER_MSVC
__attribute__((format(printf, 1, 2)))
#endif
std::string
make_string(const char* format, ...);

/**
 * @brief Format string.
 * va_list version of make_string().
 * @param format - printf-like string format.
 * @param args - va_list of string arguments.
 * @return formatted string.
 */
std::string make_string_va_list(const char* format, va_list args);

/**
 * @brief Make string out of char buffer.
 * @param buf - char buffer to make the string from.
 * @return string representing the contents of the char buffer.
 */
inline std::string make_string(utki::span<const char> buf)
{
	return std::string{buf.data(), buf.size()};
}

/**
 * @brief Make string_view out of char buffer.
 * @param buf - char buffer to make the string_view from.
 * @return string_view pointing to the contents of the char buffer.
 */
inline std::string_view make_string_view(utki::span<const char> buf)
{
	return std::string_view{buf.data(), buf.size()};
}

/**
 * @brief Make string_view out of char buffer.
 * @param buf - char buffer to make the string_view from.
 * @return string_view pointing to the contents of the char buffer.
 */
inline std::string_view make_string_view(utki::span<const uint8_t> buf)
{
	// NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
	return std::string_view{reinterpret_cast<const char*>(buf.data()), buf.size()};
}

/**
 * @brief Make string out of uint8_t buffer.
 * @param buf - uint8_t buffer to make the string from.
 * @return string representing the contents of the uint8_t buffer.
 */
inline std::string make_string(utki::span<const uint8_t> buf)
{
	return std::string(utki::make_string_view(buf));
}

/**
 * @brief Make string out of char buffer.
 * @param buf - char buffer to make the string from.
 * @return string representing the contents of the char buffer.
 */
template <size_t array_size>
inline std::string make_string(const std::array<char, array_size>& buf)
{
	return utki::make_string(utki::make_span(buf));
}

/**
 * @brief Make string out of uint8_t buffer.
 * @param buf - uint8_t buffer to make the string from.
 * @return string representing the contents of the uint8_t buffer.
 */
template <size_t array_size>
inline std::string make_string(const std::array<uint8_t, array_size>& buf)
{
	return utki::make_string(utki::make_span(buf));
}

/**
 * @brief Make string out of char buffer.
 * @param buf - char buffer to make the string from.
 * @return string representing the contents of the char buffer.
 */
inline std::string make_string(const std::vector<char>& buf)
{
	return utki::make_string(utki::make_span(buf));
}

/**
 * @brief Make string out of uint8_t buffer.
 * @param buf - uint8_t buffer to make the string from.
 * @return string representing the contents of the uint8_t buffer.
 */
inline std::string make_string(const std::vector<uint8_t>& buf)
{
	return utki::make_string(utki::make_span(buf));
}

/**
 * @brief Split string view using given delimiter.
 * @param str - string view to split.
 * @param delimiter - delimiter character to use as a splitter.
 * @return vector of splitted strings.
 */
template <typename element_type>
std::vector<std::basic_string<element_type>> split(
	std::basic_string_view<element_type> str, //
	element_type delimiter
)
{
	std::vector<std::basic_string<element_type>> ret;
	size_t pos = 0;

	for (;;) {
		auto dpos = str.find(delimiter, pos);

		if (dpos == std::string::npos) {
			ret.emplace_back(str.substr(
				pos, //
				str.size() - pos
			));
			break;
		}

		ret.emplace_back(str.substr(
			pos, //
			dpos - pos
		));

		pos = dpos + 1;
	}

	return ret;
}

/**
 * @brief Split string using given delimiter.
 * @param str - string to split.
 * @param delimiter - delimiter character to use as a splitter.
 * @return vector of splitted strings.
 */
template <typename char_type>
std::vector<std::basic_string<char_type>> split(
	const std::basic_string<char_type>& str, //
	char_type delimiter
)
{
	return split(
		std::basic_string_view<char_type>(str), //
		delimiter
	);
}

/**
 * @brief Split string using given delimiter.
 * @param str - string to split.
 * @param delimiter - delimiter character to use as a splitter.
 * @return vector of splitted strings.
 */
template <typename element_type>
std::vector<std::basic_string<element_type>> split(const element_type* str, element_type delimiter)
{
	return split(
		std::basic_string_view<element_type>(str), //
		delimiter
	);
}

/**
 * @brief Split string to separate words.
 * Delimiter for splitting is any sequence of whitespaces.
 * Whitespace includes space, tab, new line characters.
 * @param str - string to split to words.
 * @return vector of words.
 */
std::vector<std::string> split(std::string_view str);

/**
 * @brief Join strings with delimeter.
 * @tparam strings_collection_type - string collection type, can be e.g. std::vector<std::string> or
 *         std::array<std::string_view, 3>.
 * @param strings - collection of strings to join.
 * @param delimeter - delimeter to join with.
 * @return joined string.
 */
template <typename strings_collection_type>
std::basic_string<typename strings_collection_type::value_type::value_type> join(
	const strings_collection_type& strings, //
	typename strings_collection_type::value_type::value_type delimeter
)
{
	if (strings.empty()) {
		return {};
	}

	std::basic_stringstream<typename strings_collection_type::value_type::value_type> ss;
	ss << strings.front();

	for (const auto& s : utki::skip_front<1>(strings)) {
		ss << delimeter << s;
	}

	return ss.str();
}

/**
 * @brief Concatenate strings.
 * Concatenates values which can be streamed to an std::ostream using operator<<().
 * @tparam streamable_type - parameter pack of types of values to concatenate.
 * @param s - parameter pack of values to concatenate.
 * @return std::string of concatenated values.
 */
template <typename... streamable_type>
std::string cat(const streamable_type&... s)
{
	std::stringstream ss;

	// NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-array-to-pointer-decay, "false positive")
	[[maybe_unused]] auto& stream = (ss << ... << s);

	return ss.str();
}

/**
 * @brief Word wrap string.
 * @param str - string to word wrap.
 * @param width - maximum number of characters per line.
 * @return list of word wrapped lines.
 */
std::vector<std::string> word_wrap(
	std::string_view str, //
	unsigned width
);

/**
 * @brief Base (radix) for integer number conversion.
 */
enum class integer_base {
	// WARNING: add new items to the bottom of the enum to preserve existing item's values
	/**
	 * @brief Binary base (2).
	 */
	bin,
	/**
	 * @brief Octal base (8).
	 */
	oct,
	/**
	 * @brief Decimal base (10).
	 */
	dec,
	/**
	 * @brief Hexadecimal base (16).
	 */
	hex
};

/**
 * @brief Get the numeric base value for a given integer conversion base.
 * @param conversion_base - the integer conversion base.
 * @return the numeric base value (2, 8, 10 or 16).
 */
inline constexpr int to_int(integer_base conversion_base)
{
	const int bin_base = 2;
	const int oct_base = 8;
	const int dec_base = 10;
	const int hex_base = 16;

	switch (conversion_base) {
		case integer_base::bin:
			return bin_base;
		case integer_base::oct:
			return oct_base;
		default:
			[[fallthrough]];
		case integer_base::dec:
			return dec_base;
		case integer_base::hex:
			return hex_base;
	}
}

/**
 * @brief Format for from_chars().
 * This is to be removed when std::chars_format is widely supported by compilers.
 */
enum class chars_format {
	scientific,
	fixed,
	hex,
	general
};

/**
 * @brief Convert chars to float.
 * This is to be removed when std::from_chars(float/double/long double) is widely supported by compilers.
 * @param first - chars start.
 * @param last - chars end.
 * @param value - the output value.
 * @param fmt - conversion format.
 * @return covnersion result.
 */
std::from_chars_result from_chars( //
	const char* first,
	const char* last,
	float& value,
	chars_format fmt = chars_format::general
) noexcept;

/**
 * @brief Convert chars to double.
 * This is to be removed when std::from_chars(double) is widely supported by compilers.
 * @param first - chars start.
 * @param last - chars end.
 * @param value - the output value.
 * @param fmt - conversion format.
 * @return covnersion result.
 */
std::from_chars_result from_chars( //
	const char* first,
	const char* last,
	double& value,
	chars_format fmt = chars_format::general
) noexcept;

/**
 * @brief Convert chars to long double.
 * This is to be removed when std::from_chars(double) is widely supported by compilers.
 * @param first - chars start.
 * @param last - chars end.
 * @param value - the output value.
 * @param fmt - conversion format.
 * @return covnersion result.
 */
std::from_chars_result from_chars( //
	const char* first,
	const char* last,
	long double& value,
	chars_format fmt = chars_format::general
) noexcept;

/**
 * @brief String parsing helper.
 * This helper class iterates through string characters as it was a stream of characters and
 * allows interpreting parts of the stream.
 */
class string_parser
{
	std::string_view view;

	void throw_if_empty() const;

public:
	/**
	 * @brief Check if given character is a space-character.
	 * Space characters are ' ', '\n', '\t', '\r', '\v', '\f'.
	 * This function is locale-independent, unlike std::isspace().
	 * @return true if given character is a space character.
	 * @return flase otherwise.
	 */
	static bool is_space(char c);

	/**
	 * @brief Construct string_parser for a given string_view.
	 * @param view - string_view to parse.
	 */
	string_parser(std::string_view view) :
		view(view)
	{}

	/**
	 * @brief Get current string_view.
	 * Current string_view is the view of characters remained unparsed.
	 * @return string_view left unparsed.
	 */
	std::string_view get_view() const noexcept
	{
		return this->view;
	}

	/**
	 * @brief Skip whitespaces.
	 * Skip characters until non-whitespace charater is encountered.
	 * The whitepsace character is checked by is_space() function.
	 */
	void skip_whitespaces();

	/**
	 * @brief Skip whitespaces and comma.
	 * Skip characters until non-whitespace and non-comma (',') charater is encountered.
	 * The whitepsace character is checked by is_space() function.
	 */
	void skip_whitespaces_and_comma();

	/**
	 * @brief Skip until given character, including the character itself.
	 * Skip characters until given character is encountered, then skip on more character.
	 * @param c - character to skip until.
	 */
	void skip_inclusive_until(char c);

	/**
	 * @brief Skip until one of given chars inclusively.
	 * Skip characters until one of the given characters is encountered, then skip on more character.
	 * @param c - chars to skip until any of.
	 * @return the char which stopped the skipping. '\0' in case end of the string reached.
	 */
	char skip_inclusive_until_one_of(utki::span<const char> c);

	/**
	 * @brief Skip until one of given chars.
	 * Skip characters until one of the given characters is encountered.
	 * The character which stopped the skipping is not consumed, i.e. the parser remains pointing to it.
	 * @param c - chars to skip until any of.
	 * @return the char which stopped the skipping. '\0' in case end of the string reached.
	 */
	char skip_until_one_of(utki::span<const char> c);

	/**
	 * @brief Skip until decimal digit.
	 * Convenience method equivalent to skip_until_one_of("0123456789").
	 * The decimal digit which stopped the skipping is not consumed, i.e. the parser remains pointing to it.
	 * @return the decimal digit which stopped the skipping. '\0' in case end of the string reached.
	 */
	char skip_until_digit();

	/**
	 * @brief Skip expected character.
	 * Skip one character if it is same as the given character, or throw an exception otherwise.
	 * @param c - expected character to skip.
	 * @throw std::invalid_argument - in case the skipped character is not as expected.
	 */
	void skip_char(char c);

	/**
	 * @brief Skip one character.
	 * Skip one character regardless of its value.
	 * @throw std::invalid_argument - in case the string is empty.
	 */
	void skip_char()
	{
		this->read_char();
	}

	/**
	 * @brief Read word.
	 * Read characters until whitespace is encountered.
	 * The parser remains pointing to the whitespace character which has ended the word.
	 * @return read characters as a string.
	 */
	std::string_view read_word();

	/**
	 * @brief Read word terminated by the given character.
	 * Read character until whitespace or given character is encountered.
	 * The parser remains pointing to the character which has ended the word.
	 * @return read characters as a string.
	 */
	std::string_view read_word_until(char c);

	/**
	 * @brief Read number.
	 * Read characters representing a number.
	 * Skip leading whitespaces before reading the number.
	 * The parser remains pointing to the character which stopped parsing the number.
	 * @tparam number_type - type of the number to read. Can be one of C++ integral or floating point types.
	 * @return read number.
	 * @throw std::invalid_argument - in case the input does not start with a number.
	 * @throw std::out_of_range - in case the number does not fit into number_type (integral types only).
	 */
	// skips leading whitespaces
	template <class number_type>
	number_type read_number()
	{
		this->skip_whitespaces();

		number_type value = 0;

		std::from_chars_result res{};

		if constexpr (std::is_floating_point_v<number_type>) {
			// TODO: use std::from_chars() when float/double/long double versions of it are well supported by compilers
			res = utki::from_chars(
				// NOLINTNEXTLINE(bugprone-suspicious-stringview-data-usage, "the range end pointer is passed separately, data is not used as a C-string")
				this->view.data(), //
				utki::end_pointer(this->view),
				value
			);
		} else {
			int base = to_int(integer_base::dec);

			if constexpr (std::is_unsigned_v<number_type>) {
				// detect base
				if (this->peek_char() == '0') {
					this->read_char();
					if (this->empty()) {
						return number_type(0);
					}
					char c = this->peek_char();
					switch (c) {
						case 'x':
							if (this->size() < 2) {
								return number_type(0);
							}
							c = this->peek_char(1);
							if (('0' <= c && c <= '9') || ('a' <= c && c <= 'f') || ('A' <= c && c <= 'F')) {
								base = to_int(integer_base::hex);
								this->read_char();
							} else {
								return number_type(0);
							}
							break;
						case 'b':
							if (this->size() < 2) {
								return number_type(0);
							}
							c = this->peek_char(1);
							if (c == '0' || c == '1') {
								base = to_int(integer_base::bin);
								this->read_char();
							} else {
								return number_type(0);
							}
							break;
						default:
							if ('0' <= c && c <= '7') {
								base = to_int(integer_base::oct);
							} else if (c < '0' || '9' < c) {
								return number_type(0);
							}
							break;
					}
				}
			}

			res = std::from_chars(
				// NOLINTNEXTLINE(bugprone-suspicious-stringview-data-usage, "the range end pointer is passed separately, data is not used as a C-string")
				this->view.data(), //
				utki::end_pointer(this->view),
				value,
				base
			);
		}

		if (res.ec == std::errc::invalid_argument) {
			throw std::invalid_argument("string_parser::read_integer(): input string does not start with a number");
		}

		utki::assert(res.ptr > this->view.data(), SL);

		size_t parsed_length = res.ptr - this->view.data();

		this->view = this->view.substr(parsed_length);

		if (res.ec == std::errc::result_out_of_range) {
			if constexpr (std::is_floating_point_v<number_type>) {
				// Currently, std::from_chars(float|double) returns std::errc::result_out_of_range also
				// for cases of very small numbers below the floating type precision.
				// In my opinion, too small numbers are not out of floating point type range.
				// At the moment, there is no compiler-independent way to tell if it was due to too big or too small number.
				// See https://github.com/fastfloat/fast_float/issues/261 for discussion.
				// So, we just return 0 for both cases.
				return {0};
			} else {
				// For integral types, result_out_of_range means the number does not fit
				// into number_type, so we throw to make the error explicit
				// instead of silently returning 0.
				throw std::out_of_range("string_parser::read_number(): number does not fit into the target type");
			}
		}

		if (res.ec != std::errc()) {
			throw std::runtime_error("string_parser::read_integer(): unknown error");
		}

		return value;
	}

	/**
	 * @brief Read character at current parser position.
	 * The parser position is advanced one character further.
	 * @return Character at current parser position.
	 * @throw std::invalid_argument in case end of string is reached.
	 */
	char read_char();

	/**
	 * @brief Get current character without advancing parser position.
	 * @return Character at the current parser position.
	 * @throw std::invalid_argument in case end of string is reached.
	 */
	char peek_char() const;

	/**
	 * @brief Peek n-th character.
	 * This method doesn't move the parser position.
	 * @param n - position of the character to peek.
	 * @return Character at n-th position from the current parser's position.
	 * @throw std::invalid_argument in case requested character is beyond the string's boundary.
	 */
	char peek_char(size_t n) const;

	/**
	 * @brief Read N characters.
	 * @param n - number of characters to read.
	 * @return Read characters. It can be less than requested in case string has ended before
	 *         reading requested number of characters.
	 */
	std::string_view read_chars(size_t n);

	/**
	 * @brief Read until specified character.
	 * Read until specified character, not including the character,
	 * or till the end of the string, whichever is encountered first.
	 * @param c - character to read until.
	 * @return Read characters.
	 */
	std::string_view read_chars_until(char c);

	/**
	 * @brief Check if parser has reached end of string.
	 * @return true in case end of string is reached.
	 * @return false otherwise.
	 */
	bool empty() const noexcept
	{
		return this->view.empty();
	}

	/**
	 * @brief Number of characters left to parse.
	 * @return Number of characters left to parse.
	 */
	size_t size() const noexcept
	{
		return this->view.size();
	}
};

/**
 * @brief Locale-independent version of std::to_string().
 * @param value - Number value to convert to string.
 * @param conversion_base - Integer base to use for the conversion.
 * @return String representing the converted integer value.
 */
template <typename number_type>
std::string to_string(
	number_type value, //
	integer_base conversion_base = integer_base::dec
)
{
	// 128 chars is large enough to hold any built-in integral or floating point type
	constexpr size_t buf_size = 128;
	// NOLINTNEXTLINE(cppcoreguidelines-pro-type-member-init, cppcoreguidelines-pro-type-vararg)
	std::array<char, buf_size> buf;
	auto begin = buf.begin();

	if constexpr (std::is_unsigned_v<number_type>) {
		switch (conversion_base) {
			case integer_base::bin:
				buf[0] = '0';
				buf[1] = 'b';
				begin = std::next(begin, 2);
				break;
			case integer_base::oct:
				buf[0] = '0';
				begin = std::next(begin);
				break;
			case integer_base::hex:
				buf[0] = '0';
				buf[1] = 'x';
				begin = std::next(begin, 2);
				break;
			default:
				break;
		}
	}

	auto res = [&]() {
		if constexpr (std::is_floating_point_v<number_type>) {
			// The floating point overload of std::to_chars() does not take a conversion base.
			return std::to_chars(
				&*begin, //
				utki::end_pointer(buf),
				value
			);
		} else {
			return std::to_chars(
				&*begin, //
				utki::end_pointer(buf),
				value,
				to_int(conversion_base)
			);
		}
	}();

	if (res.ec != std::errc()) {
		// std::to_chars() returned error
		return {};
	}

	utki::assert(res.ptr <= utki::end_pointer(buf), SL);

	return std::string(
		buf.data(), //
		res.ptr - buf.data()
	);
}

/**
 * @brief Trim whitespaces from front of the string.
 * @tparam element_type - string element type.
 * @param s - string view to trim whitespaces from.
 * @return string view with trimmed front whitespaces.
 */
template <typename element_type>
std::basic_string_view<element_type> trim_front(std::basic_string_view<element_type> s)
{
	return s.substr( //
		std::distance( //
			s.begin(),
			std::find_if( //
				s.begin(),
				s.end(),
				[](auto c) {
					return !std::isspace(c, std::locale::classic());
				}
			)
		)
	);
}

/**
 * @brief Trim whitespaces from front of the string.
 * @param s - string to trim whitespaces from.
 * @return string view with trimmed front whitespaces.
 */
inline std::string_view trim_front(const char* s)
{
	return trim_front(make_string_view(utki::make_span(s)));
}

/**
 * @brief Trim whitespaces from front of the string.
 * @param s - string to trim whitespaces from.
 * @return string view with trimmed front whitespaces.
 */
template <typename element_type>
std::basic_string_view<element_type> trim_front(const std::basic_string<element_type>& s)
{
	return trim_front(std::basic_string_view<element_type>(s));
}

/**
 * @brief Trim whitespaces from back of the string.
 * @tparam element_type - string element type.
 * @param s - string view to trim whitespaces from.
 * @return string view with trimmed back whitespaces.
 */
template <typename element_type>
std::basic_string_view<element_type> trim_back(std::basic_string_view<element_type> s)
{
	return s.substr( //
		0,
		std::distance( //
			s.begin(),
			std::find_if( //
				s.rbegin(),
				s.rend(),
				[](auto c) {
					return !std::isspace(c, std::locale::classic());
				}
			).base()
		)
	);
}

/**
 * @brief Trim whitespaces from back of the string.
 * @param s - string view to trim whitespaces from.
 * @return string view with trimmed back whitespaces.
 */
inline std::string_view trim_back(const char* s)
{
	return trim_back(make_string_view(utki::make_span(s)));
}

/**
 * @brief Trim whitespaces from back of the string.
 * @param s - string view to trim whitespaces from.
 * @return string view with trimmed back whitespaces.
 */
template <typename element_type>
std::basic_string_view<element_type> trim_back(const std::basic_string<element_type>& s)
{
	return trim_back(std::basic_string_view<element_type>(s));
}

/**
 * @brief Trim whitespaces from the string.
 * @tparam element_type - string element type.
 * @param s - string view to trim whitespaces from.
 * @return string view with trimmed front and back whitespaces.
 */
template <typename element_type>
std::basic_string_view<element_type> trim(std::basic_string_view<element_type> s)
{
	return trim_front(trim_back(s));
}

/**
 * @brief Trim whitespaces from the string.
 * @tparam element_type - string element type.
 * @return string view with trimmed front and back whitespaces.
 */
inline std::string_view trim(const char* s)
{
	return trim(make_string_view(utki::make_span(s)));
}

/**
 * @brief Trim whitespaces from the string.
 * @tparam element_type - string element type.
 * @return string view with trimmed front and back whitespaces.
 */
template <typename element_type>
std::basic_string_view<element_type> trim(const std::basic_string<element_type>& s)
{
	return trim(std::basic_string_view<element_type>(s));
}

/**
 * @brief Make indentation string.
 * Make a string to use as indentation prefix for text.
 *
 * @param depth - indentation depth.
 * @param size - indentation step size in spaces. Zero value means to use tab character as indentation step.
 * @return Indentation string.
 */
std::string make_indentation(unsigned depth, unsigned size = 0);

/**
 * @brief Check if string starts with given substring.
 * Replacement for std::string_view::starts_with() from C++20.
 * @param str - string to check.
 * @param prefix - prefix to check for.
 * @return true if string str starts with given prefix.
 * @return false otherwise.
 */
inline bool starts_with(std::string_view str, std::string_view prefix)
{
#if CFG_CPP >= 20
	return str.starts_with(prefix);
#else
	return str.find(prefix) == 0;
#endif
}

/**
 * @brief Check if string ends with given substring.
 * Replacement for std::string_view::ends_with() from C++20.
 * @param str - string to check.
 * @param suffix - suffix to check for.
 * @return true if string ends with given suffix.
 * @return false otherwise.
 */
inline bool ends_with(std::string_view str, std::string_view suffix)
{
#if CFG_CPP >= 20
	return str.ends_with(suffix);
#else
	if (suffix.empty()) {
		return true;
	}
	if (suffix.size() > str.size()) {
		return false;
	}
	return str.find(suffix) == (str.size() - suffix.size());
#endif
}

} // namespace utki
