#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

int minCostConnectPoints(int** points, int pointsSize, int* pointsColSize) {
    int n = pointsSize;

    bool* visited = (bool*)calloc(n, sizeof(bool));
    int* minDist = (int*)malloc(sizeof(int)*n);

    for(int i = 0; i < n; i++){
        minDist[i] = INT_MAX;
    }
    minDist[0] = 0;

    int answer = 0;

    for(int count = 0; count < n; count++){
        int u = -1; // 이번 반복 중 MST에 포함할 정점
        for(int i = 0; i < n; i++){
            // 아직 방문이 되지 않았음 && (아직 후보가 없음 || 더 작은 비용으로 연결 가능한 정점 발견)
            if(!visited[i] && (u == -1 || minDist[i] < minDist[u])){
                u = i;
            }
        }
        visited[u] = true;
        answer += minDist[u];

        int x1 = points[u][0];
        int y1 = points[u][1];

        for(int v = 0; v < n; v++){
            if(!visited[v]){
                int x2 = points[v][0];
                int y2 = points[v][1];
                
                int dist = abs(x1 - x2) + abs(y1 - y2);
                if(dist < minDist[v]){
                    minDist[v] = dist;
                }
            }
        }
    }
    free(visited);
    free(minDist);

    return answer;    
}