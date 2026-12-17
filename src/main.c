#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: ./minic <source_file.mini>\n");
        return 1;
    }

    // Read file into memory
    FILE* f = fopen(argv[1], "rb");
    if (!f) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }
    
    fseek(f, 0, SEEK_END);
    long length = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* source = malloc(length + 1);
    fread(source, 1, length, f);
    source[length] = '\0';
    fclose(f);

    // Initialize Lexer
    init_lexer(source);

    // Tokenize and print
    printf("--- Lexical Analysis Output ---\n");
    Token token = next_token();
    while (token.type != TOK_EOF) {
        printf("Token: %-12s | Value: %-10s | Line: %d\n", 
               token.type == TOK_NAMBA ? "NAMBA" :
               token.type == TOK_DESIMALI ? "DESIMALI" :
               token.type == TOK_ANDIKA ? "ANDIKA" :
               token.type == TOK_IDENT ? "IDENT" :
               token.type == TOK_INT_LIT ? "INT_LIT" :
               token.type == TOK_FLOAT_LIT ? "FLOAT_LIT" :
               token.type == TOK_ASSIGN ? "ASSIGN" :
               token.type == TOK_SEMI ? "SEMI" : "OTHER",
               token.value, token.line);
        token = next_token();
    }
    printf("-------------------------------\n");

    free(source);
    return 0;
}
