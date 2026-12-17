#include "parser.h"
#include "ast.h"
#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Token look;

static void advance(void) { look = next_token(); }

static void expect(TokenType t, const char *msg) {
    if (look.type != t) {
        fprintf(stderr, "Syntax error (line %d): expected %s, found '%s'\n",
                look.line, msg, look.value);
        exit(1);
    }
    advance();
}

static void append_child(Node *parent, Node *c) {
    if (!parent->child) { parent->child = c; return; }
    Node *p = parent->child;
    while (p->next) p = p->next;
    p->next = c;
}

/* ---- FORWARD DECLARATIONS ---- */
/* This tells the compiler these functions exist, even though we define them later */
static Node *parse_statement(void);
static Node *parse_block(void);
static Node *parse_expression(void);
static Node *parse_comparison(void);
static Node *parse_additive(void);
static Node *parse_term(void);
static Node *parse_factor(void);

/* expression -> comparison (lowest precedence) */
static Node *parse_expression(void) {
    return parse_comparison();
}

/* comparison -> additive (('>'|'<'|'=='|'!=') additive)? */
static Node *parse_comparison(void) {
    Node *left = parse_additive();
    if (look.type == TOK_GT || look.type == TOK_LT ||
        look.type == TOK_EQ || look.type == TOK_NEQ) {
        TokenType op = look.type;
        advance();
        Node *right = parse_additive();
        Node *n = new_node(AST_BINOP);
        n->op = op; n->left = left; n->right = right; n->line = look.line;
        return n;
    }
    return left;
}

/* additive -> term (('+'|'-') term)* */
static Node *parse_additive(void) {
    Node *left = parse_term();
    while (look.type == TOK_PLUS || look.type == TOK_MINUS) {
        TokenType op = look.type;
        advance();
        Node *right = parse_term();
        Node *n = new_node(AST_BINOP);
        n->op = op; n->left = left; n->right = right; n->line = look.line;
        left = n;
    }
    return left;
}

/* term -> factor (('*'|'/') factor)* */
static Node *parse_term(void) {
    Node *left = parse_factor();
    while (look.type == TOK_MUL || look.type == TOK_DIV) {
        TokenType op = look.type;
        advance();
        Node *right = parse_factor();
        Node *n = new_node(AST_BINOP);
        n->op = op; n->left = left; n->right = right; n->line = look.line;
        left = n;
    }
    return left;
}

/* factor -> IDENT | NUMBER | '(' expression ')' */
static Node *parse_factor(void) {
    if (look.type == TOK_IDENT) {
        Node *n = new_node(AST_IDENT);
        strcpy(n->value, look.value); n->line = look.line;
        advance();
        return n;
    }
    if (look.type == TOK_INT_LIT || look.type == TOK_FLOAT_LIT) {
        Node *n = new_node(AST_NUMBER);
        strcpy(n->value, look.value);
        n->lit_type = look.type; n->line = look.line;
        advance();
        return n;
    }
    if (look.type == TOK_LPAREN) {
        advance();
        Node *e = parse_expression();
        expect(TOK_RPAREN, "')'");
        return e;
    }
    fprintf(stderr, "Syntax error (line %d): unexpected '%s' in expression\n",
            look.line, look.value);
    exit(1);
}

/* decl -> type IDENT ';' */
static Node *parse_decl(void) {
    TokenType type = look.type;
    advance();
    Node *n = new_node(AST_DECL);
    n->op = type;
    strcpy(n->value, look.value);
    n->line = look.line;
    expect(TOK_IDENT, "identifier");
    expect(TOK_SEMI, "';'");
    return n;
}

/* assignment -> IDENT '=' expression ';' */
static Node *parse_assignment(void) {
    Node *target = new_node(AST_IDENT);
    strcpy(target->value, look.value); target->line = look.line;
    advance();
    expect(TOK_ASSIGN, "'='");
    Node *expr = parse_expression();
    expect(TOK_SEMI, "';'");
    Node *n = new_node(AST_ASSIGN);
    n->left = target; n->right = expr; n->line = look.line;
    return n;
}

/* block -> '{' statement_list '}' */
static Node *parse_block(void) {
    expect(TOK_LBRACE, "'{'");
    Node *b = new_node(AST_BLOCK);
    while (look.type != TOK_RBRACE && look.type != TOK_EOF) {
        append_child(b, parse_statement());
    }
    expect(TOK_RBRACE, "'}'");
    return b;
}

/* if_stmt -> 'ikiwa' '(' expr ')' block ['sivyo' block] */
static Node *parse_if(void) {
    int ln = look.line;
    expect(TOK_IKIWA, "'ikiwa'");
    expect(TOK_LPAREN, "'('");
    Node *cond = parse_expression();
    expect(TOK_RPAREN, "')'");
    Node *thenb = parse_block();
    Node *n = new_node(AST_IF);
    n->left = cond; n->right = thenb; n->line = ln;
    if (look.type == TOK_SIVYO) {
        advance();
        n->extra = parse_block();
    }
    return n;
}

/* while_stmt -> 'wakati' '(' expr ')' block */
static Node *parse_while(void) {
    int ln = look.line;
    expect(TOK_WAKATI, "'wakati'");
    expect(TOK_LPAREN, "'('");
    Node *cond = parse_expression();
    expect(TOK_RPAREN, "')'");
    Node *body = parse_block();
    Node *n = new_node(AST_WHILE);
    n->left = cond; n->right = body; n->line = ln;
    return n;
}

/* write_stmt -> 'andika' '(' expr ')' ';' */
static Node *parse_write(void) {
    int ln = look.line;
    expect(TOK_ANDIKA, "'andika'");
    expect(TOK_LPAREN, "'('");
    Node *e = parse_expression();
    expect(TOK_RPAREN, "')'");
    expect(TOK_SEMI, "';'");
    Node *n = new_node(AST_WRITE);
    n->right = e; n->line = ln;
    return n;
}

/* read_stmt -> 'soma' '(' IDENT ')' ';' */
static Node *parse_read(void) {
    int ln = look.line;
    expect(TOK_SOMA, "'soma'");
    expect(TOK_LPAREN, "'('");
    Node *n = new_node(AST_READ);
    strcpy(n->value, look.value); n->line = ln;
    expect(TOK_IDENT, "identifier");
    expect(TOK_RPAREN, "')'");
    expect(TOK_SEMI, "';'");
    return n;
}

static Node *parse_statement(void) {
    switch (look.type) {
        case TOK_IDENT:   return parse_assignment();
        case TOK_IKIWA:   return parse_if();
        case TOK_WAKATI:  return parse_while();
        case TOK_ANDIKA:  return parse_write();
        case TOK_SOMA:    return parse_read();
        case TOK_LBRACE:  return parse_block();
        default:
            fprintf(stderr, "Syntax error (line %d): unexpected statement '%s'\n",
                    look.line, look.value);
            exit(1);
    }
}

Node *parse_program(void) {
    look = next_token();
    Node *prog = new_node(AST_PROGRAM);
    while (look.type != TOK_EOF) {
        if (look.type == TOK_NAMBA || look.type == TOK_DESIMALI)
            append_child(prog, parse_decl());
        else
            append_child(prog, parse_statement());
    }
    return prog;
}
