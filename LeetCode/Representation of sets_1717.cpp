#include <stdio.h>

#define MAX_SIZE 1000001

int parent[MAX_SIZE];
int rank[MAX_SIZE];

void initSet(int n) {
    for (int i = 0; i <= n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }
}

int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]); // Path Compression
    }
    return parent[x];
}

void unionSet(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY)
        return;

    if (rank[rootX] < rank[rootY]) {
        parent[rootX] = rootY;
    }
    else if (rank[rootX] > rank[rootY]) {
        parent[rootY] = rootX;
    }
    else {
        parent[rootY] = rootX;
        rank[rootX]++;
    }
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    initSet(n);

    for (int i = 0; i < m; i++) {
        int op, a, b;
        scanf("%d %d %d", &op, &a, &b);

        if (op == 0) {
            unionSet(a, b);
        }
        else {
            if (find(a) == find(b))
                printf("YES\n");
            else
                printf("NO\n");
        }
    }

    return 0;
}