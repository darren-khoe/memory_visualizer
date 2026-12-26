#pragma once
#include <memory>

class expr{
    public:
    virtual ~expr() = default;
};

class float_literal : public expr{
    public:
    float value;

    float_literal(float val):
    value(val){};
};

class string_literal : public expr{
    public:
    std::string str;

    string_literal(std::string st):
    str(st){};
};

class integer_literal : public expr{
    public:
    int value;

    integer_literal(int val):
    value(val){}
};

class identifier : public expr{
    public:
    std::string str;

    identifier(std::string st):
    str(st){}
};

class binary_expression : public expr{
    public:
    char operation;
    std::unique_ptr<expr> left;
    std::unique_ptr<expr> right;

    binary_expression(char op, std::unique_ptr<expr> leftl, std::unique_ptr<expr> rightl):
    operation(op), left(std::move(leftl)), right(std::move(rightl)){}
};