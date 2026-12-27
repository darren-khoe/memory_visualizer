#include "environment.hpp"

class interpreter{
    private:
    void evaluate_statement(const statement& statements, environment& variables);
    Variable evaluate_expression(const expr& expression, environment& variables);
    Value convert_type(Type type, Value value);
    
    public:
    void evaluate_program(const std::vector<std::unique_ptr<statement>>& statements);
};