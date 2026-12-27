#pragma once
#include "parser/parser.hpp"
#include "interpreter/value.hpp"
#include <string>
#include <unordered_map>
#include "type/type.hpp"

class semantic_analyser{
    public:
    void analyse_program(const std::vector<std::unique_ptr<statement>>& statements);
    private:
    std::unordered_map<std::string, Type> data;
    void analyse_statement(const statement& stmt);
    Type analyse_expression(const expr& express);
    void match_statement(const Type& type1, const Type& type2);
    void match_expression(const Type& type1, const Type& type2, char oper);
};