#include <stdbool.h>
#include <stdlib.h>

void dfs(int** isConnected, int n, bool* visited, int city) {
    visited[city] = true;
    for (int neighbor = 0; neighbor < n; neighbor++) {
        if (isConnected[city][neighbor] == 1 && !visited[neighbor]) {
            dfs(isConnected, n, visited, neighbor);
        }
    }
}

int findCircleNum(int** isConnected, int isConnectedSize, int* isConnectedColSize) {
    int n = isConnectedSize;
    bool* visited = (bool*)calloc(n, sizeof(bool));
    int provinces = 0;
    
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            provinces++;
            dfs(isConnected, n, visited, i);
        }
    }
    
    free(visited);
    return provinces;
}