#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>

#include "Lox.h"
#include "Scanner.h"
#include "Parser.h"
#include "Expr.h"
#include "Interpreter.h"

// Lox runner — runs files or an interactive REPL
class LoxRunner {
public:
    LoxRunner() : interpreter(std::make_shared<Interpreter>()) {}

    void runFile(const std::string &path) {
        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Could not open file: " << path << "\n";
            return;
        }

        std::string source((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
        run(source);
        if (Lox::hadError) std::exit(65);
    }

    void runPrompt() {
        std::string line;
        for (;;) {
            std::cout << "> ";
            if (!std::getline(std::cin, line)) break;
            run(line);
            Lox::hadError = false;
        }
    }

    void run(const std::string &source) {
        Scanner scanner(source);
        std::vector<Token> tokens = scanner.scanTokens();

        Parser parser(tokens);
        std::vector<std::shared_ptr<Stmt>> statements = parser.parse();

        if (Lox::hadError) return;
        interpreter->interpret(statements);
    }

private:
    std::shared_ptr<Interpreter> interpreter;
};


bool Lox::hadError = false;

// Entry point
int main(int argc, char *argv[]) {
    LoxRunner runner;
    if (argc > 2) {
        std::cerr << "Usage: lox [script]\n";
        return 64;
    } else if (argc == 2) {
        runner.runFile(argv[1]);
    } else {
        runner.runPrompt();
    }
    return 0;
}