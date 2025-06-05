#ifndef FORMAT_HPP
#define FORMAT_HPP

#include <sstream>
#include <iostream>

static void _format(std::ostream &out, std::string_view fmt) {
	out << fmt;
}

template<class First, class... Args>
static void _format(std::ostream &out, std::string_view fmt, First first, Args ...args) {
	auto open = fmt.find_first_of('{');

	out << fmt.substr(0, open);

	if (open != std::string::npos) {
		auto close = fmt.find_first_of('}', open);

		if (close == std::string::npos) {
			throw std::invalid_argument("format: missing '}'");
		}

		out << first;

		_format(out, fmt.substr(close + 1), std::forward<Args>(args)...);		
	}
}


template<class... Args>
std::string format(std::string_view fmt, Args ...args) {
	std::stringstream out;

	_format(out, fmt, std::forward<Args>(args)...);

	return out.str();
}

template<class... Args>
void println(std::string_view fmt, Args ...args) {
	std::cout << format(fmt, std::forward<Args>(args)...) << std::endl;
}

#endif
