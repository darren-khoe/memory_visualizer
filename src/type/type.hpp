#pragma once
#include <string>
#include <stdexcept>

enum class Type{
    INTEGER, STRING, FLOAT
};

Type string_to_type(std::string& type);

std::string type_to_string(Type& type);