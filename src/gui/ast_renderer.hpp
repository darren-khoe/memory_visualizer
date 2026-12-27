#pragma once
#include <string>
#include <vector>
#include "parser/parser.hpp"
#include "imgui.h"
#include "type/type.hpp"

struct VisualNode{
    std::string label;
    float x = 0.0f;
    float y = 0.0f;
    std::vector<VisualNode> children;
};

class AST_renderer{
    private:
    VisualNode convert_statement(const statement& stmt);
    VisualNode convert_expression(const expr& expression);
    
    public:
    VisualNode convert_program(const std::vector<std::unique_ptr<statement>>& statements);

    float calculate_subtree_width(const VisualNode& node);

    float calculate_subtree_depth(const VisualNode& node, float depth, float max_depth);

    void position_node(VisualNode& node, float x, float y);

    VisualNode build_tree(const std::vector<std::unique_ptr<statement>>& statements);

    void draw_tree(const VisualNode& node, ImDrawList* draw_list, ImVec2 origin, const float node_width, const float node_height);

    void draw_node(const VisualNode& node, ImDrawList* draw_list, ImVec2 origin, const float node_width, const float node_height);

    void draw_edge(const VisualNode& node, ImDrawList* draw_list, ImVec2 origin, const float node_height);

    ImVec2 to_screen_coordinates(const VisualNode& node, ImVec2 origin);
};
