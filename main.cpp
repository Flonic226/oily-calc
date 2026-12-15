#include <iostream>
#include <iomanip>
#include <math.h>
#include <string>
#define exprtk_disable_superscalar_unroll
#define exprtk_disable_rtl_io
#define exprtk_disable_rtl_io_file
#define exprtk_disable_string_capabilities
#define exprtk_disable_comments
#define exprtk_disable_break_continue
#define exprtk_disable_sc_andor
#define exprtk_disable_return_statement
#define exprtk_disable_rtl_vecops
#define exprtk_disable_caseinsensitivity
#include "exprtk.hpp"

int main() {
    int steps;
    double size, x, y;
    std::string equation;

    std::cout << "Input step count: ";
    std::cin >> steps;

    std::cout << "Step count is " << steps << ". Input step size: ";
    std::cin >> size;

    std::cout << "Step size is " << size << ". Input derivative equation (eg. (2 + x) * y^2): ";
    std::getline(std::cin >> std::ws, equation);

    std::cout << "Derivative equation is " << equation << ". Input initial x value: ";
    std::cin >> x;

    std::cout << "x is starting at " << x << ". Input initial y value: ";
    std::cin >> y;

    std::cout << "Starting conditions are f(" << x << ") = " << y << ".";

    exprtk::symbol_table<double> symbol_table;
    symbol_table.add_variable("x", x);
    symbol_table.add_variable("y", y);
    symbol_table.add_constants();

    exprtk::expression<double> expression;
    expression.register_symbol_table(symbol_table);

    exprtk::parser<double> parser;
    if (!parser.compile(equation, expression)) {
        std::cout << "\nInvalid math syntax!";
        return 1;
    }

    //std::cout << std::fixed << std::setprecision(6);
    std::cout << "\nStep 0 | x = " << x << " | y = " << y << "\n";

    for (int i = 1; i <=steps; ++i) {
        double dydx = expression.value();

        y = y + (size * dydx);

        x = x + size;

        std::cout << "Step " << i << " | x = " << x << " | y = " << y << "\n";
    }

    return 0;
}