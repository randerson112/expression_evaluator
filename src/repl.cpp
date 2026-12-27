#include "repl.hpp"

#include <iostream>
#include <string>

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

void runRepl(Environment& env) {
    while (true) {
        try {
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

            // Tokenize input
            Lexer lexer(input);
            Parser parser(lexer.tokenize());
            Evaluator evaluator(parser.parse(), env);
            double result = evaluator.evaluate();
            env.set("ans", result);
            
            std::cout << result << std::endl;
        } catch (const CalcError& e) {
            std::cout << e.what() << std::endl;
        }
    }
}