#pragma once
#include <any>
#include <vector>
#include <memory>

class Interpreter;

class LoxCallable {
public:
    virtual ~LoxCallable() = default;
    virtual int arity() const = 0;
    virtual std::any call(Interpreter& interpreter, const std::vector<std::any>& arguments) = 0;
};
