#include "environment.hpp"

void environment::define(std::string id, Variable value){
    auto it = data.find(id);
    if(it == data.end()){
        data.insert({id, value});
    }else{
        throw std::runtime_error("Variable already exists");
    }
}

void environment::assign(std::string id, Variable value){
    auto it = data.find(id);
    if(it != data.end()){
        it->second = value;
    }else{
        throw std::runtime_error("Variable not declared");
    }
}

std::optional<Value> environment::get_value(std::string id){
    auto it = data.find(id);
    if(it != data.end()){
        return it->second.value;
    }
    throw std::runtime_error("Variable not declared");
}

Type environment::get_type(std::string id){
    auto it = data.find(id);
    if(it != data.end()){
        return it->second.type;
    }
    throw std::runtime_error("Variable not declared");
}