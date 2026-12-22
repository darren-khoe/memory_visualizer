#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <memory>
#include <utility>
#include <stdexcept>

#include <lexer.hpp>
#include <parser.hpp>
#include <expressions.hpp>
#include <statements.hpp>

int main(){
    lexer il;
    il.src = "int x;";
    std::vector<token_data> o = il.tokenize();
    Parser parser(o);
    for(int i=0; i<static_cast<int>(o.size()); i++){
    std::cout<<static_cast<int>(o[i].type)<<o[i].line<<o[i].column<<" "<<o[i].lexeme<<"\n";
    }
    std::vector<std::unique_ptr<statement>> parsed = parser.parse_program();
}