#pragma once
#include <any>
#include <exception>

class Return : public std::exception {
public:
    std::any value;
    explicit Return(std::any value) : value(value) {}
};
