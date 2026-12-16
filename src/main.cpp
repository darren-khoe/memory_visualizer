#include <iostream>
#include <vector>
#include <string>
#include <cctype>

enum class Token{
    ERROR, INT, IDENTIFIER, INTEGER_LITERAL, EQUAL, EQUALITY, PLUS, MINUS, STAR, POWER, SEMICOLON, LEFT_PAREN, RIGHT_PAREN, END_OF_FILE
};
struct token_data{
    Token type;
    std::string lexeme;
    int line;
    int column;
};

class lexer{
    public:
    size_t current = 0;
    size_t start = 0;
    int current_line = 1;
    int current_column = 1;
    std::string src;
    std::vector<token_data> tokens;
    
    void tokenize_number(){
        int first_column = current_column;
        while(current<src.size()){
            current++;
            current_column++;
            if(std::isdigit(static_cast<unsigned char>(src[current]))){
            }else{
                break;
            }
        }
        tokens.push_back({Token::INTEGER_LITERAL, src.substr(start, current-start), current_line, first_column});
        start = current;
    }

    std::vector<token_data> tokenize(){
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
            }else if(std::isspace(static_cast<unsigned char>(src[current]))){
                if(src[current] == '\t'){
                    current_column = int((current_column-1)/4)*4 + 6;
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
            }else{
                tokens.clear();
                tokens.push_back({Token::ERROR, "No", current_line, current_column});
                return tokens;
            }
        }
        return tokens;
    }
};

int main(){
    lexer il;
    il.src = "123+\n4_56";
    std::vector<token_data> o = il.tokenize();
    for(int i=0; i<static_cast<int>(o.size()); i++){
    std::cout<<static_cast<int>(o[i].type)<<o[i].line<<o[i].column<<" "<<o[i].lexeme<<"\n";
    }
    return 0;
}