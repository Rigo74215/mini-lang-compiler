#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H
#include "lexer.h"

typedef struct Symbol {
    char name[100];
    TokenType type; // TOK_NAMBA or TOK_DESIMALI
    struct Symbol *next;
} Symbol;

void init_symbol_table(void);
Symbol* lookup_symbol(const char* name);
void insert_symbol(const char* name, TokenType type);

#endif
