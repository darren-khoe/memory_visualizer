#include "ast_renderer.hpp"
#include <algorithm>
#include <stdexcept>
#include <iostream>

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
    }else if(const auto* express = dynamic_cast<const string_literal*>(&expression)){
        node.label = "String: " + express->str;
        return node;
    }else if(const auto* express = dynamic_cast<const identifier*>(&expression)){
        node.label = "Identifier: " + express->str;
        return node;
    }else if(const auto* express = dynamic_cast<const float_literal*>(&expression)){
        node.label = "Float: " + std::to_string(express->value);
        return node;
    }
    throw std::runtime_error("Unsupported expression node");
}

VisualNode AST_renderer::convert_statement(const statement& statements){
    VisualNode node;
    if(const auto* state = dynamic_cast<const initialization*>(&statements)){
        node.label = "Initialization: " + type_to_string(state->type) + " " + state->identifier;
        if(state->expression!=nullptr){
            node.children.push_back(convert_expression(*state->expression));
        }
        return node;
    }else if(const auto* state = dynamic_cast<const assignment*>(&statements)){
        node.label = "Assignment: " + state->identifier;
        node.children.push_back(convert_expression(*state->expression));
        return node;
    }
    throw std::runtime_error("Unsupported statement node");
}

VisualNode AST_renderer::convert_program(const std::vector<std::unique_ptr<statement>>& statements){
    VisualNode node;
    node.label = "Program";
    for(const auto& stmt: statements){
        node.children.push_back(convert_statement(*stmt));
    }
    return node;
}

float AST_renderer::calculate_subtree_width(const VisualNode& node){
    float sum = 0;
    if(node.children.empty()){
        return 140.0f;
    }else{
        for(const auto& child: node.children){
            sum += calculate_subtree_width(child);
        }
        sum += (node.children.size()-1)*40;
    }
    return std::max(sum, 140.0f);
}

float AST_renderer::calculate_subtree_depth(const VisualNode& node, float depth, float max_depth){
    float max_dept;
    if(node.children.empty()){
        if(depth>max_depth){
            return depth;
        }else{
            return max_depth;
        }
    }else{
        for(const auto& child: node.children){
            max_dept = calculate_subtree_depth(child, depth + 1, max_depth);
            if(max_dept>max_depth){
                max_depth = max_dept;
            }
        }
    }
    return max_dept;
}

void AST_renderer::position_node(VisualNode& node, float x, float y){
    node.x = x;
    node.y = y;
    float left_x = x - calculate_subtree_width(node)/2;
    for(auto& child : node.children){
        float child_width = calculate_subtree_width(child);
        left_x += child_width/2;
        position_node(child, left_x, y + 100);
        left_x += 40 + child_width/2;
    }
}

VisualNode AST_renderer::build_tree(const std::vector<std::unique_ptr<statement>>& statements){
    VisualNode root = convert_program(statements);
    position_node(root, 0.0f, 0.0f);
    return root;
}

ImVec2 AST_renderer::to_screen_coordinates(const VisualNode& node, ImVec2 origin){
    return ImVec2(node.x + origin.x, node.y + origin.y);
}

void AST_renderer::draw_tree(const VisualNode& node, ImDrawList* draw_list, ImVec2 origin, const float node_width, const float node_height){
    draw_edge(node, draw_list, origin, node_height);
    draw_node(node, draw_list, origin, node_width, node_height);
}

void AST_renderer::draw_node(const VisualNode& node, ImDrawList* draw_list, ImVec2 origin, const float node_width, const float node_height){
    ImVec2 screen_pos(to_screen_coordinates(node, origin));
    ImVec2 top_left(screen_pos.x - node_width/2, screen_pos.y - node_height/2);
    ImVec2 bottom_right(screen_pos.x + node_width/2, screen_pos.y + node_height/2);
    draw_list->AddRectFilled(top_left, bottom_right, IM_COL32(60, 100, 180, 255));
    ImVec2 text_size = ImGui::CalcTextSize(node.label.c_str());
    ImVec2 text_position(screen_pos.x - text_size.x/2, screen_pos.y - text_size.y/2);
    draw_list->AddText(text_position, IM_COL32(255, 255, 255, 255), node.label.c_str());
    for(const auto& child:node.children){
        draw_node(child, draw_list, origin, node_width, node_height);
    }
}

void AST_renderer::draw_edge(const VisualNode& node, ImDrawList* draw_list, ImVec2 origin, const float node_height){
    ImVec2 parent_pos = to_screen_coordinates(node, origin);
    for(const auto& child:node.children){
        ImVec2 child_pos = to_screen_coordinates(child, origin);
        ImVec2 start(parent_pos.x, parent_pos.y + node_height/2);
        ImVec2 end(child_pos.x, child_pos.y - node_height/2);
        draw_list->AddLine(start, end, IM_COL32(150, 150, 150, 255), 2.0f);
        draw_edge(child, draw_list, origin, node_height);
    }
}