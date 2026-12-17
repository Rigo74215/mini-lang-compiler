#include "lexer.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static const char* source;
static int pos = 0;
static int line = 1;

void init_lexer(const char* src) {
    source = src;
    pos = 0;
    line = 1;
}

static char current_char() {
    return source[pos];
}

static char advance() {
    char c = source[pos];
    pos++;
    if (c == '\n') line++;
    return c;
}

static Token make_token(TokenType type, const char* value) {
    Token token;
    token.type = type;
    token.line = line;
    strncpy(token.value, value, 99);
    token.value[99] = '\0';
    return token;
}

static Token check_keyword(const char* word) {
    if (strcmp(word, "namba") == 0) return make_token(TOK_NAMBA, word);
    if (strcmp(word, "desimali") == 0) return make_token(TOK_DESIMALI, word);
    if (strcmp(word, "ikiwa") == 0) return make_token(TOK_IKIWA, word);
    if (strcmp(word, "sivyo") == 0) return make_token(TOK_SIVYO, word);
    if (strcmp(word, "wakati") == 0) return make_token(TOK_WAKATI, word);
    if (strcmp(word, "andika") == 0) return make_token(TOK_ANDIKA, word);
    if (strcmp(word, "soma") == 0) return make_token(TOK_SOMA, word);
    if (strcmp(word, "kweli") == 0) return make_token(TOK_KWELI, word);
    if (strcmp(word, "uongo") == 0) return make_token(TOK_UONGO, word);
    
    // If not a keyword, it's an identifier
    return make_token(TOK_IDENT, word);
}

Token next_token() {
    // Skip whitespace
    while (isspace(current_char())) {
        advance();
    }

    if (current_char() == '\0') {
        return make_token(TOK_EOF, "EOF");
    }

    char start_char = current_char();
    int start_pos = pos;

    // Check for Identifiers and Keywords
    if (isalpha(start_char) || start_char == '_') {
        while (isalnum(current_char()) || current_char() == '_') {
            advance();
        }
        char word[100];
        int len = pos - start_pos;
        strncpy(word, &source[start_pos], len);
        word[len] = '\0';
        return check_keyword(word);
    }

    // Check for Numbers (Int and Float)
    if (isdigit(start_char)) {
        int is_float = 0;
        while (isdigit(current_char())) {
            advance();
        }
        if (current_char() == '.') {
            is_float = 1;
            advance(); // skip '.'
            while (isdigit(current_char())) {
                advance();
            }
        }
        char num[100];
        int len = pos - start_pos;
        strncpy(num, &source[start_pos], len);
        num[len] = '\0';
        return make_token(is_float ? TOK_FLOAT_LIT : TOK_INT_LIT, num);
    }

    // Check for Operators and Delimiters
    advance(); // consume the character
    switch (start_char) {
        case '+': return make_token(TOK_PLUS, "+");
        case '-': return make_token(TOK_MINUS, "-");
        case '*': return make_token(TOK_MUL, "*");
        case '/': return make_token(TOK_DIV, "/");
        case '=': 
            if (current_char() == '=') { advance(); return make_token(TOK_EQ, "=="); }
            return make_token(TOK_ASSIGN, "=");
        case '>': return make_token(TOK_GT, ">");
        case '<': return make_token(TOK_LT, "<");
        case '!':
            if (current_char() == '=') { advance(); return make_token(TOK_NEQ, "!="); }
            return make_token(TOK_ERROR, "!");
        case '(': return make_token(TOK_LPAREN, "(");
        case ')': return make_token(TOK_RPAREN, ")");
        case '{': return make_token(TOK_LBRACE, "{");
        case '}': return make_token(TOK_RBRACE, "}");
        case ';': return make_token(TOK_SEMI, ";");
        default:
            return make_token(TOK_ERROR, &start_char);
    }
}
