#include "ast_renderer.hpp"
#include <algorithm>
#include <stdexcept>

VisualNode AST_renderer::convert_expression(const expr& expression){
    VisualNode node;
    if(const auto* express = dynamic_cast<const binary_expression*>(&expression)){
        node.children.push_back(convert_expression(*express->left));
        node.children.push_back(convert_expression(*express->right));
        node.label = std::string("Binary: ") + express->operation;
        return node;
    }else if(const auto* express = dynamic_cast<const integer_literal*>(&expression)){
        node.label = "Integer: " + std::to_string(express->value);
        return node;
    }else if(const auto* express = dynamic_cast<const identifier*>(&expression)){
        node.label = "Identifier: " + express->str;
        return node;
    }
    throw std::runtime_error("Unsupported expression node");
}

VisualNode AST_renderer::convert_statement(const statement& statements){
    VisualNode node;
    if(const auto* state = dynamic_cast<const initialization*>(&statements)){
        node.label = "Initialization: " + state->type + " " + state->identifier;
        node.children.push_back(convert_expression(*state->expression));
        return node;
    }else if(const auto* state = dynamic_cast<const assignment*>(&statements)){
        node.label = "Assignment: " + state->identifier;
        node.children.push_back(convert_expression(*state->expression));
        return node;
    }
    throw std::runtime_error("Unsupported statement node");
}

VisualNode AST_renderer::convert_program(const std::vector<std::unique_ptr<statement>>& statements){
    VisualNode node("Program");
    for(const auto& stmt: statements){
        node.children.push_back(convert_statement(*stmt));
    }
    return node;
}

float AST_renderer::calculate_subtree_width(const VisualNode& node){
    float sum = 0;
    if(node.children.empty()){
        return 140;
    }else{
        for(const auto& child: node.children){
            sum += calculate_subtree_width(child);
        }
        sum += (node.children.size()-1)*40;
    }
    return std::max(sum, 140.0f);
}

void AST_renderer::position_node(VisualNode& node, float x, float y){
    node.x = x;
    node.y = y;
    float left_x = x - calculate_subtree_width(node)/2;
    for(auto& child : node.children){
        float child_width = calculate_subtree_width(child);
        left_x += child_width/2;
        position_node(child, left_x, y + 100);
        left_x += 40;
    }
}