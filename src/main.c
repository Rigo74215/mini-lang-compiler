#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "semantic.h"
#include "ir.h"
#include "optimizer.h"

int main(int argc, char *argv[]) {
    if (argc < 2) { printf("Matumizi: ./minic <faili.mini>\n"); return 1; }
    
    FILE *f = fopen(argv[1], "rb");
    if (!f) { printf("Haiwezi kufungua %s\n", argv[1]); return 1; }
    
    fseek(f, 0, SEEK_END); long len = ftell(f); fseek(f, 0, SEEK_SET);
    char *src = malloc(len + 1);
    fread(src, 1, len, f); src[len] = '\0'; fclose(f);

    printf("--- Hatua ya 1: Lexical ---\n");
    init_lexer(src);
    
    printf("--- Hatua ya 2: Syntax (AST) ---\n");
    Node *ast = parse_program();
    
    printf("--- Hatua ya 3: Semantic ---\n");
    semantic_analysis(ast);
    
    printf("\n--- Hatua ya 4: Original IR (Kabla ya Uboreshaji) ---\n");
    generate_ir(ast);
    
    printf("\n--- Hatua ya 5: Optimization ---\n");
    optimize_ast(ast);
    
    printf("\n--- Hatua ya 6: Optimized IR (Baada ya Uboreshaji) ---\n");
    generate_ir(ast);
    
    free(src);
    return 0;
}
