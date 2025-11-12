#pragma once
#include <vector>
#include <memory>
#include <stdexcept>
#include <string>
#include "Token.h"
#include "Expr.h"
#include "Stmt.h"

class Parser {
public:
    Parser(const std::vector<Token>& tokens)
        : tokens(tokens), current(0) {}

    std::vector<std::shared_ptr<Stmt>> parse();

private:
    const std::vector<Token>& tokens;
    size_t current;

    // ===== Declarations =====
    std::shared_ptr<Stmt> declaration();
    std::shared_ptr<Stmt> varDeclaration();
    std::shared_ptr<Stmt> function(const std::string& kind);

    // ===== Statements =====
    std::shared_ptr<Stmt> statement();
    std::shared_ptr<Stmt> printStatement();
    std::shared_ptr<Stmt> expressionStatement();
    std::shared_ptr<Stmt> ifStatement();
    std::shared_ptr<Stmt> whileStatement();
    std::shared_ptr<Stmt> forStatement();
    std::shared_ptr<Stmt> returnStatement();
    std::vector<std::shared_ptr<Stmt>> block();

    // ===== Expressions =====
    std::shared_ptr<Expr> expression();
    std::shared_ptr<Expr> assignment();
    std::shared_ptr<Expr> or_();
    std::shared_ptr<Expr> and_();
    std::shared_ptr<Expr> equality();
    std::shared_ptr<Expr> comparison();
    std::shared_ptr<Expr> term();
    std::shared_ptr<Expr> factor();
    std::shared_ptr<Expr> unary();
    std::shared_ptr<Expr> call();
    std::shared_ptr<Expr> finishCall(std::shared_ptr<Expr> callee);
    std::shared_ptr<Expr> primary();

    // ===== Helpers =====
    bool match(std::initializer_list<TokenType> types);
    bool check(TokenType type) const;
    const Token& advance();
    bool isAtEnd() const;
    const Token& peek() const;
    const Token& previous() const;
    const Token& consume(TokenType type, const std::string& message);

    // ===== Error handling =====
    class ParseError : public std::runtime_error {
    public:
        ParseError(const std::string& message) : std::runtime_error(message) {}
    };
    ParseError error(const Token& token, const std::string& message);
    void synchronize();
};
