#include "repl.hpp"

#include <iostream>
#include <string>

#include "error.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "evaluator.hpp"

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
                std::cout << "helping" << std::endl;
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