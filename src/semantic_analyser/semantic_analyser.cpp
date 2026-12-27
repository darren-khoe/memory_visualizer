#include "semantic_analyser.hpp"

void semantic_analyser::match_statement(const Type& type1, const Type& type2){
    if(type1 == Type::INTEGER && type2 == Type::INTEGER){
        return;
    }else if((type1 == Type::INTEGER && type2 == Type::FLOAT) || (type1 == Type::FLOAT && type2 == Type::INTEGER)){
        return;
    }else if(type1 == Type::FLOAT && type2 == Type::FLOAT){
        return;
    }else if(type1 == Type::STRING && type2 == Type::STRING){
        return;
    }
    throw std::runtime_error("Incompatible types");
}

void semantic_analyser::match_expression(const Type& type1, const Type& type2, char oper){
    match_statement(type1, type2);
    if(type1 == Type::STRING && type2 == Type::STRING){
        if(oper == '+'){
            return;
        }else{
            throw std::runtime_error("Unsupported operation");
        }
    }
}

void semantic_analyser::analyse_program(const std::vector<std::unique_ptr<statement>>& statements){
    data.clear();
    for(const auto& stmt: statements){
        analyse_statement(*stmt);
    }
}

void semantic_analyser::analyse_statement(const statement& statements){
    if(const auto* stmt = dynamic_cast<const assignment*>(&statements)){
        auto it = data.find(stmt->identifier);
        if(it != data.end()){
            Type expression_type = analyse_expression(*stmt->expression);
            match_statement(it->second, expression_type);
            return;
        }else{
            throw std::runtime_error("Variable not declared");
        }
    }else if(const auto* stmt = dynamic_cast<const initialization*>(&statements)){
        auto it = data.find(stmt->identifier);
        if(it == data.end()){
            if(stmt->expression != nullptr){
                Type expression_type = analyse_expression(*stmt->expression);
                match_statement(stmt->type, expression_type);
            }
            data.insert({stmt->identifier, stmt->type});
        }else{
            throw std::runtime_error("Variable already exists");
        }
    }
}

Type semantic_analyser::analyse_expression(const expr& expression){
    if(const auto* express = dynamic_cast<const binary_expression*>(&expression)){
        Type left = analyse_expression(*express->left);
        Type right = analyse_expression(*express->right);
        char oper = express->operation;
        match_expression(left, right, oper);
        return left;
    }else if(const auto* express = dynamic_cast<const integer_literal*>(&expression)){
        return Type::INTEGER;
    }else if(const auto* express = dynamic_cast<const string_literal*>(&expression)){
        return Type::STRING;
    }else if(const auto* express = dynamic_cast<const float_literal*>(&expression)){
        return Type::FLOAT;
    }else if(const auto* express = dynamic_cast<const identifier*>(&expression)){
        auto it = data.find(express->str);
        if(it != data.end()){
            return it->second;
        }else{
            throw std::runtime_error("Variable not declared");
        }
    }
    throw std::runtime_error("Unsupported expression");
}