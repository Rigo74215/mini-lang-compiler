#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"
#include "ast.h"

int main(int argc, char *argv[]) {
    if (argc < 2) { printf("Usage: ./minic <file.mini>\n"); return 1; }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { printf("Cannot open %s\n", argv[1]); return 1; }
    fseek(f, 0, SEEK_END); long len = ftell(f); fseek(f, 0, SEEK_SET);
    char *src = malloc(len + 1);
    fread(src, 1, len, f); src[len] = '\0'; fclose(f);

    init_lexer(src);
    Node *ast = parse_program();
    printf("--- Abstract Syntax Tree ---\n");
    print_ast(ast, 0);
    printf("----------------------------\n");
    free(src);
    return 0;
}
