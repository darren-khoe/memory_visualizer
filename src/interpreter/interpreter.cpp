#include "interpreter.hpp"

Value interpreter::convert_type(Type type, Value value){
    if(type == Type::INTEGER){
    }else if(type == Type::FLOAT){
        return std::get<float>(value);
    }else if(type == Type::STRING){
        return std::get<std::string>(value);
    }
}

void interpreter::evaluate_statement(const statement& statements, environment& variables){
    if(const auto* stmt = dynamic_cast<const initialization*>(&statements)){
        std::string id = stmt->identifier;
        if(stmt->expression != nullptr){
            Variable expression = evaluate_expression(*stmt->expression, variables);
            variables.define(stmt->identifier, expression);
        }else{
            variables.define(stmt->identifier, Variable(stmt->type, std::nullopt));
        }
    }
}

Variable interpreter::evaluate_expression(const expr& expression, environment& variables){
    if(const auto* express = dynamic_cast<const binary_expression*>(&expression)){
        
    }else if(const auto* express = dynamic_cast<const integer_literal*>(&expression)){
        return Variable(Type::INTEGER, express->value);
    }else if(const auto* express = dynamic_cast<const float_literal*>(&expression)){
        return Variable(Type::FLOAT, express->value);
    }else if(const auto* express = dynamic_cast<const string_literal*>(&expression)){
        return Variable(Type::STRING, express->str);
    }else if(const auto* express = dynamic_cast<const identifier*>(&expression)){
        auto it = variables.data.find(express->str);
        if(it != variables.data.end()){
            return Variable(it->second.type, it->second.value);
        }
    }
    throw std::runtime_error("Unrecognised expression");
}

void interpreter::evaluate_program(const std::vector<std::unique_ptr<statement>>& statements){
    environment variables;
    for(const auto& stmt: statements){
        evaluate_statement(*stmt, variables);
    }
}