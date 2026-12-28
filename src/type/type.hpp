#pragma once
#include <string>
#include <stdexcept>

enum class Type{
    INTEGER, STRING, FLOAT
};

Type string_to_type(const std::string& type);

std::string type_to_string(const Type& type);