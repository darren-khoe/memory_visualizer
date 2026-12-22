#pragma once
#include <expressions.hpp>
#include <memory>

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
    std::string identifier;
    std::unique_ptr<expr> expression;

    assignment(std::string init, std::unique_ptr<expr>express):
    identifier(init), expression(std::move(express)){}
};