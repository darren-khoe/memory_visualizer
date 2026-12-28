#include "type.hpp"

Type string_to_type(const std::string& type){
    if(type == "int"){
        return Type::INTEGER;
    }else if(type == "string"){
        return Type::STRING;
    }else if(type == "float"){
        return Type::FLOAT;
    }
    throw std::runtime_error("Unrecognised type");
}

std::string type_to_string(const Type& type){
    if(type == Type::INTEGER){
        return "int";
    }else if(type == Type::STRING){
        return "string";
    }else if(type == Type::FLOAT){
        return "float";
    }
    throw std::runtime_error("Unrecognised type");
}