#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "semantic.h"
#include "ir.h"

int main(int argc, char *argv[]) {
    if (argc < 2) { printf("Matumizi: ./minic <faili.mini>\n"); return 1; }
    
    FILE *f = fopen(argv[1], "rb");
    if (!f) { printf("Haiwezi kufungua %s\n", argv[1]); return 1; }
    
    fseek(f, 0, SEEK_END); long len = ftell(f); fseek(f, 0, SEEK_SET);
    char *src = malloc(len + 1);
    fread(src, 1, len, f); src[len] = '\0'; fclose(f);

    printf("--- Hatua ya 1: Uchambuzi wa Lexical ---\n");
    init_lexer(src);
    
    printf("--- Hatua ya 2: Uchambuzi wa Sarufi (AST) ---\n");
    Node *ast = parse_program();
    // print_ast(ast, 0); // Commented out to keep output clean, uncomment to see tree
    
    printf("--- Hatua ya 3: Uchambuzi wa Kimantiki ---\n");
    semantic_analysis(ast);
    
    printf("--- Hatua ya 4: Uzalishaji wa Kodi ya Kati (IR) ---\n");
    generate_ir(ast);
    
    free(src);
    return 0;
}
