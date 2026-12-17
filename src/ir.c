#include "ir.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int temp_count = 0;
static int label_count = 0;

static char* new_temp() {
    char* t = malloc(10);
    sprintf(t, "t%d", temp_count++);
    return t;
}

static char* new_label() {
    char* l = malloc(10);
    sprintf(l, "L%d", label_count++);
    return l;
}

static const char* op_str(TokenType op) {
    switch(op) {
        case TOK_PLUS: return "+";
        case TOK_MINUS: return "-";
        case TOK_MUL: return "*";
        case TOK_DIV: return "/";
        case TOK_GT: return ">";
        case TOK_LT: return "<";
        case TOK_EQ: return "==";
        case TOK_NEQ: return "!=";
        default: return "?";
    }
}

// Generates code for an expression and returns the variable/temp holding the result
static char* gen_expr(Node* n) {
    if (!n) return "";

    if (n->type == AST_NUMBER || n->type == AST_IDENT) {
        return strdup(n->value);
    }

    if (n->type == AST_BINOP) {
        char* left = gen_expr(n->left);
        char* right = gen_expr(n->right);
        char* temp = new_temp();
        printf("%s = %s %s %s\n", temp, left, op_str(n->op), right);
        free(left);
        free(right);
        return temp;
    }

    return strdup("");
}

static void gen_stmt(Node* n) {
    if (!n) return;

    if (n->type == AST_ASSIGN) {
        char* val = gen_expr(n->right);
        printf("%s = %s\n", n->left->value, val);
        free(val);
    } 
    else if (n->type == AST_WRITE) {
        char* val = gen_expr(n->right);
        printf("andika %s\n", val); // We use 'andika' as our print instruction
        free(val);
    }
    else if (n->type == AST_IF) {
        char* cond = gen_expr(n->left);
        char* L1 = new_label();
        char* L2 = new_label();
        
        printf("ikiwa_sivyo %s %s\n", cond, L1); // if false, goto L1
        
        // Then block
        for (Node* c = n->right->child; c; c = c->next) gen_stmt(c);
        
        printf("enda %s\n", L2); // goto L2 (skip else)
        printf("%s:\n", L1);
        
        // Else block
        if (n->extra) {
            for (Node* c = n->extra->child; c; c = c->next) gen_stmt(c);
        }
        printf("%s:\n", L2);
        
        free(cond); free(L1); free(L2);
    }
    else if (n->type == AST_WHILE) {
        char* L1 = new_label();
        char* L2 = new_label();
        
        printf("%s:\n", L1);
        char* cond = gen_expr(n->left);
        printf("ikiwa_sivyo %s %s\n", cond, L2); // if false, exit loop
        
        // Loop body
        for (Node* c = n->right->child; c; c = c->next) gen_stmt(c);
        
        printf("enda %s\n", L1); // goto start of loop
        printf("%s:\n", L2);
        
        free(cond); free(L1); free(L2);
    }
    // Recurse for blocks
    else if (n->type == AST_BLOCK) {
        for (Node* c = n->child; c; c = c->next) gen_stmt(c);
    }
}

void generate_ir(Node* ast) {
    printf("--- Intermediate Code (TAC) ---\n");
    // Iterate through program children
    for (Node* c = ast->child; c; c = c->next) {
        gen_stmt(c);
    }
    printf("-------------------------------\n");
}
