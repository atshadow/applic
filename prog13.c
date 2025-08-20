#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STATES 50
#define MAX_SYMBOLS 10

int states, symbols, start_state;
int final_states[MAX_STATES], n_final;
int transition[MAX_STATES][MAX_SYMBOLS];

// Partition table for distinguishing states
int distinguish[MAX_STATES][MAX_STATES];

// Function to check if a state is final
int is_final(int s) {
    for (int i = 0; i < n_final; i++)
        if (final_states[i] == s) return 1;
    return 0;
}

void minimize() {
    // Step 1: Initialize distinguish table
    memset(distinguish, 0, sizeof(distinguish));

    for (int i = 0; i < states; i++) {
        for (int j = i+1; j < states; j++) {
            if (is_final(i) != is_final(j)) {
                distinguish[i][j] = 1; // distinguishable
            }
        }
    }

    // Step 2: Iteratively mark distinguishable pairs
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < states; i++) {
            for (int j = i+1; j < states; j++) {
                if (!distinguish[i][j]) {
                    for (int a = 0; a < symbols; a++) {
                        int p = transition[i][a];
                        int q = transition[j][a];
                        if (p != -1 && q != -1) {
                            if (distinguish[p < q ? p : q][p < q ? q : p]) {
                                distinguish[i][j] = 1;
                                changed = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    // Step 3: Merge equivalent states
    int repr[MAX_STATES];
    for (int i = 0; i < states; i++) repr[i] = i;

    for (int i = 0; i < states; i++) {
        for (int j = i+1; j < states; j++) {
            if (!distinguish[i][j]) {
                repr[j] = repr[i]; // merge j into i
            }
        }
    }

    // Step 4: Print minimized DFA
    printf("\nMinimized DFA:\n");
    printf("States: ");
    int used[MAX_STATES] = {0};
    for (int i = 0; i < states; i++) {
        used[repr[i]] = 1;
    }
    for (int i = 0; i < states; i++) {
        if (used[i]) printf("{%d} ", i);
    }

    printf("\nStart state: {%d}", repr[start_state]);

    printf("\nFinal states: ");
    for (int i = 0; i < n_final; i++) {
        if (used[repr[final_states[i]]])
            printf("{%d} ", repr[final_states[i]]);
    }

    printf("\nTransitions:\n");
    for (int i = 0; i < states; i++) {
        if (used[repr[i]] && repr[i] == i) {
            for (int a = 0; a < symbols; a++) {
                if (transition[i][a] != -1)
                    printf("{%d} --%c--> {%d}\n", i, 'a'+a, repr[transition[i][a]]);
            }
        }
    }
}

int main() {
    printf("Enter number of states: ");
    scanf("%d", &states);

    printf("Enter number of input symbols: ");
    scanf("%d", &symbols);

    printf("Enter start state: ");
    scanf("%d", &start_state);

    printf("Enter number of final states: ");
    scanf("%d", &n_final);

    printf("Enter final states: ");
    for (int i = 0; i < n_final; i++)
        scanf("%d", &final_states[i]);

    // initialize transitions
    for (int i = 0; i < states; i++)
        for (int j = 0; j < symbols; j++)
            transition[i][j] = -1;

    printf("Enter transitions (state symbol next_state), -1 -1 -1 to end:\n");
    while (1) {
        int s, ns;
        char sym;
        scanf("%d %c %d", &s, &sym, &ns);
        if (s == -1) break;
        transition[s][sym - 'a'] = ns;
    }

    minimize();
    return 0;
}
