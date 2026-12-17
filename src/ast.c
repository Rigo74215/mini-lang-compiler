#include "ast.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

Node *new_node(NodeType t) {
    Node *n = malloc(sizeof(Node));
    memset(n, 0, sizeof(Node));
    n->type = t;
    return n;
}

static const char* type_name(NodeType t) {
    switch (t) {
        case AST_PROGRAM: return "Program";
        case AST_DECL:    return "Decl";
        case AST_ASSIGN:  return "Assign";
        case AST_IF:      return "If";
        case AST_WHILE:   return "While";
        case AST_WRITE:   return "Write";
        case AST_READ:    return "Read";
        case AST_BLOCK:   return "Block";
        case AST_BINOP:   return "BinOp";
        case AST_NUMBER:  return "Number";
        case AST_IDENT:   return "Ident";
    }
    return "?";
}

static const char* tokname(TokenType t) {
    switch (t) {
        case TOK_NAMBA: return "namba";
        case TOK_DESIMALI: return "desimali";
        case TOK_INT_LIT: return "int";
        case TOK_FLOAT_LIT: return "float";
        case TOK_PLUS: return "+"; case TOK_MINUS: return "-";
        case TOK_MUL: return "*"; case TOK_DIV: return "/";
        case TOK_GT: return ">"; case TOK_LT: return "<";
        case TOK_EQ: return "=="; case TOK_NEQ: return "!=";
        default: return "";
    }
}

void print_ast(Node *n, int indent) {
    if (!n) return;
    for (int i = 0; i < indent; i++) printf("  ");
    printf("%s", type_name(n->type));
    if (n->type == AST_DECL)
        printf(" [%s] : %s", n->value, tokname(n->op));
    else if (n->type == AST_NUMBER)
        printf(" [%s] : %s", n->value, tokname(n->lit_type));
    else if (n->type == AST_IDENT)
        printf(" [%s]", n->value);
    else if (n->type == AST_BINOP)
        printf(" (%s)", tokname(n->op));
    printf("\n");
    print_ast(n->left,  indent + 1);
    print_ast(n->right, indent + 1);
    print_ast(n->extra, indent + 1);   // else-block
    for (Node *c = n->child; c; c = c->next)
        print_ast(c, indent + 1);
}
