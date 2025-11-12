#include "Scanner.h"
#include "Lox.h"
#include <cctype>
#include <cstdlib>

std::unordered_map<std::string, TokenType> Scanner::keywords = {
    {"and", TokenType::AND}, {"class", TokenType::CLASS},
    {"else", TokenType::ELSE}, {"false", TokenType::FALSE},
    {"for", TokenType::FOR}, {"fun", TokenType::FUN},
    {"if", TokenType::IF}, {"nil", TokenType::NIL},
    {"or", TokenType::OR}, {"print", TokenType::PRINT},
    {"return", TokenType::RETURN}, {"super", TokenType::SUPER},
    {"this", TokenType::THIS}, {"true", TokenType::TRUE},
    {"var", TokenType::VAR}, {"while", TokenType::WHILE}
};

std::vector<Token> Scanner::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }
    tokens.emplace_back(TokenType::END_OF_FILE, "", std::nullopt, line);
    return tokens;
}

bool Scanner::isAtEnd() const {
    return current >= source.length();
}

void Scanner::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LEFT_PAREN, {}); break;
        case ')': addToken(TokenType::RIGHT_PAREN, {}); break;
        case '{': addToken(TokenType::LEFT_BRACE, {}); break;
        case '}': addToken(TokenType::RIGHT_BRACE, {}); break;
        case ',': addToken(TokenType::COMMA, {}); break;
        case '.': addToken(TokenType::DOT, {}); break;
        case '-': addToken(TokenType::MINUS, {}); break;
        case '+': addToken(TokenType::PLUS, {}); break;
        case ';': addToken(TokenType::SEMICOLON, {}); break;
        case '*': addToken(TokenType::STAR, {}); break;
        case '!': addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG, {}); break;
        case '=': addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL, {}); break;
        case '<': addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS, {}); break;
        case '>': addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER, {}); break;
        case '/':
            if (match('/')) {
                while (peek() != '\n' && !isAtEnd()) advance();
            } else {
                addToken(TokenType::SLASH, {});
            }
            break;
        case ' ':
        case '\r':
        case '\t':
            break; // ignore whitespace
        case '\n':
            line++;
            break;
        case '"':
            string();
            break;
        default:
            if (isDigit(c)) {
                number();
            } else if (isAlpha(c)) {
                identifier();
            } else {
                Lox::error(line, "Unexpected character.");
            }
            break;
    }
}

char Scanner::advance() {
    return source[current++];
}

bool Scanner::match(char expected) {
    if (isAtEnd() || source[current] != expected) return false;
    current++;
    return true;
}

char Scanner::peek() const {
    if (isAtEnd()) return '\0';
    return source[current];
}

char Scanner::peekNext() const {
    if (current + 1 >= source.length()) return '\0';
    return source[current + 1];
}

void Scanner::addToken(TokenType type) {
    addToken(type, {});
}

void Scanner::addToken(TokenType type, std::optional<std::any> literal) {
    std::string text = source.substr(start, current - start);
    tokens.emplace_back(type, text, literal, line);
}

bool Scanner::isDigit(char c) const {
    return c >= '0' && c <= '9';
}

bool Scanner::isAlpha(char c) const {
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

bool Scanner::isAlphaNumeric(char c) const {
    return isAlpha(c) || isDigit(c);
}

void Scanner::string() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') line++;
        advance();
    }

    if (isAtEnd()) {
        Lox::error(line, "Unterminated string.");
        return;
    }

    advance(); // closing quote
    std::string value = source.substr(start + 1, current - start - 2);
    addToken(TokenType::STRING, value);
}

void Scanner::number() {
    while (isDigit(peek())) advance();

    if (peek() == '.' && isDigit(peekNext())) {
        advance();
        while (isDigit(peek())) advance();
    }

    double value = std::stod(source.substr(start, current - start));
    addToken(TokenType::NUMBER, value);
}

void Scanner::identifier() {
    while (isAlphaNumeric(peek())) advance();

    std::string text = source.substr(start, current - start);
    auto it = keywords.find(text);
    TokenType type = (it != keywords.end()) ? it->second : TokenType::IDENTIFIER;

    if (type == TokenType::TRUE)
        addToken(type, std::make_optional(std::any(true)));
    else if (type == TokenType::FALSE)
        addToken(type, std::make_optional(std::any(false)));
    else if (type == TokenType::NIL)
        addToken(type, std::make_optional(std::any())); // represents nil
    else
        addToken(type, std::nullopt);
}

