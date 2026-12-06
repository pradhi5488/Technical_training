int *head, *to, *nxt, edgeIdx;
int *disc, *low, timer;
int **bridges, bridgeCount;

void addEdge(int u, int v) {
    to[edgeIdx] = v;
    nxt[edgeIdx] = head[u];
    head[u] = edgeIdx++;
}

void dfsBridges(int u, int parent) {
    disc[u] = low[u] = timer++;
    for (int i = head[u]; i != -1; i = nxt[i]) {
        int v = to[i];
        if (v == parent) continue;
        if (disc[v] == -1) {
            dfsBridges(v, u);
            if (low[v] < low[u]) low[u] = low[v];
            if (low[v] > disc[u]) {
                bridges[bridgeCount] = (int*)malloc(2 * sizeof(int));
                bridges[bridgeCount][0] = u;
                bridges[bridgeCount][1] = v;
                bridgeCount++;
            }
        } else if (disc[v] < low[u]) {
            low[u] = disc[v];
        }
    }
}

int** criticalConnections(int n, int** connections, int connectionsSize, int* connectionsColSize, int* returnSize, int** returnColumnSizes) {
    head = (int*)malloc(n * sizeof(int));
    memset(head, -1, n * sizeof(int));
    to = (int*)malloc(2 * connectionsSize * sizeof(int));
    nxt = (int*)malloc(2 * connectionsSize * sizeof(int));
    edgeIdx = 0;
    
    for (int i = 0; i < connectionsSize; i++) {
        addEdge(connections[i][0], connections[i][1]);
        addEdge(connections[i][1], connections[i][0]);
    }
    
    disc = (int*)malloc(n * sizeof(int));
    low = (int*)malloc(n * sizeof(int));
    memset(disc, -1, n * sizeof(int));
    bridges = (int**)malloc(connectionsSize * sizeof(int*));
    timer = 0;
    bridgeCount = 0;
    
    dfsBridges(0, -1);
    
    *returnSize = bridgeCount;
    *returnColumnSizes = (int*)malloc(bridgeCount * sizeof(int));
    for (int i = 0; i < bridgeCount; i++) (*returnColumnSizes)[i] = 2;
    
    free(head); free(to); free(nxt); free(disc); free(low);
    return bridges;
}