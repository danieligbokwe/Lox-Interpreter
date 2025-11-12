#pragma once
#include "Token.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <any>
#include <optional>

class Scanner {
public:
    Scanner(const std::string& source) : source(source) {}

    std::vector<Token> scanTokens();

private:
    const std::string source;
    std::vector<Token> tokens;
    size_t start = 0;
    size_t current = 0;
    int line = 1;

    static std::unordered_map<std::string, TokenType> keywords;

    bool isAtEnd() const;
    void scanToken();
    char advance();
    bool match(char expected);
    char peek() const;
    char peekNext() const;

    bool isDigit(char c) const;
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;

    void string();
    void number();
    void identifier();

    void addToken(TokenType type);
    void addToken(TokenType type, std::optional<std::any> literal);  // ✅ Correct version
};
