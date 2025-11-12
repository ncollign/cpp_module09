#ifndef RPN_HPP
#define RPN_HPP

#include <string>
#include <stack>

class RPN {
public:
    RPN();
    RPN(const RPN& other);
    RPN& operator=(const RPN& other);
    ~RPN();

    int eval(const std::string& expr);

private:
    std::stack<int> _st;

    static bool isSpace(char c);
    static bool isDigit(char c);
    static bool isOp(char c);
    static int  applyOp(int a, int b, char op);
};

#endif
