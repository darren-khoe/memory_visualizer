#include "parser.hpp"
#include <utility>
#include <iostream>
#include <stdexcept>

Parser::Parser(const std::vector<token_data>& token):
tokens(token){}

const token_data& Parser::peek() const{
    return tokens.at(current);
}

bool Parser::check(Token typel) const{
    return peek().type == typel;
}

const token_data& Parser::advance(){
    const token_data& token = peek();
    if(!check(Token::END_OF_FILE)){
        current++;
    }
    return token;
}

std::unique_ptr<expr> Parser::parse_factor(){
    if(check(Token::STRING_LITERAL)){
        const token_data& token = advance();
        return std::make_unique<string_literal>(token.lexeme);
    }else if(check(Token::INTEGER_LITERAL)){
        const token_data& token = advance();
        return std::make_unique<integer_literal>(std::stoi(token.lexeme));
    }else if(check(Token::IDENTIFIER)){
        const token_data& token = advance();
        return std::make_unique<identifier>(token.lexeme);
    }else if(check(Token::FLOAT_LITERAL)){
        const token_data& token = advance();
        return std::make_unique<float_literal>(std::stof(token.lexeme));
    }else if(check(Token::LEFT_PAREN)){
        advance();
        std::unique_ptr<expr> express = parse_expression();
        if(check(Token::RIGHT_PAREN)){
            advance();
            return express;
        }
    }
    throw std::runtime_error("Syntax Error f");
}

std::unique_ptr<expr> Parser::parse_term(){
    std::unique_ptr<expr> left = parse_factor();
    std::unique_ptr<expr> right;
    while(check(Token::STAR) || check(Token::DIVISION)){
        char oper = advance().lexeme[0];
        right = parse_factor();
        std::unique_ptr<expr> express = std::make_unique<binary_expression>(oper, std::move(left), std::move(right));
        left = std::move(express);
    }
    return left;
}

std::unique_ptr<expr> Parser::parse_expression(){
    std::unique_ptr<expr> left = parse_term();
    std::unique_ptr<expr> right;
    while(check(Token::PLUS) || check(Token::MINUS)){
        char oper = advance().lexeme[0];
        right = parse_term();
        std::unique_ptr<expr> express = std::make_unique<binary_expression>(oper, std::move(left), std::move(right));
        left = std::move(express);
    }
    return left;
}

std::unique_ptr<statement> Parser::parse_initialization(){
    Type type = string_to_type(advance().lexeme);
    if(check(Token::IDENTIFIER)){
        std::string name = advance().lexeme;
        std::unique_ptr<expr> express;
        if(check(Token::EQUAL)){
            advance();
            express = parse_expression();
        }
        if(check(Token::SEMICOLON)){
            advance();
            return std::make_unique<initialization>(type, name, std::move(express));
        }
    }
    throw std::runtime_error("Syntax Error i");
}

std::unique_ptr<statement> Parser::parse_assignment(){
    std::string name = advance().lexeme;
    if(check(Token::EQUAL)){
        advance();
        std::unique_ptr<expr> express = parse_expression();
        if(check(Token::SEMICOLON)){
            advance();
            return std::make_unique<assignment>(name, std::move(express));
        }
    }
    throw std::runtime_error("Syntax Error a");
}

std::unique_ptr<statement> Parser::parse_statement(){
    if(check(Token::INT) || check(Token::STRING) || check(Token::FLOAT)){
        return parse_initialization();
    }else if(check(Token::IDENTIFIER)){
        return parse_assignment();
    }
    throw std::runtime_error("Syntax Error s");
}

std::vector<std::unique_ptr<statement>> Parser::parse_program(){
    std::vector<std::unique_ptr<statement>> statements;
    while(!check(Token::END_OF_FILE)){
        statements.push_back(parse_statement());
    }
    return statements;
}
