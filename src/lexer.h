#ifndef LEXER_H
#define LEXER_H

// 1. Define all possible Token Types
typedef enum {
    // Keywords
    TOK_NAMBA, TOK_DESIMALI, TOK_IKIWA, TOK_SIVYO, 
    TOK_WAKATI, TOK_ANDIKA, TOK_SOMA, TOK_KWELI, TOK_UONGO,
    
    // Literals & Identifiers
    TOK_IDENT, TOK_INT_LIT, TOK_FLOAT_LIT,
    
    // Operators
    TOK_PLUS, TOK_MINUS, TOK_MUL, TOK_DIV, TOK_ASSIGN,
    TOK_GT, TOK_LT, TOK_EQ, TOK_NEQ,
    
    // Delimiters
    TOK_LPAREN, TOK_RPAREN, TOK_LBRACE, TOK_RBRACE, TOK_SEMI,
    
    // Special
    TOK_EOF, TOK_ERROR
} TokenType;

// 2. Define the Token Structure
typedef struct {
    TokenType type;
    char value[100]; // The actual text (e.g., "namba", "x", "10")
    int line;        // Line number for error reporting
} Token;

// 3. Function to get the next token
Token next_token();

// 4. Function to initialize the lexer with source code
void init_lexer(const char* source_code);

#endif
