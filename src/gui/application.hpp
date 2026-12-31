#pragma once

#include "lexer/lexer.hpp"
#include "parser/parser.hpp"
#include "ast_renderer.hpp"
#include "semantic_analyser/semantic_analyser.hpp"
#include "interpreter/environment.hpp"

class Application{
    private:
    std::string status = "Waiting for input";
    std::string source_code = "int x = 10;\nint y = x + 5;";
    std::vector<std::unique_ptr<statement>> parsed;
    VisualNode tree;
    AST_renderer renderer;
    semantic_analyser semantic;
    interpreter interpret;

    public:
    void get_source_code(const std::string& source){
        source_code = source;
    }

    void process_source_code(){
        try{
        lexer l;
        l.src = source_code;
        auto tokens = l.tokenize();
        Parser p(tokens);
        parsed = p.parse_program();
        semantic.analyse_program(parsed);
        tree = renderer.build_tree(parsed);
        interpret.evaluate_program(parsed);
        status = "AST Generated";
        }catch(const std::exception& e){
            status = e.what();
            tree.label = "";
        }
    }

    const VisualNode& get_tree() const{
        return tree;
    }

    const std::string& get_status() const{
        return status;
    }

    const std::string value_to_string(const Value& value){
        return std::visit([](const auto& val)->std::string{
            using va = std::decay_t<decltype(val)>;
            if constexpr(std::is_same_v<va, std::string>){
                return val;
            }else{
                return std::to_string(val);
            }
        }, value);
    }

    const std::unordered_map<std::string, Variable>& get_environment(){
        return interpret.get_enviroment().data;
    }
};