#include "repl.hpp"

#include <iostream>
#include <iomanip>
#include <string>
#include <cstddef>
#include <optional>

#include "error.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "evaluator.hpp"

static const char* const helpText = R"(Expression calculator

Operators (highest to lowest precedence):
  ( )            grouping and function calls
  ^              power (right associative)
  - +            unary minus / plus
  * / %          multiply, divide, remainder
  + -            add, subtract
  =              assignment (e.g. x = 3 + 4)

Variables:
  ans            result of the last calculation
  pi, e          constants

Functions:
  sqrt(x) abs(x) log(x) floor(x) ceil(x)
  sin(x) cos(x) tan(x)           (radians)
  pow(x, y)
  min(a, b, ...) max(a, b, ...)

Commands:
  vars           list all variables
  help           show this message
  exit           quit

Examples:
  2 + 3 * 4
  radius = 5
  area = pi * radius ^ 2
  max(1, area, 10))";

static void printError(const std::string& input, std::optional<std::size_t> pos, const std::string& message) {
    std::cerr << "Error: " << message << "\n";

    if (!pos) {
        return;
    }

    std::cout << " " << input << "\n";
    std::string pointer(1 + *pos, ' ');
    pointer += '^';
    std::cerr << pointer << "\n";
}

void runRepl(Environment& env) {
    while (true) {
        // Get input
        std::cout << "> ";
        std::string input;
        std::getline(std::cin, input);

        // Meta commands
        if (input.empty()) continue;
        if (input == "exit") break;
        if (input == "vars") {
            for (auto& [key, value] : env.vars()) {
                std::cout << key << " = " << value << "\n";
            }
            continue;
        }
        if (input == "help") {
            std::cout << helpText << std::endl;
            continue;
        }

        try {
            // Tokenize, parse, and evaluate input
            Lexer lexer(input);
            Parser parser(lexer.tokenize());
            Evaluator evaluator(parser.parse(), env);
            double result = evaluator.evaluate();
            env.set("ans", result);
            
            std::cout << std::setprecision(10) << result << std::endl;
        } catch (const CalcError& e) {
            printError(input, e.position(), e.what());
        }
    }
}