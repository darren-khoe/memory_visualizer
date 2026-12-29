#include "interpreter.hpp"
#include <type_traits>
#include <iostream>

Value interpreter::convert_type(Type type, Value value){
    if(type == Type::INTEGER){
        if(std::get_if<int>(&value)){
            return value;
        }else if(const auto* number = std::get_if<float>(&value)){
            Value converted = static_cast<int>(*number);
            return converted;
        }
    }else if(type == Type::FLOAT){
        if(std::get_if<float>(&value)){
            return value;
        }else if(const auto* number = std::get_if<int>(&value)){
            Value converted = static_cast<float>(*number);
            return converted;
        }
    }else if(type == Type::STRING){
        if(std::get_if<std::string>(&value)){
            return value;
        }
        //nothing here yet :)
    }
    throw std::runtime_error("Unrecognised type");
}

Value interpreter::oper_value(const Value& value1, const Value& value2, char oper){
    return std::visit([oper](const auto& left, const auto& right) -> Value{
        using l = std::decay_t<decltype(left)>;
        using r = std::decay_t<decltype(right)>;
        if constexpr(std::is_arithmetic_v<l> && std::is_arithmetic_v<r>){
            if(oper == '+') return left + right;
            if(oper == '-') return left - right;
            if(oper == '*') return left*right;
            if(oper == '/') return left/right;
        }else if constexpr(std::is_same_v<l, std::string> && std::is_same_v<r, std::string>){
            if(oper == '+') return left + right;
        }else{
            throw std::runtime_error("Unsupported operation");
        }
    }, value1, value2);
}

void interpreter::evaluate_statement(const statement& statements, environment& variables){
    if(const auto* stmt = dynamic_cast<const initialization*>(&statements)){
        std::string id = stmt->identifier;
        if(stmt->expression != nullptr){
            Variable expression = evaluate_expression(*stmt->expression, variables);
            if(expression.value.has_value()){
                Value expr_value = convert_type(stmt->type, expression.value.value());
                variables.define(stmt->identifier, Variable(stmt->type, expr_value));
            }
        }else{
            variables.define(stmt->identifier, Variable(stmt->type, std::nullopt));
        }
    }else if(const auto* stmt = dynamic_cast<const assignment*>(&statements)){
        Variable expression = evaluate_expression(*stmt->expression, variables);
        variables.assign(stmt->identifier, expression);
    }
}

Variable interpreter::evaluate_expression(const expr& expression, environment& variables){
    if(const auto* express = dynamic_cast<const binary_expression*>(&expression)){
        Variable left = evaluate_expression(*express->left, variables);
        Variable right = evaluate_expression(*express->right, variables);
        Type type;
        if(left.type>right.type){
            type = left.type;
        }else{
            type = right.type;
        }
        char oper = express->operation;
        if(left.value.has_value() && right.value.has_value()){
            return Variable(type, oper_value(left.value.value(), right.value.value(), oper));
        }
        throw std::runtime_error("Uninitialized variable");
    }else if(const auto* express = dynamic_cast<const integer_literal*>(&expression)){
        return Variable(Type::INTEGER, express->value);
    }else if(const auto* express = dynamic_cast<const float_literal*>(&expression)){
        return Variable(Type::FLOAT, express->value);
    }else if(const auto* express = dynamic_cast<const string_literal*>(&expression)){
        return Variable(Type::STRING, express->str);
    }else if(const auto* express = dynamic_cast<const identifier*>(&expression)){
        return Variable(variables.get_type(express->str), variables.get_value(express->str));
    }
    throw std::runtime_error("Unrecognised expression");
}

void interpreter::evaluate_program(const std::vector<std::unique_ptr<statement>>& statements){
    variables.data.clear();
    for(const auto& stmt: statements){
        evaluate_statement(*stmt, variables);
    }
}