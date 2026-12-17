#include "optimizer.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Helper to create a number node from a float value
static Node* make_num(float val) {
    Node* n = new_node(AST_NUMBER);
    // If it's a whole number, print as int, else as float
    if (val == (int)val) {
        sprintf(n->value, "%d", (int)val);
        n->lit_type = TOK_INT_LIT;
    } else {
        sprintf(n->value, "%g", val);
        n->lit_type = TOK_FLOAT_LIT;
    }
    return n;
}

// Recursive function to optimize a node
static Node* optimize_node(Node* n) {
    if (!n) return NULL;

    // We only optimize Binary Operations (Math)
    if (n->type == AST_BINOP) {
        // First, optimize the left and right sides (Bottom-up approach)
        n->left = optimize_node(n->left);
        n->right = optimize_node(n->right);

        // TECHNIQUE 1: Constant Folding
        // If both sides are numbers, calculate the result now!
        if (n->left->type == AST_NUMBER && n->right->type == AST_NUMBER) {
            float l = atof(n->left->value);
            float r = atof(n->right->value);
            float res = 0;
            
            if (n->op == TOK_PLUS) res = l + r;
            else if (n->op == TOK_MINUS) res = l - r;
            else if (n->op == TOK_MUL) res = l * r;
            else if (n->op == TOK_DIV && r != 0) res = l / r;
            
            return make_num(res); // Replace the whole math operation with the answer
        }

        // TECHNIQUE 2: Algebraic Identity (Simplification)
        // x + 0 is just x
        if (n->op == TOK_PLUS && n->right->type == AST_NUMBER && atof(n->right->value) == 0) {
            return n->left; 
        }
        // x * 1 is just x
        if (n->op == TOK_MUL && n->right->type == AST_NUMBER && atof(n->right->value) == 1) {
            return n->left;
        }
    }

    // Recurse into other parts of the tree (Assignments, Writes, etc.)
    if (n->type == AST_ASSIGN) {
        n->right = optimize_node(n->right);
    }
    if (n->type == AST_WRITE) {
        n->right = optimize_node(n->right);
    }
    if (n->type == AST_IF) {
        n->left = optimize_node(n->left);
    }
    if (n->type == AST_WHILE) {
        n->left = optimize_node(n->left);
    }

    return n;
}

void optimize_ast(Node* ast) {
    // Iterate through the top-level statements and optimize them
    Node* curr = ast->child;
    while (curr) {
        optimize_node(curr);
        curr = curr->next;
    }
    printf("✅ Uboreshaji wa Kodi umefanikiwa! (Optimization Passed)\n");
}
