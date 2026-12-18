# Mini-lang Compiler (Kiswahili Edition)

This project is a compiler for a custom programming language called Mini-lang. The language uses Kiswahili keywords to make programming concepts more accessible. The compiler is written in C and translates Mini-lang source code into x86 assembly, which is then assembled and executed on Linux.

## Tools Used
- GCC: compiles the C source of the compiler, and links the generated assembly against the C standard library.
- NASM: assembles the generated x86 assembly into an object file.
- Make: automates the build of the compiler.
- Git and GitHub: version control and submission.

## Language Specification
- Data types: namba (integer), desimali (float)
- Variables: declaration, assignment, initialization
- Arithmetic: + - * /
- I/O: andika (print), soma (read)
- Control flow: ikiwa (if), sivyo (else), wakati (while)

## Compilation Phases
1. Lexical analysis: groups characters into tokens.
2. Syntax analysis: recursive descent parser builds an AST.
3. Semantic analysis: symbol table, type checks, undeclared-variable checks.
4. Intermediate code generation: AST to three-address code.
5. Code optimization: constant folding and algebraic identity.
6. Code generation: optimized tree to NASM x86 assembly.

### Example: high-level to low-level
Statement: z = x + y * 2;

Tokens: IDENT(z) ASSIGN(=) IDENT(x) PLUS(+) IDENT(y) MUL(*) INT_LIT(2) SEMI(;)

Generated assembly (multiplication binds tighter than addition, so the right side is evaluated first and held on the stack):

```nasm
    mov eax, [x]
    push eax
    mov eax, [y]
    push eax
    mov eax, 2
    mov ebx, eax
    pop eax
    imul ebx
    mov ebx, eax
    pop eax
    add eax, ebx
    mov [z], eax
```

## Tests
test/test_asm.mini covers variables and arithmetic.
test/test_final.mini covers if/else and a while loop.

Source of test_final.mini:

```
namba x;
x = 5;
ikiwa (x > 3) { andika(x); } sivyo { andika(0); }
wakati (x > 0) { andika(x); x = x - 1; }
```

Output of ./program:

```
5
5
4
3
2
1
```

## Build and run
1. make clean && make
2. ./minic test/test_final.mini   (writes output.asm)
3. nasm -f elf32 output.asm -o output.o
4. gcc -m32 -no-pie output.o -o program
5. ./program

## Layout
- src/ holds the C source for each phase.
- test/ holds the .mini programs.
- SPECIFICATION.md holds the formal grammar.
- Makefile builds the compiler.
