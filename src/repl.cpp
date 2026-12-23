#include "repl.hpp"

#include <iostream>
#include <string>

#include "error.hpp"
#include "lexer.hpp"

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
            for (auto& token : lexer.tokenize()) {
                std::cout << static_cast<int>(token.type) << ", " << token.text << ", " << token.position << "\n";
            }
        } catch (const CalcError& e) {
            std::cout << e.what() << std::endl;
        }
    }
}