#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define INF 1000000000

int *dests;
int numPeople, numStops, numFloors;



int abs(int x) {
    return x < 0 ? -x : x;
}

int fw(int a, int b) {
    int cost = 0;
    for (int i = 0; i < numPeople; i++) {
        int d = dests[i];
        if (d <= a) continue;

        if (b == -1) { // infinity 
            cost += d - a;
        } else if (d <= b) {
            int da = abs(d - a);
            int db = abs(d - b);
            cost += da < db ? da : db;
        } else {
            cost += d - b;
        }
    }
    return cost;
}


// RECURSE

int recurse_M(int i, int j) {
    if (i == 0)
        return fw(0, -1);

    int best = INF;
    for (int k = 0; k <= j; k++) {
        int val = recurse_M(i - 1, k)
                - fw(k, -1)
                + fw(k, j)
                + fw(j, -1);
        if (val < best)
            best = val;
    }
    return best;
}

void solve_recurse(void) {
    int best = INF, bestj = 0;

    for (int j = 0; j <= numFloors; j++) {
        int val = recurse_M(numStops, j);
        if (val < best) {
            best = val;
            bestj = j;
        }
    }

    if (numStops == 0)
        printf("No lift stops\n");
    else
        printf("Last stop at floor: %d\n", bestj);

    printf("The minimum cost is: %d\n", best);
}


// BRUTE FORCE

int bestCost;
int bestStops[20];
int curStops[20];

void eval_solution(int cnt) {
    int cost = 0;

    for (int p = 0; p < numPeople; p++) {
        int d = dests[p];
        int best = d;

        for (int i = 0; i < cnt; i++) {
            int diff = abs(d - curStops[i]);
            if (diff < best)
                best = diff;
        }
        cost += best;
    }

    if (cost < bestCost) {
        bestCost = cost;
        for (int i = 0; i < cnt; i++)
            bestStops[i] = curStops[i];
    }
}

void brute_gen(int idx, int start, int cnt) {
    if (idx == cnt) {
        eval_solution(cnt);
        return;
    }

    for (int f = start; f <= numFloors; f++) {
        curStops[idx] = f;
        brute_gen(idx + 1, f + 1, cnt);
    }
}

void solve_brute(void) {
    bestCost = INF;
    int bestCnt = 0;

    for (int cnt = 1; cnt <= numStops; cnt++) {
        brute_gen(0, 1, cnt);
        bestCnt = cnt;
    }

    if (numStops == 0) {
        printf("No lift stops\n");
    } else {
        printf("Lift stops are:");
        for (int i = 0; i < bestCnt; i++)
            printf(" %d", bestStops[i]);
        printf("\n");
    }
    printf("The minimum cost is: %d\n", bestCost);
}


// MEMOIZE

int **memo;

int memo_M(int i, int j) {
    if (memo[i][j] != -1)
        return memo[i][j];

    if (i == 0)
        return memo[i][j] = fw(0, -1);

    int best = INF;
    for (int k = 0; k <= j; k++) {
        int val = memo_M(i - 1, k)
                - fw(k, -1)
                + fw(k, j)
                + fw(j, -1);
        if (val < best)
            best = val;
    }

    return memo[i][j] = best;
}

void solve_memoize(void) {
    memo = malloc((numStops + 1) * sizeof(int *));
    for (int i = 0; i <= numStops; i++) {
        memo[i] = malloc((numFloors + 1) * sizeof(int));
        for (int j = 0; j <= numFloors; j++)
            memo[i][j] = -1;
    }

    int best = INF, bestj = 0;
    for (int j = 0; j <= numFloors; j++) {
        int val = memo_M(numStops, j);
        if (val < best) {
            best = val;
            bestj = j;
        }
    }

    if (numStops == 0)
        printf("No lift stops\n");
    else
        printf("Last stop at floor: %d\n", bestj);

    printf("The minimum cost is: %d\n", best);
}


// DP 

void solve_dp(int debug) {
    int dip_gia_dip[numStops + 1][numFloors + 1];
    int prev[numStops + 1][numFloors + 1];

    for (int j = 0; j <= numFloors; j++)
        dip_gia_dip[0][j] = fw(0, -1);

    for (int i = 1; i <= numStops; i++) {
        for (int j = 0; j <= numFloors; j++) {
            dip_gia_dip[i][j] = INF;
            for (int k = 0; k <= j; k++) {
                int val = dip_gia_dip[i - 1][k]
                        - fw(k, -1)
                        + fw(k, j)
                        + fw(j, -1);
                if (val < dip_gia_dip[i][j]) {
                    dip_gia_dip[i][j] = val;
                    prev[i][j] = k;
                }
            }
        }
    }

    if (debug) {
        for (int i = 0; i <= numStops; i++) {
            for (int j = 0; j <= numFloors; j++)
                printf("%d ", dip_gia_dip[i][j]);
            printf("\n");
        }
    }

    int best = INF, bestj = 0;
    for (int j = 0; j <= numFloors; j++) {
        if (dip_gia_dip[numStops][j] < best) {
            best = dip_gia_dip[numStops][j];
            bestj = j;
        }
    }

    if (numStops == 0) {
        printf("No lift stops\n");
    } else {
        int stops[numStops];
        int i = numStops, j = bestj;
        while (i > 0) {
            stops[i - 1] = j;
            j = prev[i][j];
            i--;
        }
        printf("Lift stops are:");
        for (i = 0; i < numStops; i++)
            if (stops[i] > 0)
                printf(" %d", stops[i]);
        printf("\n");
    }

    printf("The minimum cost is: %d\n", best);
}


// MAIN 

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s input.txt --mode=MODE [--debug]\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) return 1;

    fscanf(f, "%d %d", &numPeople, &numStops);
    dests = malloc(numPeople * sizeof(int));

    numFloors = 0;
    for (int i = 0; i < numPeople; i++) {
        fscanf(f, "%d", &dests[i]);
        if (dests[i] > numFloors)
            numFloors = dests[i];
    }
    fclose(f);

    int debug = 0;
    if (argc == 4 && strcmp(argv[3], "--debug") == 0)
        debug = 1;

    if (strstr(argv[2], "recurse"))
        solve_recurse();
    else if (strstr(argv[2], "brute"))
        solve_brute();
    else if (strstr(argv[2], "memoize"))
        solve_memoize();
    else
        solve_dp(debug);

    return 0;
}
