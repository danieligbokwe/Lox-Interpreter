Overview
--------
This project is a complete implementation of the Lox language from Robert Nystrom’s “Crafting Interpreters”, Chapters 3 through 10, using C++17.

It builds a working tree-walk interpreter that supports:

Arithmetic and string operations

Variables and scope

Control flow (if, else, while, for)

Functions, parameters, and return values

Lexical closures

Native functions (clock())

The interpreter reads .lox source code and executes it, reproducing the behavior described in the book.

File	Description
------------------
lox.cpp - Main driver. Launches REPL or runs .lox files.
Scanner.cpp / Scanner.h - Tokenizer for Lox source text. Splits input into tokens.
Parser.cpp / Parser.h -	Recursive descent parser that converts tokens into an AST.
Expr.h / Stmt.h - AST node definitions for expressions and statements.
Interpreter.h -	Core interpreter that walks the AST and executes code.
Environment.h -	Manages variable scopes and closures.
LoxCallable.h -	Abstract base class for callable entities (functions, native calls).
LoxFunction.h / LoxFunction.cpp -	Implements user-defined and native functions.
Return.h - Exception class used to unwind stack frames when return is executed.
Token.h / TokenType.h -	Token structure and enumerations for operators, literals, etc.
testCases.txt -	Comprehensive automated test script covering all features.
testOutputLog.txt - Expected output after interpreting testCases.txt

Building the Interpreter
-------------------------
Make sure you’re in the project directory containing all .cpp and .h files, then run:
g++ -std=c++17 -o lox lox.cpp Scanner.cpp Parser.cpp LoxFunction.cpp
This produces an executable named lox.

Running the Interpreter
------------------------
1. Interactive Mode (REPL)
Run without arguments:
./lox
You’ll see the prompt >.
Enter Lox statements one at a time (e.g. print 1 + 2;).

2. File Execution Mode
Run a full .lox program:
./lox testCases.txt
This executes the entire program in batch mode (non-interactive).

Test Coverage (testCases.txt)
-----------------------------
The provided test file exercises every implemented language feature in order:

1. Arithmetic & String Operations

Numeric expressions with precedence

String concatenation with +

Boolean literals and operators (!, and, or)

2. Variables & Scope

Variable declaration, assignment, and shadowing

Block scoping using { }

3. Control Flow

if / else with nested conditions

while loops with numeric updates

for loops rewritten internally as while-loops

4. Functions

Definition and calling of user-defined functions

Parameters, return statements, and expression returns

Higher-order functions (returning functions)

5. Recursion

Recursive Fibonacci example: fib(10) → 55

6. Closures

Function capturing outer environment variables (makeCounter)

7. Nested Functions

Demonstrates variable resolution inside nested scopes

8. Multiple Returns

classify(num) returning based on condition chain

9. Native Function

clock() returns seconds since Unix epoch (implemented as a native callable)

10. Integration Test

Factorial implemented using loops and accumulation

Expected Output
----------------
When executed with ./lox testCases.txt, the output should be testOutputLog.txt

Credits
-------
Based on the book *Crafting Interpreters* by Robert Nystrom.  
Completed as part of CS 403: Programming Languages (Fall 2025).  
Instructor: Dr. Yessick  
Author: Daniel Igbokwe
