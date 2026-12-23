#include <iostream>
#include "ast_visualiser.hpp"

void AST_visualizer::visualize(const std::vector<std::unique_ptr<statement>>& statements){
    for(const auto& stmt:statements){
        visualize_statement(*stmt);
    }
}

void AST_visualizer::visualize_statement(const statement& stmt){
    if(const auto* init = dynamic_cast<const initialization*>(&stmt)){
        std::cout<<"Initialization: "<<init->type<<init->identifier;
        if(init->expression!=nullptr){
            visualize_expression(*init->expression);
        }
    }else if(const auto* init = dynamic_cast<const assignment*>(&stmt)){
        std::cout<<"Assignment: "<<init->identifier;
        if(init->expression!=nullptr){
            visualize_expression(*init->expression);
        }
    }
}

void AST_visualizer::visualize_expression(const expr& express){
    if(const auto* expres = dynamic_cast<const binary_expression*>(&express)){
        visualize_expression(*expres->left);
        std::cout<<expres->operation;
        visualize_expression(*expres->right);
    }else if(const auto* expres = dynamic_cast<const integer_literal*>(&express)){
        std::cout<<expres->value;
    }else if(const auto* expres = dynamic_cast<const identifier*>(&express)){
        std::cout<<expres->str;
    }
}