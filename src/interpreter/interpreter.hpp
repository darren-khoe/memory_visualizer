#pragma once
#include "environment.hpp"

class interpreter{
    private:
    void evaluate_statement(const statement& statements, environment& variables);
    Variable evaluate_expression(const expr& expression, environment& variables);
    Value convert_type(Type type, Value value);
    Value oper_value(const Value& value1, const Value& value2, char oper);
    environment variables;

    public:
    void evaluate_program(const std::vector<std::unique_ptr<statement>>& statements);
    const environment& get_environment() const{
        return variables;
    }
};