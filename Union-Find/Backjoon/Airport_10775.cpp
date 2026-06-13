#include <stdio.h>

#define MAX 100001

int parent[MAX];

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);

    return parent[x];
}

void unionSet(int a, int b) {
    a = find(a);
    b = find(b);

    parent[a] = b;
}

int main() {

    int G, P;

    scanf("%d", &G);
    scanf("%d", &P);

    for (int i = 0; i <= G; i++)
        parent[i] = i;

    int answer = 0;

    for (int i = 0; i < P; i++) {

        int g;
        scanf("%d", &g);

        int gate = find(g);

        if (gate == 0)
            break;

        answer++;

        unionSet(gate, gate - 1);
    }

    printf("%d\n", answer);

    return 0;
}