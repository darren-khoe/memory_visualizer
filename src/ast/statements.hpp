#pragma once
#include "expressions.hpp"
#include <memory>
#include "type/type.hpp"

class statement{
    public:
    virtual ~statement() = default;
};

class initialization: public statement{
    public:
    Type type;
    std::string identifier;
    std::unique_ptr<expr> expression;

    initialization(Type typel, std::string identifierl, std::unique_ptr<expr> init):
    type(typel), identifier(identifierl), expression(std::move(init)){}
};

class assignment: public statement{
    public:
    std::string identifier;
    std::unique_ptr<expr> expression;

    assignment(std::string init, std::unique_ptr<expr>express):
    identifier(init), expression(std::move(express)){}
};