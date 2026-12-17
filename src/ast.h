#ifndef AST_H
#define AST_H
#include "lexer.h"

typedef enum {
    AST_PROGRAM, AST_DECL, AST_ASSIGN, AST_IF, AST_WHILE,
    AST_WRITE, AST_READ, AST_BLOCK, AST_BINOP, AST_NUMBER, AST_IDENT
} NodeType;

typedef struct Node {
    NodeType type;
    char value[100];      // identifier name / literal text
    TokenType lit_type;   // int or float, for numbers
    TokenType op;         // operator (BINOP) or declared type (DECL)
    int line;
    struct Node *left;    // e.g. assignment target / binop left / if condition
    struct Node *right;   // e.g. assignment expr / binop right / then-block
    struct Node *extra;   // else-block for IF
    struct Node *child;   // first child (Program / Block)
    struct Node *next;    // sibling
} Node;

Node *new_node(NodeType t);
void  print_ast(Node *node, int indent);
#endif
