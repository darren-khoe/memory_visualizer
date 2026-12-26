#pragma once
#include <string>
#include <vector>

enum class Token{
    ERROR, INT, IDENTIFIER, INTEGER_LITERAL, EQUAL, EQUALITY, PLUS, MINUS, STAR, DIVISION, SEMICOLON, LEFT_PAREN, RIGHT_PAREN, END_OF_FILE, STRING, STRING_LITERAL, FLOAT, FLOAT_LITERAL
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

    void ignore_single_comments();
    void ignore_multi_comments();
    void tokenize_identifier_keyword();
    void tokenize_number();
    void tokenize_string();
    std::vector<token_data> tokenize();
};