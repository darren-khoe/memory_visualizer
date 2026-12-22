#pragma once

#include <memory>
#include <vector>
#include "expressions.hpp"
#include "statements.hpp"

class AST_visualizer{
    public:
    void visualize(const std::vector<std::unique_ptr<statement>>& statements);
    private:
    void visualize_statement(const statement& stmt);
    void visualize_expression(const expr& express);
};