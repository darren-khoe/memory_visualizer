#pragma once

#include <memory>
#include <string>
#include <utility>
#include <stdexcept>
#include <vector>

enum class Token{
    ERROR, INT, IDENTIFIER, INTEGER_LITERAL, EQUAL, EQUALITY, PLUS, MINUS, STAR, DIVISION, SEMICOLON, LEFT_PAREN, RIGHT_PAREN, END_OF_FILE
};
struct token_data{
    Token type;
    std::string lexeme;
    int line;
    int column;
};

std::vector<std::string> tokens;
size_t current;

class expr{
    public:
    virtual ~expr() = default;
};

class integer_literal : public expr{
    public:
    int value;

    integer_literal(int val):
    value(val){}
};

class identifier : public expr{
    public:
    std::string str;

    identifier(std::string st):
    str(st){}
};

class binary_expression : public expr{
    public:
    char operation;
    std::unique_ptr<expr> left;
    std::unique_ptr<expr> right;

    binary_expression(char op, std::unique_ptr<expr> leftl, std::unique_ptr<expr> rightl):
    operation(op), left(std::move(leftl)), right(std::move(rightl)){}
};

class statement{
    public:
    virtual ~statement() = default;
};

class initialization: public statement{
    public:
    std::string type;
    std::string identifier;
    std::unique_ptr<expr> expression;

    initialization(std::string typel, std::string identifierl, std::unique_ptr<expr> init):
    type(typel), identifier(identifierl), expression(std::move(init)){}
};

class assignment: public statement{
    public:
    std::string identifier;
    std::unique_ptr<expr> expression;

    assignment(std::string init, std::unique_ptr<expr>express):
    identifier(init), expression(std::move(express)){}
};

class Parser{
    private:
    const std::vector<token_data>& tokens;
    size_t current = 0;

    public:

    Parser(const std::vector<token_data>& tokenn):
    tokens(tokenn){}

    const token_data& peek() const{
        return tokens.at(current);
    }

    bool check(Token typel) const{
        return peek().type == typel;
    }

    const token_data& advance(){
        const token_data& token = peek();
        if(check(Token::END_OF_FILE)){
            throw;
        }
        current++;
        return token;
    }

    std::unique_ptr<expr> parse_factor(){
        advance();
        if(check(Token::INTEGER_LITERAL)){
            return std::make_unique<integer_literal>(std::stoi(peek().lexeme));
        }else if(check(Token::IDENTIFIER)){
            return std::make_unique<identifier>(peek().lexeme);
        }else if(check(Token::LEFT_PAREN)){
            std::unique_ptr<expr> express = parse_expression();
            if(check(Token::RIGHT_PAREN)){
                return express;
            }
        }else{
            throw std::runtime_error("Syntax Error");
        }
    }

    std::unique_ptr<expr> parse_term(){
        std::unique_ptr<expr> left = parse_factor();
        std::unique_ptr<expr> right;
        advance();
        while(check(Token::STAR) || check(Token::DIVISION)){
            char oper = peek().lexeme[0];
            right = parse_factor();
            std::unique_ptr<expr> express = std::make_unique<binary_expression>(oper, std::move(left), std::move(right));
            left = std::move(express);
        }
        return left;
    }

    std::unique_ptr<expr> parse_expression(){
        std::unique_ptr<expr> left = parse_term();
        std::unique_ptr<expr> right;
        advance();
        while(check(Token::PLUS) || check(Token::MINUS)){
            char oper = peek().lexeme[0];
            right = parse_term();
            std::unique_ptr<expr> express = std::make_unique<binary_expression>(oper, std::move(left), std::move(right));
            left = std::move(express);
            advance();
        }
        return left;
    }

    std::unique_ptr<statement> parse_initialization(){
        advance();
        std::string name = advance().lexeme;
        if(check(Token::IDENTIFIER)){
            advance();
            if(check(Token::EQUAL)){
                std::unique_ptr<expr> express = parse_expression();
                if(check(Token::SEMICOLON)){
                    return std::make_unique<initialization>("int", name, std::move(express));
                }
            }
        }
        throw std::runtime_error("Syntax Error");
    }

    std::unique_ptr<statement> parse_assignment(){
        advance();
        std::string name = advance().lexeme;
        if(check(Token::EQUAL)){
            std::unique_ptr<expr> express = parse_expression();
            if(check(Token::SEMICOLON)){
                return std::make_unique<assignment>(name, std::move(express));
            }
        }
        throw std::runtime_error("Syntax Error");
    }

    std::unique_ptr<statement> parse_statement(){
        if(check(Token::INT)){
            return parse_initialization();
        }else if(check(Token::IDENTIFIER)){
            return parse_assignment();
        }
    }

    std::vector<std::unique_ptr<statement>> parse_program(){
        std::vector<std::unique_ptr<statement>> statements;
        while(!check(Token::END_OF_FILE)){
            statements.push_back(parse_statement());
        }
        return statements;
    }
};
