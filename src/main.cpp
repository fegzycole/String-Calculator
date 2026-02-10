#include "calculator.h"

#include <iostream>

int main()
{
    Calculator c;

    c.getUserInput();

    double result = c.calculate();

    std::cout << "The result of your computation is: " << result << '\n';
}