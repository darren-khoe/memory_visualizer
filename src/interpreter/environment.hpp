#pragma once
#include <unordered_map>
#include "value.hpp"
#include "parser/parser.hpp"

class environment{
    public:
    std::unordered_map<std::string, Value> data;
    void evaluate_statement(const statement& stmt);
    Value evaluate_expression(const expr& express);
};
