#include <string>

#include <stack>

class Calculator
{
private:
    void validate();
    void sanitize();
    int precedence(char op);
    double applyOp(double a, double b, char op);
    void applyTopOperator(std::stack<double> &values, std::stack<char> &ops);

    std::string input;

public:
    void getUserInput();
    double calculate();
    void setInput(const std::string &expr);
};
