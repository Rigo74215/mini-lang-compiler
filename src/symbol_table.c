#include "symbol_table.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static Symbol *head = NULL;

void init_symbol_table(void) {
    head = NULL;
}

Symbol* lookup_symbol(const char* name) {
    Symbol *current = head;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void insert_symbol(const char* name, TokenType type) {
    Symbol *new_sym = malloc(sizeof(Symbol));
    strcpy(new_sym->name, name);
    new_sym->type = type;
    new_sym->next = head;
    head = new_sym;
}
