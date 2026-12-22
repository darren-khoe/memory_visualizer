#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <memory>
#include <utility>
#include <stdexcept>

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
        if(!check(Token::END_OF_FILE)){
            current++;
        }
        return token;
    }

    std::unique_ptr<expr> parse_factor(){
        if(check(Token::INTEGER_LITERAL)){
            const token_data& token = advance();
            std::cout<<std::stoi(token.lexeme);
            return std::make_unique<integer_literal>(std::stoi(token.lexeme));
        }else if(check(Token::IDENTIFIER)){
            const token_data& token = advance();
            std::cout<<token.lexeme;
            return std::make_unique<identifier>(token.lexeme);
        }else if(check(Token::LEFT_PAREN)){
            advance();
            std::unique_ptr<expr> express = parse_expression();
            if(check(Token::RIGHT_PAREN)){
                advance();
                return express;
            }
        }
        throw std::runtime_error("Syntax Error factor");
    }

    std::unique_ptr<expr> parse_term(){
        std::unique_ptr<expr> left = parse_factor();
        std::unique_ptr<expr> right;
        while(check(Token::STAR) || check(Token::DIVISION)){
            char oper = advance().lexeme[0];
            std::cout<<oper;
            right = parse_factor();
            std::unique_ptr<expr> express = std::make_unique<binary_expression>(oper, std::move(left), std::move(right));
            left = std::move(express);
        }
        return left;
    }

    std::unique_ptr<expr> parse_expression(){
        std::unique_ptr<expr> left = parse_term();
        std::unique_ptr<expr> right;
        while(check(Token::PLUS) || check(Token::MINUS)){
            char oper = advance().lexeme[0];
            std::cout<<oper;
            right = parse_term();
            std::unique_ptr<expr> express = std::make_unique<binary_expression>(oper, std::move(left), std::move(right));
            left = std::move(express);
        }
        return left;
    }

    std::unique_ptr<statement> parse_initialization(){
        advance();
        if(check(Token::IDENTIFIER)){
            std::string name = advance().lexeme;
            std::unique_ptr<expr> express;
            if(check(Token::EQUAL)){
                advance();
                express = parse_expression();
            }
            if(check(Token::SEMICOLON)){
                advance();
                return std::make_unique<initialization>("int", name, std::move(express));
            }
        }
        throw std::runtime_error("Syntax Error initialization");
    }

    std::unique_ptr<statement> parse_assignment(){
        std::string name = advance().lexeme;
        if(check(Token::EQUAL)){
            std::unique_ptr<expr> express = parse_expression();
            if(check(Token::SEMICOLON)){
                advance();
                return std::make_unique<assignment>(name, std::move(express));
            }
        }
        throw std::runtime_error("Syntax Error assignment");
    }

    std::unique_ptr<statement> parse_statement(){
        if(check(Token::INT)){
            return parse_initialization();
        }else if(check(Token::IDENTIFIER)){
            return parse_assignment();
        }
        throw std::runtime_error("Syntax Error statement");
    }

    std::vector<std::unique_ptr<statement>> parse_program(){
        std::vector<std::unique_ptr<statement>> statements;
        while(!check(Token::END_OF_FILE)){
            statements.push_back(parse_statement());
        }
        return statements;
    }
};

void traverse_expression(std::unique_ptr<expr>& expression){
    if(auto* express = dynamic_cast<binary_expression*>(expression.get())){
        std::cout<<express->operation;
        traverse_expression(express->left);
        traverse_expression(express->right);
    }else if(auto* express = dynamic_cast<integer_literal*>(expression.get())){
        std::cout<<express->value;
    }else if(auto* express = dynamic_cast<identifier*>(expression.get())){
        std::cout<<express->str;
    }
}

void traverse_statement(std::unique_ptr<statement>& statements){
    if(auto* init = dynamic_cast<initialization*>(statements.get())){
        std::cout<<init->type;
        std::cout<<init->identifier;
        traverse_expression(init->expression);
    }else if(auto* assign = dynamic_cast<assignment*>(statements.get())){
        std::cout<<assign->identifier;
        traverse_expression(assign->expression);
    }
}

int main(){
    lexer il;
    il.src = "int x = 10*5+(2/6);";
    std::vector<token_data> o = il.tokenize();
    Parser parser(o);
    for(int i=0; i<static_cast<int>(o.size()); i++){
    std::cout<<static_cast<int>(o[i].type)<<o[i].line<<o[i].column<<" "<<o[i].lexeme<<"\n";
    }
    std::vector<std::unique_ptr<statement>> parsed = parser.parse_program();
}