#include <stdio.h>

int adj[20][20], visited[20], n;

void dfs(int v) {
    visited[v] = 1;
    for (int i = 0; i < n; i++) {
        if (adj[v][i] == 1 && !visited[i]) {
            dfs(i);
        }
    }
}

int main() {
    int i, j;
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        visited[i] = 0;
        for (j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    dfs(0);

    for (i = 0; i < n; i++) {
        if (visited[i] == 0) {
            printf("Graph is not connected\n");
            return 0;
        }
    }
    printf("Graph is connected\n");
    return 0;
}