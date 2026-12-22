#include <iostream>

#include "lexer.hpp"

int main(int argc, char* argv[]) {
	try {
		std::string input = "radius = 7.9";
		Lexer lexer(input);
		for (const auto& token : lexer.tokenize()) {
			std::cout << static_cast<int>(token.type) << " : " << token.text << " : " << token.value << "\n";
		}
	}
	catch (const CalcError& e) {
		std::cerr << e.what() << std::endl;
	}
}
