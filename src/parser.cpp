#pragma once

#include <lexer.hpp>
#include <parser.hpp>
#include <expressions.hpp>
#include <statements.hpp>
#include <memory>
#include <string>
#include <utility>
#include <stdexcept>
#include <vector>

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
    if(check(Token::INTEGER_LITERAL)){
        const token_data& token = advance();
        return std::make_unique<integer_literal>(std::stoi(token.lexeme));
    }else if(check(Token::IDENTIFIER)){
        const token_data& token = advance();
        return std::make_unique<identifier>(token.lexeme);
    }else if(check(Token::LEFT_PAREN)){
        advance();
        std::unique_ptr<expr> express = parse_expression();
        if(check(Token::RIGHT_PAREN)){
            advance();
            return express;
        }
    }
    throw std::runtime_error("Syntax Error");
    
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
    advance();
    if(check(Token::IDENTIFIER)){
        std::string name = advance().lexeme;
        std::unique_ptr<expr> express;
        if(check(Token::EQUAL)){
            express = parse_expression();
        }
        if(check(Token::SEMICOLON)){
            advance();
            return std::make_unique<initialization>("int", name, std::move(express));
        }
    }
    throw std::runtime_error("Syntax Error");
}

std::unique_ptr<statement> Parser::parse_assignment(){
    std::string name = advance().lexeme;
    if(check(Token::EQUAL)){
        std::unique_ptr<expr> express = parse_expression();
        if(check(Token::SEMICOLON)){
            advance();
            return std::make_unique<assignment>(name, std::move(express));
        }
    }
    throw std::runtime_error("Syntax Error");
}

std::unique_ptr<statement> Parser::parse_statement(){
    if(check(Token::INT)){
        return parse_initialization();
    }else if(check(Token::IDENTIFIER)){
        return parse_assignment();
    }
    throw std::runtime_error("Syntax Error");
}

std::vector<std::unique_ptr<statement>> Parser::parse_program(){
    std::vector<std::unique_ptr<statement>> statements;
    while(!check(Token::END_OF_FILE)){
        statements.push_back(parse_statement());
    }
    return statements;
}
