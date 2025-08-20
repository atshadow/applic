#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 20

char productions[MAX][MAX];
int n;

char firstResult[MAX][MAX];
char followResult[MAX][MAX];
int firstCount[MAX];
int followCount[MAX];

int isTerminal(char c) {
    return !isupper(c); // terminal if not uppercase
}

void addToResult(char result[MAX][MAX], int count[], int index, char c) {
    for (int i = 0; i < count[index]; i++) {
        if (result[index][i] == c) return;
    }
    result[index][count[index]++] = c;
}

void findFirst(char nonTerminal, int index) {
    for (int i = 0; i < n; i++) {
        if (productions[i][0] == nonTerminal) {
            char *rhs = productions[i] + 3; // after A->
            if (rhs[0] == '#') {
                addToResult(firstResult, firstCount, index, '#'); // epsilon
            } else {
                for (int j = 0; rhs[j] != '\0'; j++) {
                    if (isTerminal(rhs[j])) {
                        addToResult(firstResult, firstCount, index, rhs[j]);
                        break;
                    } else {
                        int ntIndex = rhs[j] - 'A';
                        if (firstCount[ntIndex] == 0) findFirst(rhs[j], ntIndex);
                        for (int k = 0; k < firstCount[ntIndex]; k++) {
                            if (firstResult[ntIndex][k] != '#')
                                addToResult(firstResult, firstCount, index, firstResult[ntIndex][k]);
                        }
                        int hasEpsilon = 0;
                        for (int k = 0; k < firstCount[ntIndex]; k++) {
                            if (firstResult[ntIndex][k] == '#') hasEpsilon = 1;
                        }
                        if (!hasEpsilon) break;
                        if (rhs[j+1] == '\0') addToResult(firstResult, firstCount, index, '#');
                    }
                }
            }
        }
    }
}

void findFollow(char nonTerminal, int index) {
    if (nonTerminal == productions[0][0]) {
        addToResult(followResult, followCount, index, '$');
    }

    for (int i = 0; i < n; i++) {
        char *rhs = productions[i] + 3;
        for (int j = 0; rhs[j] != '\0'; j++) {
            if (rhs[j] == nonTerminal) {
                if (rhs[j+1] != '\0') {
                    if (isTerminal(rhs[j+1])) {
                        addToResult(followResult, followCount, index, rhs[j+1]);
                    } else {
                        int ntIndex = rhs[j+1] - 'A';
                        for (int k = 0; k < firstCount[ntIndex]; k++) {
                            if (firstResult[ntIndex][k] != '#')
                                addToResult(followResult, followCount, index, firstResult[ntIndex][k]);
                        }
                        int hasEpsilon = 0;
                        for (int k = 0; k < firstCount[ntIndex]; k++) {
                            if (firstResult[ntIndex][k] == '#') hasEpsilon = 1;
                        }
                        if (hasEpsilon) {
                            if (followCount[i] == 0) findFollow(productions[i][0], productions[i][0] - 'A');
                            for (int k = 0; k < followCount[productions[i][0] - 'A']; k++) {
                                addToResult(followResult, followCount, index, followResult[productions[i][0] - 'A'][k]);
                            }
                        }
                    }
                } else {
                    if (productions[i][0] != nonTerminal) {
                        if (followCount[productions[i][0] - 'A'] == 0)
                            findFollow(productions[i][0], productions[i][0] - 'A');
                        for (int k = 0; k < followCount[productions[i][0] - 'A']; k++) {
                            addToResult(followResult, followCount, index, followResult[productions[i][0] - 'A'][k]);
                        }
                    }
                }
            }
        }
    }
}

int main() {
    printf("Enter number of productions: ");
    scanf("%d", &n);
    printf("Enter productions (use # for epsilon, format A->abc):\n");
    for (int i = 0; i < n; i++) {
        scanf("%s", productions[i]);
    }

    memset(firstCount, 0, sizeof(firstCount));
    memset(followCount, 0, sizeof(followCount));

    for (int i = 0; i < n; i++) {
        findFirst(productions[i][0], productions[i][0] - 'A');
    }

    printf("\nFIRST sets:\n");
    for (int i = 0; i < n; i++) {
        int index = productions[i][0] - 'A';
        printf("FIRST(%c) = { ", productions[i][0]);
        for (int j = 0; j < firstCount[index]; j++) {
            printf("%c ", firstResult[index][j]);
        }
        printf("}\n");
    }

    for (int i = 0; i < n; i++) {
        findFollow(productions[i][0], productions[i][0] - 'A');
    }

    printf("\nFOLLOW sets:\n");
    for (int i = 0; i < n; i++) {
        int index = productions[i][0] - 'A';
        printf("FOLLOW(%c) = { ", productions[i][0]);
        for (int j = 0; j < followCount[index]; j++) {
            printf("%c ", followResult[index][j]);
        }
        printf("}\n");
    }

    return 0;
}
