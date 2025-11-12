#pragma once
#include <any>
#include <memory>
#include <vector>
#include <string>
#include <iostream>
#include <chrono>

#include "Expr.h"
#include "Stmt.h"
#include "Environment.h"
#include "RuntimeError.h"
#include "LoxFunction.h"
#include "Return.h"

class Interpreter : public ExprVisitor, public StmtVisitor {
public:
    std::shared_ptr<Environment> globals;
    std::shared_ptr<Environment> environment;

    Interpreter() {
        globals = std::make_shared<Environment>();
        environment = globals;

        // native clock()
        globals->define("clock",
            std::make_shared<LoxFunction>(
                [](const std::vector<std::any>&) -> std::any {
                    auto now = std::chrono::system_clock::now();
                    auto dur = std::chrono::duration<double>(now.time_since_epoch());
                    return dur.count();
                },
                0
            )
        );
    }

    void interpret(const std::vector<std::shared_ptr<Stmt>>& statements) {
        try {
            for (auto& stmt : statements) {
                if (stmt) stmt->accept(*this);
            }
        } catch (const RuntimeError& err) {
            std::cerr << err.what() << "\n";
        }
    }

    // ----------------- Expr visitor -----------------
    std::any visitLiteralExpr(Literal& expr) override {
        return expr.value;
    }

    std::any visitGroupingExpr(Grouping& expr) override {
        return evaluate(expr.expression);
    }

    std::any visitUnaryExpr(Unary& expr) override {
        auto right = evaluate(expr.right);

        switch (expr.op.type) {
            case TokenType::MINUS:
                checkNumberOperand(expr.op, right);
                return -std::any_cast<double>(right);
            case TokenType::BANG:
                return !isTruthy(right);
            default:
                return std::any();
        }
    }

    std::any visitBinaryExpr(Binary& expr) override {
        auto left = evaluate(expr.left);
        auto right = evaluate(expr.right);

        switch (expr.op.type) {
            case TokenType::PLUS:
                if (isNumber(left) && isNumber(right)) {
                    return std::any_cast<double>(left) + std::any_cast<double>(right);
                }
                if (isString(left) && isString(right)) {
                    return std::any_cast<std::string>(left) + std::any_cast<std::string>(right);
                }
                throw RuntimeError(expr.op, "Operands must be two numbers or two strings.");
            case TokenType::MINUS:
                checkNumberOperands(expr.op, left, right);
                return std::any_cast<double>(left) - std::any_cast<double>(right);
            case TokenType::STAR:
                checkNumberOperands(expr.op, left, right);
                return std::any_cast<double>(left) * std::any_cast<double>(right);
            case TokenType::SLASH:
                checkNumberOperands(expr.op, left, right);
                return std::any_cast<double>(left) / std::any_cast<double>(right);
            case TokenType::GREATER:
                checkNumberOperands(expr.op, left, right);
                return std::any_cast<double>(left) > std::any_cast<double>(right);
            case TokenType::GREATER_EQUAL:
                checkNumberOperands(expr.op, left, right);
                return std::any_cast<double>(left) >= std::any_cast<double>(right);
            case TokenType::LESS:
                checkNumberOperands(expr.op, left, right);
                return std::any_cast<double>(left) < std::any_cast<double>(right);
            case TokenType::LESS_EQUAL:
                checkNumberOperands(expr.op, left, right);
                return std::any_cast<double>(left) <= std::any_cast<double>(right);
            case TokenType::BANG_EQUAL:
                return !isEqual(left, right);
            case TokenType::EQUAL_EQUAL:
                return isEqual(left, right);
            default:
                return std::any();
        }
    }

    std::any visitVariableExpr(Variable& expr) override {
        return environment->get(expr.name);
    }

    std::any visitAssignExpr(Assign& expr) override {
        auto value = evaluate(expr.value);
        environment->assign(expr.name, value);
        return value;
    }

    std::any visitLogicalExpr(Logical& expr) override {
        auto left = evaluate(expr.left);

        if (expr.op.type == TokenType::OR) {
            if (isTruthy(left)) return left;
        } else {
            if (!isTruthy(left)) return left;
        }

        return evaluate(expr.right);
    }

    std::any visitCallExpr(Call& expr) override {
        auto calleeVal = evaluate(expr.callee);

        std::vector<std::any> args;
        for (auto& arg : expr.arguments) {
            args.push_back(evaluate(arg));
        }

        // we only have LoxFunction for now
        if (calleeVal.type() != typeid(std::shared_ptr<LoxFunction>)) {
            throw RuntimeError(expr.paren, "Can only call functions and classes.");
        }

        auto function = std::any_cast<std::shared_ptr<LoxFunction>>(calleeVal);

        if (static_cast<int>(args.size()) != function->arity()) {
            throw RuntimeError(expr.paren,
                "Expected " + std::to_string(function->arity()) +
                " arguments but got " + std::to_string(args.size()) + ".");
        }

        return function->call(*this, args);
    }

