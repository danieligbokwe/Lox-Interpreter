#include "LoxFunction.h"
#include "Interpreter.h"

std::any LoxFunction::call(Interpreter& interpreter,
                           const std::vector<std::any>& arguments) {
    // native
    if (nativeFunc) {
        return nativeFunc(arguments);
    }

    // user-defined
    auto env = std::make_shared<Environment>(closure);

    // bind parameters
    for (size_t i = 0; i < declaration->params.size(); ++i) {
        env->define(declaration->params[i].lexeme, arguments[i]);
    }

    try {
        interpreter.executeBlock(declaration->body, env);
    } catch (Return& r) {
        return r.value;
    }

    // no explicit return -> nil
    return std::any();
}
