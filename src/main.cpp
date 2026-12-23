#include "environment.hpp"
#include "repl.hpp"

int main() {
	Environment env;
	runRepl(env);
}
