#include "environment.hpp"

void environment::evaluate_statement(const statement& stmt){
    if(const auto* init = dynamic_cast<const initialization*>(&stmt)){
        std::string type = init->type;
        std::string id = init->identifier;
        Value value = evaluate_expression(*init->expression);
        auto it = data.find(id);
        if(it != data.end()){
            it->second = value;
        }else{
            data.insert({id, value});
        }
    }else if(const auto* assign = dynamic_cast<const assignment*>(&stmt)){
        std::string id = assign->identifier;
    }
}

Value environment::evaluate_expression(const expr& express){
    if(const auto* expression = dynamic_cast<const binary_expression*>(&express)){
        Value left = evaluate_expression(*expression->left);
        Value right = evaluate_expression(*expression->right);
        if(std::holds_alternative<int>(left) && std::holds_alternative<int>(right)){
            
        }else if(std::holds_alternative<std::string>(left) && std::holds_alternative<std::string>(right)){
            if(expression->operation == '+'){
                
            }
        }
    }
}