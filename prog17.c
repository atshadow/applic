#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 50

typedef struct {
    char var;
    int isConst;
    int value;
} Symbol;

Symbol table[MAX];
int symCount = 0;

// Get variable entry (create if not exists)
Symbol* getSymbol(char v) {
    for (int i = 0; i < symCount; i++) {
        if (table[i].var == v) return &table[i];
    }
    table[symCount].var = v;
    table[symCount].isConst = 0;
    return &table[symCount++];
}

int main() {
    int n;
    char lhs, op, rhs1, rhs2;
    char stmt[20];

    printf("Enter number of statements: ");
    scanf("%d", &n);

    printf("Enter statements (e.g., a=5 , b=a+3 , c=a+b):\n");

    for (int i = 0; i < n; i++) {
        scanf("%s", stmt);

        lhs = stmt[0]; // left variable
        Symbol* L = getSymbol(lhs);

        if (isdigit(stmt[2])) {  // case: a=5
            L->isConst = 1;
            L->value = stmt[2] - '0';
        } else if (isalpha(stmt[2]) && stmt[3] == '\0') {  // case: b=a
            Symbol* R = getSymbol(stmt[2]);
            if (R->isConst) {
                L->isConst = 1;
                L->value = R->value;
            } else {
                L->isConst = 0;
            }
        } else { // case: c=a+b or c=a+5
            rhs1 = stmt[2];
            op   = stmt[3];
            rhs2 = stmt[4];

            int const1 = 0, const2 = 0, val1, val2;

            if (isalpha(rhs1)) {
                Symbol* R1 = getSymbol(rhs1);
                if (R1->isConst) { const1 = 1; val1 = R1->value; }
            } else if (isdigit(rhs1)) {
                const1 = 1; val1 = rhs1 - '0';
            }

            if (isalpha(rhs2)) {
                Symbol* R2 = getSymbol(rhs2);
                if (R2->isConst) { const2 = 1; val2 = R2->value; }
            } else if (isdigit(rhs2)) {
                const2 = 1; val2 = rhs2 - '0';
            }

            if (const1 && const2) {
                L->isConst = 1;
                if (op == '+') L->value = val1 + val2;
                if (op == '-') L->value = val1 - val2;
                if (op == '*') L->value = val1 * val2;
                if (op == '/') L->value = val1 / val2;
            } else {
                L->isConst = 0;
            }
        }
    }

    printf("\nOptimized code (after constant propagation):\n");
    for (int i = 0; i < symCount; i++) {
        if (table[i].isConst)
            printf("%c = %d\n", table[i].var, table[i].value);
        else
            printf("%c = <non-constant>\n", table[i].var);
    }

    return 0;
}
