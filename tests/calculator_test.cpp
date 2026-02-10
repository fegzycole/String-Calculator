#include <gtest/gtest.h>
#include "calculator.h"

TEST(CalculatorTest, BasicArithmetic)
{
    Calculator c;

    c.setInput("2+3");
    EXPECT_DOUBLE_EQ(c.calculate(), 5);

    c.setInput("10-4");
    EXPECT_DOUBLE_EQ(c.calculate(), 6);

    c.setInput("6*7");
    EXPECT_DOUBLE_EQ(c.calculate(), 42);

    c.setInput("8/2");
    EXPECT_DOUBLE_EQ(c.calculate(), 4);
}

TEST(CalculatorTest, OperatorPrecedence)
{
    Calculator c;

    c.setInput("2+3*4");
    EXPECT_DOUBLE_EQ(c.calculate(), 14);

    c.setInput("10-6/3");
    EXPECT_DOUBLE_EQ(c.calculate(), 8);

    c.setInput("8/2*4");
    EXPECT_DOUBLE_EQ(c.calculate(), 16);
}

TEST(CalculatorTest, Parentheses)
{
    Calculator c;

    c.setInput("(2+3)*4");
    EXPECT_DOUBLE_EQ(c.calculate(), 20);

    c.setInput("((1+2)*3)");
    EXPECT_DOUBLE_EQ(c.calculate(), 9);

    c.setInput("2*(3+(4*5))");
    EXPECT_DOUBLE_EQ(c.calculate(), 46);
}

TEST(CalculatorTest, UnaryMinus)
{
    Calculator c;

    c.setInput("-5");
    EXPECT_DOUBLE_EQ(c.calculate(), -5);

    c.setInput("2*-3");
    EXPECT_DOUBLE_EQ(c.calculate(), -6);

    c.setInput("(-3+2)");
    EXPECT_DOUBLE_EQ(c.calculate(), -1);
}

TEST(CalculatorTest, Sanitization)
{
    Calculator c;

    c.setInput(" 2 ( 3 + 4 ) ");
    EXPECT_DOUBLE_EQ(c.calculate(), 14);

    c.setInput("3(4+5)");
    EXPECT_DOUBLE_EQ(c.calculate(), 27);
}

TEST(CalculatorTest, InvalidCharacter)
{
    Calculator c;
    c.setInput("2 + a");

    EXPECT_THROW(c.calculate(), std::runtime_error);
}

TEST(CalculatorTest, InvalidNumberFormat)
{
    Calculator c;

    c.setInput("1.2.3");
    EXPECT_THROW(c.calculate(), std::runtime_error);
}

TEST(CalculatorTest, ParenthesesErrors)
{
    Calculator c;

    c.setInput("(2+3");
    EXPECT_THROW(c.calculate(), std::runtime_error);

    c.setInput("2+3)");
    EXPECT_THROW(c.calculate(), std::runtime_error);

    c.setInput("()");
    EXPECT_THROW(c.calculate(), std::runtime_error);
}

TEST(CalculatorTest, MalformedExpression)
{
    Calculator c;

    c.setInput("+2");
    EXPECT_THROW(c.calculate(), std::runtime_error);

    c.setInput("2++3");
    EXPECT_THROW(c.calculate(), std::runtime_error);

    c.setInput("*3");
    EXPECT_THROW(c.calculate(), std::runtime_error);
}

TEST(CalculatorTest, DivisionByZero)
{
    Calculator c;
    c.setInput("10/0");

    EXPECT_THROW(c.calculate(), std::runtime_error);
}