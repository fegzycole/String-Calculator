#include "calculator.h"

#include <cctype>

#include <string_view>

#include <algorithm>

#include <iostream>

#include <vector>

#include <string>

#include <stack>

enum class Token
{
    NONE,
    NUMBER,
    OPERATOR,
    LPAREN,
    RPAREN
};

void Calculator::setInput(const std::string &expr)
{
    input = expr;
}

void Calculator::validate()
{
    const std::string_view allowedChars = "0123456789+-*/().";

    Token prev = Token::NONE;

    int parens = 0;
    bool seenDot = false;

    for (size_t i = 0; i < input.size(); i++)
    {
        char c = input[i];

        if (allowedChars.find(c) == std::string_view::npos)
        {
            throw std::runtime_error(std::string("Invalid character: ") + c);
        }

        if (std::isdigit(c))
        {
            prev = Token::NUMBER;

            continue;
        }

        if (c == '.')
        {
            if (seenDot)
            {
                throw std::runtime_error("Invalid number format");
            }

            if (prev != Token::NUMBER && prev != Token::NONE && prev != Token::OPERATOR)
            {
                throw std::runtime_error("Malformed number");
            }

            seenDot = true;

            continue;
        }

        seenDot = false;

        if (c == '(')
        {
            if (prev == Token::NUMBER || prev == Token::RPAREN)
            {
                throw std::runtime_error("Missing operator before '('");
            }

            parens++;

            prev = Token::LPAREN;

            continue;
        }

        if (c == ')')
        {
            if (prev == Token::OPERATOR || prev == Token::LPAREN)
            {
                throw std::runtime_error("Empty parenthesis");
            }

            parens--;

            if (parens < 0)
            {
                throw std::runtime_error("Mismatched parenthesis");
            }

            prev = Token::RPAREN;

            continue;
        }

        if (c == '+' || c == '-' || c == '*' || c == '/')
        {
            if (c == '-' && (prev == Token::NONE || prev == Token::OPERATOR || prev == Token::LPAREN))
            {
                prev = Token::OPERATOR;

                continue;
            }

            if (prev != Token::NUMBER && prev != Token::RPAREN)
            {
                throw std::runtime_error("Malformed expression");
            }

            prev = Token::OPERATOR;

            continue;
        }
    }

    if (parens != 0)
    {
        throw std::runtime_error("Mismatched parenthesis");
    }
}

void Calculator::sanitize()
{
    input.erase(
        std::remove_if(input.begin(), input.end(), ::isspace),
        input.end());

    std::string normalized;

    for (size_t i = 0; i < input.size(); ++i)
    {
        normalized += input[i];

        if (i + 1 < input.size() && ((std::isdigit(input[i]) || input[i] == ')') && input[i + 1] == '('))
        {
            normalized += '*';
        }
    }

    input = normalized;
}

void Calculator::getUserInput()
{
    std::cout << "Please enter your input:" << std::endl;
    std::getline(std::cin, input);
}

int Calculator::precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;

    return 0;
}

double Calculator::applyOp(double a, double b, char op)
{
    switch (op)
    {
    case '+':
        return a + b;
    case '-':
        return a - b;
    case '*':
        return a * b;
    case '/':
        if (b == 0)
            throw std::runtime_error("Division by zero");
        return a / b;
    }

    throw std::runtime_error("Unknown operator");
}

void Calculator::applyTopOperator(std::stack<double> &values, std::stack<char> &ops)
{
    double b = values.top();
    values.pop();

    double a = values.top();
    values.pop();

    char op = ops.top();
    ops.pop();

    values.push(applyOp(a, b, op));
}

double Calculator::calculate()
{
    sanitize();
    validate();

    std::stack<double> values;
    std::stack<char> ops;

    Token prev = Token::NONE;

    for (size_t i = 0; i < input.size(); i++)
    {
        char c = input[i];

        if (std::isdigit(c) || c == '.')
        {
            size_t j = i;

            while (j < input.size() && (std::isdigit(input[j]) || input[j] == '.'))
            {
                j++;
            }

            values.push(std::stod(input.substr(i, j - i)));

            i = j - 1;

            prev = Token::NUMBER;
        }
        else if (c == '(')
        {
            ops.push(c);

            prev = Token::LPAREN;
        }
        else if (c == ')')
        {
            while (ops.top() != '(')
            {
                applyTopOperator(values, ops);
            }

            ops.pop();

            prev = Token::RPAREN;
        }
        else
        {
            if (c == '-' && (prev == Token::NONE || prev == Token::OPERATOR || prev == Token::LPAREN))
            {
                values.push(0);

                ops.push('-');

                prev = Token::OPERATOR;

                continue;
            }

            while (!ops.empty() && precedence(ops.top()) >= precedence(c))
            {
                applyTopOperator(values, ops);
            }

            ops.push(c);

            prev = Token::OPERATOR;
        }
    }

    while (!ops.empty())
    {
        applyTopOperator(values, ops);
    }

    return values.top();
}