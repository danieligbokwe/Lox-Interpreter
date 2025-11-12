#pragma once
#include <string>
#include <iostream>
#include "Token.h"

class Lox {
public:
    static bool hadError;

    static void error(int line, const std::string& message) {
        report(line, "", message);
    }

    static void error(const Token& token, const std::string& message) {
        if (token.type == TokenType::END_OF_FILE)
            report(token.line, " at end", message);
        else
            report(token.line, " at '" + token.lexeme + "'", message);
    }

private:
    static void report(int line, const std::string& where, const std::string& message) {
        std::cerr << "[line " << line << "] Error" << where << ": " << message << "\n";
        hadError = true;
    }
};
