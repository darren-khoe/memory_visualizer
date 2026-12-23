#include <string>
#include <vector>
#include "parser/parser.hpp"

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
    void position_node(VisualNode& node, float x, float y);
};
