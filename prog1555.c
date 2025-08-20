#include <stdio.h>
#include <ctype.h>

char input[100];
int pos = 0;

// Function declarations
void E();
void Eprime();
void T();
void Tprime();
void F();

void error() {
    printf("Syntax Error at position %d\n", pos);
    exit(1);
}

char lookahead() {
    return input[pos];
}

// Match and consume a symbol
void match(char expected) {
    if (lookahead() == expected) {
        pos++;
    } else {
        error();
    }
}

// Grammar implementation
void E() {
    T();
    Eprime();
}

void Eprime() {
    if (lookahead() == '+') {
        match('+');
        T();
        Eprime();
    }
    // else epsilon (do nothing)
}

void T() {
    F();
    Tprime();
}

void Tprime() {
    if (lookahead() == '*') {
        match('*');
        F();
        Tprime();
    }
    // else epsilon
}

void F() {
    if (lookahead() == '(') {
        match('(');
        E();
        match(')');
    } else if (isalnum(lookahead())) {
        match(lookahead()); // match id (single char variable/number)
    } else {
        error();
    }
}

int main() {
    printf("Enter an expression: ");
    scanf("%s", input);

    E();

    if (input[pos] == '\0')
        printf("Parsing successful! Input is valid.\n");
    else
        printf("Syntax Error: extra symbols at end.\n");

    return 0;
}
