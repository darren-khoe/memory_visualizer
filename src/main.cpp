#include <iostream>
#include <vector>
#include <string>
#include <cctype>

 enum class Token{
        INT, IDENTIFIER, INTEGER_LITERAL, EQUAL, EQUALITY, PLUS, MINUS, STAR, POWER, SEMICOLON, LEFT_PAREN, RIGHT_PAREN, END_OF_FILE
    };
struct token_data{
    Token type;
    std::string lexeme;
    int line;
    int column;
};

int main(){
    token_data current_token = {Token::INT, "", 1, 1};
    int current_line = 1;
    int current_column = 1;
    std::string src;
    std::vector<token_data> tokens;

    for(int i=0; i<src.size(); i++){
        char current = src[i];
        current_token.lexeme += current;
        if(current_token.lexeme == ""){
            current_token.line = current_line;
            current_token.column = current_column;
            if(std::isdigit(current)){
                current_token.type = Token::INTEGER_LITERAL;
            }else if(current == '+'){
                current_token.type = Token::PLUS;
                tokens.push_back(current_token);
                current_token.lexeme.clear();
            }else if(current == '-'){
                current_token.type = Token::MINUS;
                tokens.push_back(current_token);
                current_token.lexeme.clear();
            }else if(current == '*'){
                if(i+1<src.size() && src[i+1] == '*'){
                    current_token.type = Token::POWER;
                    i++;
                }else{
                    current_token.type = Token::STAR;
                }
                tokens.push_back(current_token);
                current_token.lexeme.clear();
            }else if(current == '('){
                current_token.type = Token::LEFT_PAREN;
                tokens.push_back(current_token);
                current_token.lexeme.clear();
            }else if(current = ')'){
                current_token.type = Token::RIGHT_PAREN;
                tokens.push_back(current_token);
                current_token.lexeme.clear();
            }
        }else{
            if(std::isdigit(current)){
                current_token.lexeme += current;
                if(src[i+1] == '+'||src[i+1] == '-'||src[i+1] == '*'){
                    if(current_token.type != Token::INTEGER_LITERAL){
                        current_token.type = Token::IDENTIFIER;
                    }
                    tokens.push_back(current_token);
                    current_token.lexeme.clear();
                }
            }else if(current == ' '){
                if(current_token.lexeme == "int"){
                    current_token.type = Token::INT;
                    tokens.push_back(current_token);
                }else if(current_token.type != Token::INTEGER_LITERAL){
                    current_token.type = Token::IDENTIFIER;
                }
                tokens.push_back(current_token);
                current_token.lexeme.clear();
            }
        }
    }
}