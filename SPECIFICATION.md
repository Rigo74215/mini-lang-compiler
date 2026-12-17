# Mini-lang (Kiswahili Edition) - Language Specification
# Version: 1.0.0

## 1. Lexical Specification (Tokens)
Keywords (case-sensitive):
- namba    : integer type
- desimali : float type
- ikiwa    : if
- sivyo    : else
- wakati   : while
- andika   : print
- soma     : read
- kweli    : true
- uongo    : false

Identifiers: letter/underscore, then letters/digits/underscore (e.g. x, jumla_ya)
Literals:    INT_LIT (10, 0)  |  FLOAT_LIT (3.14, 0.5)
Operators:   + - * / = > < == !=
Delimiters:  ( ) { } ;

## 2. Syntax (Grammar, EBNF)
program     -> declaration_list
declaration -> type IDENTIFIER ';'
type        -> 'namba' | 'desimali'
statement   -> assignment | if_stmt | while_stmt | write_stmt | read_stmt
assignment  -> IDENTIFIER '=' expression ';'
if_stmt     -> 'ikiwa' '(' condition ')' block [ 'sivyo' block ]
while_stmt  -> 'wakati' '(' condition ')' block
write_stmt  -> 'andika' '(' expression ')' ';'
read_stmt   -> 'soma' '(' IDENTIFIER ')' ';'
block       -> '{' statement_list '}'
expression  -> term { ('+' | '-') term }
term        -> factor { ('*' | '/') factor }
factor      -> IDENTIFIER | INT_LIT | FLOAT_LIT | '(' expression ')'
condition   -> expression ('>' | '<' | '==' | '!=') expression

## 3. Semantic Rules
1. Variables must be declared before use.
2. No duplicate declarations in the same scope.
3. namba and desimali may mix in arithmetic; assigning float to int truncates.
4. Conditions must evaluate to a boolean.

## 4. Example Valid Program
namba x;
desimali y;
x = 10;
y = 3.14;
andika(x);
ikiwa (x > 5) {
    andika(x);
} sivyo {
    andika(0);
}
wakati (x > 0) {
    x = x - 1;
    andika(x);
}
