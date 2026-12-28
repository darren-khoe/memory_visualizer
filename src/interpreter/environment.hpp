#pragma once
#include <unordered_map>
#include "value.hpp"
#include "parser/parser.hpp"
#include "type/type.hpp"

class environment{
    public:
    std::unordered_map<std::string, Variable> data;
    void define(std::string id, Variable value);
    void assign(std::string id, Variable value);
    std::optional<Value> get_value(std::string id);
    Type get_type(std::string id);
};
