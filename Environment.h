#pragma once
#include <unordered_map>
#include <string>
#include <any>
#include <memory>
#include "Token.h"
#include "RuntimeError.h"

class Environment {
public:
    Environment() = default;

    explicit Environment(std::shared_ptr<Environment> enclosing)
        : enclosing(std::move(enclosing)) {}

    void define(const std::string& name, const std::any& value) {
        values[name] = value;
    }

    std::any get(const Token& name) {
        auto it = values.find(name.lexeme);
        if (it != values.end()) return it->second;

        if (enclosing) return enclosing->get(name);

        throw RuntimeError(name, "Undefined variable '" + name.lexeme + "'.");
    }

    void assign(const Token& name, const std::any& value) {
        auto it = values.find(name.lexeme);
        if (it != values.end()) {
            it->second = value;
            return;
        }

        if (enclosing) {
            enclosing->assign(name, value);
            return;
        }

        throw RuntimeError(name, "Undefined variable '" + name.lexeme + "'.");
    }

    std::shared_ptr<Environment> getEnclosing() {
        return enclosing;
    }

private:
    std::unordered_map<std::string, std::any> values;
    std::shared_ptr<Environment> enclosing;
};
