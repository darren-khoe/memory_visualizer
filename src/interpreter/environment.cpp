#include "environment.hpp"

void environment::define(std::string id, Variable value){
    data.insert({id, value});
}

void environment::assign(std::string id, Variable value){
    auto it = data.find(id);
    if(it != data.end()){
        it->second = value;
    }else{
        throw std::runtime_error("Variable not declared");
    }
}

std::optional<Value> environment::get(std::string id){
    auto it = data.find(id);
    if(it != data.end()){
        return it->second.value;
    }
}