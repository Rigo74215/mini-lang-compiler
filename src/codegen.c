#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE* asm_file;
static int label_id = 0;

// Helper to generate code for a math expression, result ends up in EAX
static void gen_expr(Node* n) {
    if (!n) return;

    if (n->type == AST_NUMBER) {
        fprintf(asm_file, "    mov eax, %s\n", n->value);
    } 
    else if (n->type == AST_IDENT) {
        fprintf(asm_file, "    mov eax, [%s]\n", n->value);
    } 
    else if (n->type == AST_BINOP) {
        // We only do math here. Comparisons are handled in gen_stmt for if/while.
        if (n->op == TOK_PLUS || n->op == TOK_MINUS || n->op == TOK_MUL || n->op == TOK_DIV) {
            gen_expr(n->left);
            fprintf(asm_file, "    push eax\n"); 
            gen_expr(n->right);
            fprintf(asm_file, "    mov ebx, eax\n"); 
            fprintf(asm_file, "    pop eax\n");      
            
            switch (n->op) {
                case TOK_PLUS:  fprintf(asm_file, "    add eax, ebx\n"); break;
                case TOK_MINUS: fprintf(asm_file, "    sub eax, ebx\n"); break;
                case TOK_MUL:   fprintf(asm_file, "    imul ebx\n"); break; 
                case TOK_DIV:   fprintf(asm_file, "    cdq\n    idiv ebx\n"); break; 
                default: break;
            }
        }
    }
}

static void gen_stmt(Node* n) {
    if (!n) return;

    if (n->type == AST_ASSIGN) {
        gen_expr(n->right);
        fprintf(asm_file, "    mov [%s], eax\n", n->left->value);
    } 
    else if (n->type == AST_WRITE) {
        gen_expr(n->right);
        fprintf(asm_file, "    push eax\n");
        fprintf(asm_file, "    push fmt_int\n");
        fprintf(asm_file, "    call printf\n");
        fprintf(asm_file, "    add esp, 8\n"); 
    }
    else if (n->type == AST_IF) {
        char L1[20], L2[20];
        sprintf(L1, "L%d", label_id++);
        sprintf(L2, "L%d", label_id++);
        
        Node* cond = n->left; // The condition (e.g., x > 3)
        
        // Evaluate condition manually
        gen_expr(cond->left);
        fprintf(asm_file, "    push eax\n");
        gen_expr(cond->right);
        fprintf(asm_file, "    mov ebx, eax\n");
        fprintf(asm_file, "    pop eax\n");
        fprintf(asm_file, "    cmp eax, ebx\n");
        
        // Jump if false (using 'L1' as the else/skip label)
        if (cond->op == TOK_GT) fprintf(asm_file, "    jle %s\n", L1);
        else if (cond->op == TOK_LT) fprintf(asm_file, "    jge %s\n", L1);
        else if (cond->op == TOK_EQ) fprintf(asm_file, "    jne %s\n", L1);
        
        // Then block
        gen_stmt(n->right); 
        
        fprintf(asm_file, "    jmp %s\n", L2); // Skip else
        fprintf(asm_file, "%s:\n", L1);        // Else label
        
        // Else block
        if (n->extra) gen_stmt(n->extra);
        
        fprintf(asm_file, "%s:\n", L2);        // End label
    }
    else if (n->type == AST_WHILE) {
        char L1[20], L2[20];
        sprintf(L1, "L%d", label_id++);
        sprintf(L2, "L%d", label_id++);
        
        fprintf(asm_file, "%s:\n", L1); // Start of loop
        
        Node* cond = n->left;
        gen_expr(cond->left);
        fprintf(asm_file, "    push eax\n");
        gen_expr(cond->right);
        fprintf(asm_file, "    mov ebx, eax\n");
        fprintf(asm_file, "    pop eax\n");
        fprintf(asm_file, "    cmp eax, ebx\n");
        
        if (cond->op == TOK_GT) fprintf(asm_file, "    jle %s\n", L2); // Exit loop if false
        
        gen_stmt(n->right); // Loop body
        
        fprintf(asm_file, "    jmp %s\n", L1); // Jump back to start
        fprintf(asm_file, "%s:\n", L2);        // End of loop
    }
    else if (n->type == AST_BLOCK) {
        for (Node* c = n->child; c; c = c->next) gen_stmt(c);
    }
}

void generate_assembly(Node* ast, const char* filename) {
    asm_file = fopen(filename, "w");
    if (!asm_file) {
        printf("Error: Could not create assembly file %s\n", filename);
        return;
    }

    fprintf(asm_file, "section .data\n");
    fprintf(asm_file, "    fmt_int db \"%%d\", 10, 0\n\n");

    fprintf(asm_file, "section .bss\n");
    for (Node* c = ast->child; c; c = c->next) {
        if (c->type == AST_DECL) {
            fprintf(asm_file, "    %s resd 1\n", c->value);
        }
    }
    fprintf(asm_file, "\n");

    fprintf(asm_file, "section .text\n");
    fprintf(asm_file, "    global main\n");
    fprintf(asm_file, "    extern printf\n\n");
    fprintf(asm_file, "main:\n");

    for (Node* c = ast->child; c; c = c->next) {
        if (c->type == AST_ASSIGN || c->type == AST_WRITE || 
            c->type == AST_IF || c->type == AST_WHILE) {
            gen_stmt(c);
        }
    }

    fprintf(asm_file, "    mov eax, 0\n");
    fprintf(asm_file, "    ret\n");
    
    // Professional fix for the executable stack warning
    fprintf(asm_file, "section .note.GNU-stack noalloc noexec nowrite progbits\n");

    fclose(asm_file);
    printf("✅ Assembly generated: %s\n", filename);
}
