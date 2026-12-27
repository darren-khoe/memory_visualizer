#pragma once
#include <variant>
#include <string>
#include "type/type.hpp"
#include <optional>

using Value = std::variant<std::string, int, float>;

struct Variable{
    Type type;
    std::optional<Value> value;
};