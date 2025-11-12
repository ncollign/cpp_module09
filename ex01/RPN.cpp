#include "RPN.hpp"
#include <stdexcept> // std::runtime_error

RPN::RPN() {}
RPN::RPN(const RPN& o) : _st(o._st) {}
RPN& RPN::operator=(const RPN& o) {
    if (this != &o) _st = o._st;
    return *this;
}
RPN::~RPN() {}

bool RPN::isSpace(char c) {
	return (c == ' ' || c == '\t');
}
bool RPN::isDigit(char c) {
	return (c >= '0' && c <= '9');
}
bool RPN::isOp(char c)    {
	return (c == '+' || c == '-' || c == '*' || c == '/');
}

int RPN::applyOp(int a, int b, char op) {
    switch (op) {
		case '+':
			return (a + b);
		case '-':
			return (a - b);
		case '*':
			return (a * b);
		case '/':
			if (b == 0)
				throw std::runtime_error("Error");
			return (a / b);
		default:
			throw std::runtime_error("Error");
	}
}

int RPN::eval(const std::string& expr) {
	// Réinitialiser la stack si réutilisation de l'instance
    while (!_st.empty())
		_st.pop();

    std::string::size_type i = 0;
    int nums = 0, ops = 0;

    while (i < expr.size()) {
        while (i < expr.size() && isSpace(expr[i]))
			++i;
        if (i >= expr.size())
			break;

        std::string::size_type j = i;
        while (j < expr.size() && !isSpace(expr[j]))
			++j;

        const std::string token = expr.substr(i, j - i);
        i = j;

        if (token.size() != 1)
			throw std::runtime_error("Error");

        const char c = token[0];

        if (isDigit(c)) {
            _st.push(c - '0');
            ++nums;
        } else if (isOp(c)) {
            if (_st.size() < 2) throw std::runtime_error("Error");
            int b = _st.top(); _st.pop();
            int a = _st.top(); _st.pop();
            _st.push(applyOp(a, b, c));
            ++ops;
        } else {
            throw std::runtime_error("Error");
        }
    }

    if (nums != ops + 1)
		throw std::runtime_error("Error");

    if (_st.size() != 1)
		throw std::runtime_error("Error");

    return _st.top();
}
