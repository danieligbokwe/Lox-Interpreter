#pragma once
#include <memory>
#include <vector>
#include "Token.h"
#include "Expr.h"

class StmtVisitor;

// ===================== Base =====================
class Stmt {
public:
    virtual ~Stmt() = default;
    virtual void accept(StmtVisitor& visitor) = 0;
};

// ===================== Forward declarations =====================
class ExpressionStmt;
class PrintStmt;
class VarStmt;
class BlockStmt;
class IfStmt;
class WhileStmt;
class FunctionStmt;
class ReturnStmt;

// ===================== Visitor Interface =====================
class StmtVisitor {
public:
    virtual void visitExpressionStmt(ExpressionStmt& stmt) = 0;
    virtual void visitPrintStmt(PrintStmt& stmt) = 0;
    virtual void visitVarStmt(VarStmt& stmt) = 0;
    virtual void visitBlockStmt(BlockStmt& stmt) = 0;
    virtual void visitIfStmt(IfStmt& stmt) = 0;
    virtual void visitWhileStmt(WhileStmt& stmt) = 0;
    virtual void visitFunctionStmt(FunctionStmt& stmt) = 0;
    virtual void visitReturnStmt(ReturnStmt& stmt) = 0;
};

// ===================== Statement Classes =====================
class ExpressionStmt : public Stmt {
public:
    std::shared_ptr<Expr> expression;
    explicit ExpressionStmt(std::shared_ptr<Expr> expression)
        : expression(expression) {}
    void accept(StmtVisitor& visitor) override {
        visitor.visitExpressionStmt(*this);
    }
};

class PrintStmt : public Stmt {
public:
    std::shared_ptr<Expr> expression;
    explicit PrintStmt(std::shared_ptr<Expr> expression)
        : expression(expression) {}
    void accept(StmtVisitor& visitor) override {
        visitor.visitPrintStmt(*this);
    }
};

class VarStmt : public Stmt {
public:
    Token name;
    std::shared_ptr<Expr> initializer;
    VarStmt(Token name, std::shared_ptr<Expr> initializer)
        : name(name), initializer(initializer) {}
    void accept(StmtVisitor& visitor) override {
        visitor.visitVarStmt(*this);
    }
};

class BlockStmt : public Stmt {
public:
    std::vector<std::shared_ptr<Stmt>> statements;
    explicit BlockStmt(std::vector<std::shared_ptr<Stmt>> statements)
        : statements(statements) {}
    void accept(StmtVisitor& visitor) override {
        visitor.visitBlockStmt(*this);
    }
};

class IfStmt : public Stmt {
public:
    std::shared_ptr<Expr> condition;
    std::shared_ptr<Stmt> thenBranch;
    std::shared_ptr<Stmt> elseBranch;
    IfStmt(std::shared_ptr<Expr> condition,
           std::shared_ptr<Stmt> thenBranch,
           std::shared_ptr<Stmt> elseBranch)
        : condition(condition), thenBranch(thenBranch), elseBranch(elseBranch) {}
    void accept(StmtVisitor& visitor) override {
        visitor.visitIfStmt(*this);
    }
};

class WhileStmt : public Stmt {
public:
    std::shared_ptr<Expr> condition;
    std::shared_ptr<Stmt> body;
    WhileStmt(std::shared_ptr<Expr> condition, std::shared_ptr<Stmt> body)
        : condition(condition), body(body) {}
    void accept(StmtVisitor& visitor) override {
        visitor.visitWhileStmt(*this);
    }
};

// ---- Chapter 10 additions ----
class FunctionStmt : public Stmt {
public:
    Token name;
    std::vector<Token> params;
    std::vector<std::shared_ptr<Stmt>> body;

    FunctionStmt(Token name, std::vector<Token> params,
                 std::vector<std::shared_ptr<Stmt>> body)
        : name(name), params(params), body(body) {}

    void accept(StmtVisitor& visitor) override {
        visitor.visitFunctionStmt(*this);
    }
};

class ReturnStmt : public Stmt {
public:
    Token keyword;
    std::shared_ptr<Expr> value;

    ReturnStmt(Token keyword, std::shared_ptr<Expr> value)
        : keyword(keyword), value(value) {}

    void accept(StmtVisitor& visitor) override {
        visitor.visitReturnStmt(*this);
    }
};
