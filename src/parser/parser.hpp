#pragma once

#include <memory>
#include <vector>
#include <string>
#include "../lexer/lexer.hpp"
#include "../ast/expressions.hpp"
#include "../ast/statements.hpp"
#include "type/type.hpp"

class Parser{
    private:
    size_t current = 0;
    const std::vector<token_data>& tokens;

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
