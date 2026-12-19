#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>

std::vector<std::string> tokens;
size_t current;

class expr{
    public:
    virtual ~expr() = default;
};

class integer_literal{
    public:
    int value;

    integer_literal(int val):
    value(val){}
};

class identifier{
    public:
    std::string str;

    identifier(std::string st):
    str(st){}
};

class binary_expression : public expr{
    public:
    char operation;
    char left_paren;
    char right_paren;
    std::unique_ptr<expr> left;
    std::unique_ptr<expr> right;

    binary_expression(char op, std::unique_ptr<expr> leftl, std::unique_ptr<expr> rightl):
    operation(op), left(std::move(leftl)), right(std::move(rightl)){}
};

class statement{
    public:
    virtual ~statement() = default;
};

class initialization: public statement{
    public:
    std::string type;
    std::string identifier;
    std::unique_ptr<expr> expression;

    initialization(std::string typel, std::string identifierl, std::unique_ptr<expr> init):
    type(typel), identifier(identifierl), expression(std::move(init)){}
};

class assignment: public statement{
    public:
    std::string type;
    std::string identifier;
    std::unique_ptr<expr> expression;

    assignment(std::string typel, std::string init, std::unique_ptr<expr>express):
    type(typel), identifier(init), expression(std::move(express)){}
};
