#pragma once
#include "LoxCallable.h"
#include "Environment.h"
#include "Stmt.h"
#include "Return.h"
#include <any>
#include <functional>
#include <memory>
#include <vector>
#include <string>

// forward declare to break the cycle
class Interpreter;

class LoxFunction : public LoxCallable {
public:
    // for user-defined functions
    std::shared_ptr<FunctionStmt> declaration;
    std::shared_ptr<Environment> closure;

    // for native functions (like clock)
    std::function<std::any(const std::vector<std::any>&)> nativeFunc;
    int nativeArity = 0;

    // user-defined
    LoxFunction(std::shared_ptr<FunctionStmt> decl,
                std::shared_ptr<Environment> closure)
        : declaration(std::move(decl)), closure(std::move(closure)) {}

    // native
    LoxFunction(std::function<std::any(const std::vector<std::any>&)> func,
                int arity)
        : nativeFunc(std::move(func)), nativeArity(arity) {}

    int arity() const override {
        if (nativeFunc) return nativeArity;
        return static_cast<int>(declaration->params.size());
    }

    std::any call(Interpreter& interpreter,
                  const std::vector<std::any>& arguments) override;

    // not override — LoxCallable doesn’t have this
    std::string toString() const {
        if (nativeFunc) return "<native fn>";
        return "<fn " + declaration->name.lexeme + ">";
    }
};
