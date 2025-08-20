#include <stdio.h>
#include <string.h>

#define MAX 100

// Grammar: E -> E+E | E*E | (E) | id

char input[MAX];
char stack[MAX];
int top = -1;
int ip = 0;

void push(char c) {
    stack[++top] = c;
    stack[top+1] = '\0';
}

void pop(int n) {
    top -= n;
    stack[top+1] = '\0';
}

void display(const char *action) {
    printf("\n%-20s %-20s %-20s", stack, input + ip, action);
}

int reduce() {
    // Check for patterns on stack and reduce
    if (top >= 2 && stack[top] == 'd' && stack[top-1] == 'i') {
        pop(2);
        push('E');
        display("REDUCE: E -> id");
        return 1;
    }
    if (top >= 2 && stack[top] == ')' && stack[top-2] == '(' && stack[top-1] == 'E') {
        pop(3);
        push('E');
        display("REDUCE: E -> (E)");
        return 1;
    }
    if (top >= 2 && stack[top] == 'E' && stack[top-1] == '+' && stack[top-2] == 'E') {
        pop(3);
        push('E');
        display("REDUCE: E -> E+E");
        return 1;
    }
    if (top >= 2 && stack[top] == 'E' && stack[top-1] == '*' && stack[top-2] == 'E') {
        pop(3);
        push('E');
        display("REDUCE: E -> E*E");
        return 1;
    }
    return 0;
}

int main() {
    printf("Enter input string (use 'id' for identifiers): ");
    scanf("%s", input);

    printf("\n%-20s %-20s %-20s", "STACK", "INPUT", "ACTION");
    printf("\n------------------------------------------------------------");

    while (1) {
        if (ip < strlen(input)) {
            // SHIFT
            push(input[ip++]);
            display("SHIFT");
        }

        // Keep reducing while possible
        while (reduce());

        // Accept condition: stack has only 'E' and input is finished
        if (ip == strlen(input) && top == 0 && stack[top] == 'E') {
            display("ACCEPT");
            printf("\nString accepted!\n");
            break;
        }

        // If stuck (no moves)
        if (ip == strlen(input) && !reduce()) {
            display("ERROR");
            printf("\nParsing failed!\n");
            break;
        }
    }

    return 0;
}
