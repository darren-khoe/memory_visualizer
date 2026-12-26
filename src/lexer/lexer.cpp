#include "lexer.hpp"
#include <string>
#include <vector>
#include <cctype>
#include <iostream>
#include <stdexcept>

void lexer::ignore_single_comments(){
    current += 2;
    current_column += 2;
    while(current<src.size()){
        if(src[current] == '\n'){
            current++;
            start = current;
            current_line++;
            current_column = 1;
            break;
        }
        current++;
        current_column++;
    }
}

void lexer::ignore_multi_comments(){
    int first_column = current_column;
    int first_line = current_line;
    current += 2;
    current_column += 2;
    while(current<src.size()){
        if(src[current] == '\n'){
            current_line++;
            current_column = 1;
            current++;
        }else if(current+1<src.size() && src[current] == '*' && src[current+1] == '/'){
            current_column += 2;
            current += 2;
            start = current;
            return;
        }else{
            current++;
            current_column++;
        }
    }
    open = true;
    current_column = first_column;
    current_line = first_line;
}

void lexer::tokenize_identifier_keyword(){
    int first_column = current_column;
    while(current<src.size()){
        if(not (std::isalnum(static_cast<unsigned char>(src[current])) or src[current] == '_')){
            break;
        }
        current++;
        current_column++;
    }
    if(src.substr(start, current-start) == "int"){
        tokens.push_back({Token::INT, "int", current_line, first_column});
    }else if(src.substr(start, current-start) == "string"){
        tokens.push_back({Token::STRING, "string", current_line, first_column});
    }else if(src.substr(start, current-start) == "float"){
        tokens.push_back({Token::FLOAT, "float", current_line, first_column});
    }
    else{
        tokens.push_back({Token::IDENTIFIER, src.substr(start, current-start), current_line, first_column});
    }
    start = current;
}

void lexer::tokenize_number(){
    int first_column = current_column;
    bool isfloat = false;
    while(current<src.size()){
        if(!std::isdigit(static_cast<unsigned char>(src[current]))){
            if(src[current] == '.'){
                if(!isfloat){
                    isfloat = true;
                }else{
                    throw std::runtime_error("Extra dot");
                }
            }else{
                break;
            }
        }
        current++;
        current_column++;
    }
    if(isfloat){
        tokens.push_back({Token::FLOAT_LITERAL, src.substr(start, current-start), current_line, first_column});
    }else{
        tokens.push_back({Token::INTEGER_LITERAL, src.substr(start, current-start), current_line, first_column});
    }
    start = current;
}

void lexer::tokenize_string(){
    int first_column = current_column;
    while(current<src.size()){
        std::cout<<src[current];
        current++;
        current_column++;
        if(src[current] == '"'){
            current++;
            current_column++;
            break;
        }
    }
    tokens.push_back({Token::STRING_LITERAL, src.substr(start + 1, current-start-2), current_line, first_column});
    start = current;
}

std::vector<token_data> lexer::tokenize(){
    current = 0;
    current_line = 1;
    current_column = 1;
    open = false;
    tokens.clear();
    while(current<src.size()){
        if(src[current] == '+'){
            tokens.push_back({Token::PLUS, "+", current_line, current_column});
            current_column++;
            current++;
            start = current;
        }else if(src[current] == '-'){
            tokens.push_back({Token::MINUS, "-", current_line, current_column});
            current_column++;
            current++;
            start = current;
        }else if(src[current] == '*'){
            tokens.push_back({Token::STAR, "*", current_line, current_column});
            current_column++;
            current++;
            start = current;
        }else if(src[current] == '('){
            tokens.push_back({Token::LEFT_PAREN, "(", current_line, current_column});
            current_column++;
            current++;
            start = current;
        }else if(src[current] == ')'){
            tokens.push_back({Token::RIGHT_PAREN, ")", current_line, current_column});
            current_column++;
            current++;
            start = current;
        }else if(src[current] == ';'){
            tokens.push_back({Token::SEMICOLON, ";", current_line, current_column});
            current_column++;
            current++;
            start = current;
        }else if(src[current] == '='){
            if(current<src.size()-1 && src[current+1] == '='){
                tokens.push_back({Token::EQUALITY, "==", current_line, current_column});
                current_column += 2;
                current += 2;
            }else{
                tokens.push_back({Token::EQUAL, "=", current_line, current_column});
                current++;
                current_column++;
            }
            start = current;
        }else if(src[current] == '/'){
            if(current<src.size()-1 && src[current+1] == '/'){
                ignore_single_comments();
            }else if(current<src.size()-1 && src[current+1] == '*'){
                ignore_multi_comments();
                if(open){
                    tokens.clear();
                    tokens.push_back({Token::ERROR, "Open comment", current_line, current_column});
                    return tokens;
                }
            }else{
                tokens.push_back({Token::DIVISION, "/", current_line, current_column});
                current++;
                current_column++;
                start = current;
            }
        }else if(std::isspace(static_cast<unsigned char>(src[current]))){
            if(src[current] == '\t'){
                current_column = int((current_column-1)/4)*4 + 5;
            }else if(src[current] == ' '){
                current_column += 1;
            }else if(src[current] == '\n'){
                current_line++;
                current_column = 1;
            }
            current++;
            start = current;
        }else if(std::isdigit(static_cast<unsigned char>(src[current]))){
            tokenize_number();
        }else if(std::isalpha(static_cast<unsigned char>(src[current])) or src[current] == '_'){
            tokenize_identifier_keyword();
        }else if(src[current] == '"'){
            tokenize_string();
        }else{
            tokens.clear();
            tokens.push_back({Token::ERROR, "No", current_line, current_column});
            return tokens;
        }
    }
    tokens.push_back({Token::END_OF_FILE, "END_OF_FILE", current_line, current_column});
    return tokens;
}