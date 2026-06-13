#include <stdio.h>

#define MAX_N 51
#define MAX_M 51

int parent[MAX_N];
int rankArr[MAX_N];

int party[MAX_M][MAX_N];
int partySize[MAX_M];

int truth[MAX_N];
int truthCount;

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

void unionSet(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY)
        return;

    if (rankArr[rootX] < rankArr[rootY]) {
        parent[rootX] = rootY;
    }
    else if (rankArr[rootX] > rankArr[rootY]) {
        parent[rootY] = rootX;
    }
    else {
        parent[rootY] = rootX;
        rankArr[rootX]++;
    }
}

int main() {

    int N, M;
    scanf("%d %d", &N, &M);

    for (int i = 1; i <= N; i++) {
        parent[i] = i;
        rankArr[i] = 0;
    }

    scanf("%d", &truthCount);

    for (int i = 0; i < truthCount; i++) {
        scanf("%d", &truth[i]);
    }

    for (int i = 0; i < M; i++) {

        scanf("%d", &partySize[i]);

        for (int j = 0; j < partySize[i]; j++) {
            scanf("%d", &party[i][j]);
        }

        for (int j = 1; j < partySize[i]; j++) {
            unionSet(party[i][0], party[i][j]);
        }
    }

    int answer = 0;

    for (int i = 0; i < M; i++) {

        int canLie = 1;

        for (int j = 0; j < partySize[i] && canLie; j++) {

            int personRoot = find(party[i][j]);

            for (int k = 0; k < truthCount; k++) {

                if (personRoot == find(truth[k])) {
                    canLie = 0;
                    break;
                }
            }
        }

        if (canLie)
            answer++;
    }

    printf("%d\n", answer);

    return 0;
}