#include <stdio.h>

int adj[20][20], visited[20], q[20], f = 0, r = -1, n;

void bfs(int start) {
    visited[start] = 1;
    q[++r] = start;

    while (f <= r) {
        int curr = q[f++];
        printf("%d ", curr);
        for (int i = 0; i < n; i++) {
            if (adj[curr][i] == 1 && !visited[i]) {
                visited[i] = 1;
                q[++r] = i;
            }
        }
    }
}

int main() {
    int start, i, j;
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        visited[i] = 0;
        for (j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    printf("BFS Traversal: ");
    bfs(start);
    printf("\n");

    return 0;
}