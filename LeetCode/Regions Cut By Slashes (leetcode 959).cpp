#include <stdlib.h>

typedef struct {
    int* parent;
} UnionFind;

int find(UnionFind* uf, int x) {
    if (uf->parent[x] != x)
        uf->parent[x] = find(uf, uf->parent[x]);
    return uf->parent[x];
}

void unite(UnionFind* uf, int a, int b) {
    int rootA = find(uf, a);
    int rootB = find(uf, b);

    if (rootA != rootB)
        uf->parent[rootA] = rootB;
}

int regionsBySlashes(char** grid, int gridSize) {

    int totalNodes = 4 * gridSize * gridSize;

    UnionFind uf;
    uf.parent = (int*)malloc(sizeof(int) * totalNodes);

    for (int i = 0; i < totalNodes; i++)
        uf.parent[i] = i;

    for (int r = 0; r < gridSize; r++) {
        for (int c = 0; c < gridSize; c++) {

            int root = 4 * (r * gridSize + c);

            char ch = grid[r][c];

            // 현재 칸 내부 연결
            if (ch == ' ') {
                unite(&uf, root + 0, root + 1);
                unite(&uf, root + 1, root + 2);
                unite(&uf, root + 2, root + 3);
            }
            else if (ch == '/') {
                unite(&uf, root + 0, root + 3);
                unite(&uf, root + 1, root + 2);
            }
            else { // '\'
                unite(&uf, root + 0, root + 1);
                unite(&uf, root + 2, root + 3);
            }

            // 아래 칸과 연결
            if (r + 1 < gridSize) {
                int down = 4 * ((r + 1) * gridSize + c);
                unite(&uf, root + 2, down + 0);
            }

            // 오른쪽 칸과 연결
            if (c + 1 < gridSize) {
                int right = 4 * (r * gridSize + (c + 1));
                unite(&uf, root + 1, right + 3);
            }
        }
    }

    int regions = 0;

    for (int i = 0; i < totalNodes; i++) {
        if (find(&uf, i) == i)
            regions++;
    }

    free(uf.parent);

    return regions;
}