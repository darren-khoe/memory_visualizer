#include <iostream>
#include <vector>
#include <string>
#include <cctype>

enum class Token{
    ERROR, INT, IDENTIFIER, INTEGER_LITERAL, EQUAL, EQUALITY, PLUS, MINUS, STAR, DIVISION, SEMICOLON, LEFT_PAREN, RIGHT_PAREN, END_OF_FILE
};
struct token_data{
    Token type;
    std::string lexeme;
    int line;
    int column;
};

class lexer{
    public:
    bool open = false;
    size_t current = 0;
    size_t start = 0;
    int current_line = 1;
    int current_column = 1;
    std::string src;
    std::vector<token_data> tokens;

    void ignore_single_comments(){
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

    void ignore_multi_comments(){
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

    void tokenize_identifier_keyword(){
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
        }else{
            tokens.push_back({Token::IDENTIFIER, src.substr(start, current-start), current_line, first_column});
        }
        start = current;
    }

    void tokenize_number(){
        int first_column = current_column;
        while(current<src.size()){
            if(not std::isdigit(static_cast<unsigned char>(src[current]))){
                break;
            }
            current++;
            current_column++;
        }
        tokens.push_back({Token::INTEGER_LITERAL, src.substr(start, current-start), current_line, first_column});
        start = current;
    }

    std::vector<token_data> tokenize(){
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
            }else{
                tokens.clear();
                tokens.push_back({Token::ERROR, "No", current_line, current_column});
                return tokens;
            }
        }
        tokens.push_back({Token::END_OF_FILE, "END_OF_FILE", current_line, current_column});
        return tokens;
    }
};

int main(){
    lexer il;
    il.src = "/* sdb\njkd */ int x = 10";
    std::vector<token_data> o = il.tokenize();
    for(int i=0; i<static_cast<int>(o.size()); i++){
    std::cout<<static_cast<int>(o[i].type)<<o[i].line<<o[i].column<<" "<<o[i].lexeme<<"\n";
    }
}