    // ----------------- Stmt visitor -----------------
    void visitExpressionStmt(ExpressionStmt& stmt) override {
        evaluate(stmt.expression);
    }

    void visitPrintStmt(PrintStmt& stmt) override {
        auto value = evaluate(stmt.expression);
        std::cout << stringify(value) << "\n";
    }

    void visitVarStmt(VarStmt& stmt) override {
        std::any value;
        if (stmt.initializer) {
            value = evaluate(stmt.initializer);
        }
        environment->define(stmt.name.lexeme, value);
    }

    void visitBlockStmt(BlockStmt& stmt) override {
        auto newEnv = std::make_shared<Environment>(environment);
        executeBlock(stmt.statements, newEnv);
    }

    void visitIfStmt(IfStmt& stmt) override {
        if (isTruthy(evaluate(stmt.condition))) {
            stmt.thenBranch->accept(*this);
        } else if (stmt.elseBranch) {
            stmt.elseBranch->accept(*this);
        }
    }

    void visitWhileStmt(WhileStmt& stmt) override {
        while (isTruthy(evaluate(stmt.condition))) {
            stmt.body->accept(*this);
        }
    }

    void visitFunctionStmt(FunctionStmt& stmt) override {
        auto funcDecl = std::make_shared<FunctionStmt>(stmt); // copy
        auto function = std::make_shared<LoxFunction>(funcDecl, environment);
        environment->define(stmt.name.lexeme, function);
    }

    void visitReturnStmt(ReturnStmt& stmt) override {
        std::any value;
        if (stmt.value) {
            value = evaluate(stmt.value);
        }
        throw Return(value);
    }

    // --------------- helpers ----------------
    std::any evaluate(const std::shared_ptr<Expr>& expr) {
        return expr->accept(*this);
    }

    void execute(const std::shared_ptr<Stmt>& stmt) {
        stmt->accept(*this);
    }

    void executeBlock(const std::vector<std::shared_ptr<Stmt>>& statements,
                      std::shared_ptr<Environment> newEnv) {
        auto previous = environment;
        try {
            environment = newEnv;
            for (auto& stmt : statements) {
                if (stmt) stmt->accept(*this);
            }
        } catch (...) {
            environment = previous;
            throw;
        }
        environment = previous;
    }

    bool isTruthy(const std::any& value) const {
        if (!value.has_value()) return false;
        if (value.type() == typeid(bool)) return std::any_cast<bool>(value);
        return true;
    }

    bool isEqual(const std::any& a, const std::any& b) const {
        if (!a.has_value() && !b.has_value()) return true;
        if (!a.has_value() || !b.has_value()) return false;
        if (a.type() == typeid(double) && b.type() == typeid(double))
            return std::any_cast<double>(a) == std::any_cast<double>(b);
        if (a.type() == typeid(std::string) && b.type() == typeid(std::string))
            return std::any_cast<std::string>(a) == std::any_cast<std::string>(b);
        if (a.type() == typeid(bool) && b.type() == typeid(bool))
            return std::any_cast<bool>(a) == std::any_cast<bool>(b);
        return false;
    }

    void checkNumberOperand(const Token& op, const std::any& value) {
        if (value.type() == typeid(double)) return;
        throw RuntimeError(op, "Operand must be a number.");
    }

    void checkNumberOperands(const Token& op,
                             const std::any& left,
                             const std::any& right) {
        if (left.type() == typeid(double) && right.type() == typeid(double)) return;
        throw RuntimeError(op, "Operands must be numbers.");
    }

    bool isNumber(const std::any& v) const {
        return v.type() == typeid(double);
    }

    bool isString(const std::any& v) const {
        return v.type() == typeid(std::string);
    }

    std::string stringify(const std::any& value) const {
        if (!value.has_value()) return "nil";
        if (value.type() == typeid(double)) {
            double d = std::any_cast<double>(value);
            // trim .0 like book does
            std::string s = std::to_string(d);
            if (s.find('.') != std::string::npos) {
                while (!s.empty() && s.back() == '0') s.pop_back();
                if (!s.empty() && s.back() == '.') s.pop_back();
            }
            return s;
        }
        if (value.type() == typeid(std::string)) {
            return std::any_cast<std::string>(value);
        }
        if (value.type() == typeid(bool)) {
            return std::any_cast<bool>(value) ? "true" : "false";
        }
        return "<obj>";
    }
};
