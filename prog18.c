#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char input[MAX];
int pos = 0;
int tempCount = 1;

typedef struct {
    char code[100][100];
    int lines;
    char result[10];
} CodeBlock;

char lookahead() {
    return input[pos];
}

void match(char c) {
    if (lookahead() == c) pos++;
    else {
        printf("Syntax error: expected %c at %d\n", c, pos);
        exit(1);
    }
}

// Forward declarations
CodeBlock E();
CodeBlock T();
CodeBlock F();

CodeBlock merge(CodeBlock a, CodeBlock b, char* newCode, char* resultVar) {
    CodeBlock res;
    res.lines = 0;

    for (int i = 0; i < a.lines; i++) strcpy(res.code[res.lines++], a.code[i]);
    for (int i = 0; i < b.lines; i++) strcpy(res.code[res.lines++], b.code[i]);

    if (newCode != NULL) {
        strcpy(res.code[res.lines++], newCode);
        strcpy(res.result, resultVar);
    } else {
        strcpy(res.result, a.result);
    }
    return res;
}

// Grammar functions
CodeBlock F() {
    CodeBlock cb;
    cb.lines = 0;
    if (isalnum(lookahead())) {
        char temp[10];
        sprintf(temp, "%c", lookahead());
        strcpy(cb.result, temp);
        pos++;
    } else if (lookahead() == '(') {
        match('(');
        cb = E();
        match(')');
    } else {
        printf("Syntax error at %d\n", pos);
        exit(1);
    }
    return cb;
}

CodeBlock T() {
    CodeBlock left = F();
    while (lookahead() == '*' || lookahead() == '/') {
        char op = lookahead();
        match(op);
        CodeBlock right = F();
        char newVar[10]; sprintf(newVar, "t%d", tempCount++);
        char newCode[100];
        sprintf(newCode, "%s = %s %c %s", newVar, left.result, op, right.result);
        left = merge(left, right, newCode, newVar);
    }
    return left;
}

CodeBlock E() {
    CodeBlock left = T();
    while (lookahead() == '+' || lookahead() == '-') {
        char op = lookahead();
        match(op);
        CodeBlock right = T();
        char newVar[10]; sprintf(newVar, "t%d", tempCount++);
        char newCode[100];
        sprintf(newCode, "%s = %s %c %s", newVar, left.result, op, right.result);
        left = merge(left, right, newCode, newVar);
    }
    return left;
}

int main() {
    printf("Enter expression: ");
    scanf("%s", input);

    CodeBlock result = E();

    printf("\nThree Address Code:\n");
    for (int i = 0; i < result.lines; i++) {
        printf("%s\n", result.code[i]);
    }

    return 0;
}
