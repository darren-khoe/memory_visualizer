#pragma once

#include <memory>
#include <string>
#include <utility>
#include <stdexcept>
#include <vector>

class expr{
    public:
    virtual ~expr() = default;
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

class Parser{
    private:
    const std::vector<token_data>& tokens;
    size_t current = 0;

    const token_data& peek() const;

    bool check(Token typel) const;

    const token_data& advance();

    std::unique_ptr<expr> parse_factor();

    std::unique_ptr<expr> parse_term();

    std::unique_ptr<expr> parse_expression();

    std::unique_ptr<statement> parse_initialization();

    std::unique_ptr<statement> parse_assignment();

    std::unique_ptr<statement> parse_statement();

    public:
    Parser(const std::vector<token_data>& token):
    tokens(token){}

    std::vector<std::unique_ptr<statement>> parse_program();
};
