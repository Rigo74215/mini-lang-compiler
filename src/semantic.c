#include "semantic.h"
#include "symbol_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Forward declaration for recursion
static void check_node(Node* n);

static void check_node(Node* n) {
    if (!n) return;

    // Rule 1: Check Declarations
    if (n->type == AST_DECL) {
        if (lookup_symbol(n->value)) {
            fprintf(stderr, "Kosa la Kimantiki (Mstari %d): Kigezo '%s' kimetangazwa mara mbili.\n", n->line, n->value);
            exit(1);
        }
        insert_symbol(n->value, n->op);
    } 
    // Rule 2: Check Assignments
    else if (n->type == AST_ASSIGN) {
        Symbol *s = lookup_symbol(n->left->value);
        if (!s) {
            fprintf(stderr, "Kosa la Kimantiki (Mstari %d): Kigezo '%s' hakijatangazwa.\n", n->line, n->left->value);
            exit(1);
        }
        // Rule 3: Type Compatibility (Float into Int warning)
        if (s->type == TOK_NAMBA && n->right->type == AST_NUMBER && n->right->lit_type == TOK_FLOAT_LIT) {
            fprintf(stderr, "Onyo (Mstari %d): Kuweka 'desimali' kwenye 'namba' kunakata sehemu ya desimali.\n", n->line);
        }
    } 
    // Rule 4: Check Identifiers used in expressions
    else if (n->type == AST_IDENT) {
        if (!lookup_symbol(n->value)) {
            fprintf(stderr, "Kosa la Kimantiki (Mstari %d): Kigezo '%s' hakijatangazwa.\n", n->line, n->value);
            exit(1);
        }
    }

    // Recurse through the tree
    check_node(n->left);
    check_node(n->right);
    check_node(n->extra);
    for (Node *c = n->child; c; c = c->next) {
        check_node(c);
    }
}

void semantic_analysis(Node* ast) {
    init_symbol_table();
    check_node(ast);
    printf("✅ Uchambuzi wa Kimantiki umefanikiwa! (Semantic Analysis Passed)\n");
}
