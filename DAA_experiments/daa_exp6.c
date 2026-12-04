#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define MAX 20

void printPath(int parent[], int j)
{
    if (parent[j] == -1)
    {
        printf("%d", j);
        return;
    }
    printPath(parent, parent[j]);
    printf(" -> %d", j);
}

int main()
{
    int V, E, src, graph[MAX][MAX] = {0};
    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &V, &E);

    printf("Enter edges (u v weight):\n");
    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        graph[u][v] = w;
        graph[v][u] = w; // Remove this line if directed graph
    }

    printf("Enter source vertex: ");
    scanf("%d", &src);

    int dist[MAX], parent[MAX];
    bool visited[MAX];
    for (int i = 0; i < V; i++)
    {
        dist[i] = INT_MAX;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++)
    {
        int min = INT_MAX, u = -1;
        for (int v = 0; v < V; v++)
            if (!visited[v] && dist[v] <= min)
            {
                min = dist[v];
                u = v;
            }
        if (u == -1)
            break;
        visited[u] = true;

        for (int v = 0; v < V; v++)
        {
            if (!visited[v] && graph[u][v] && dist[u] != INT_MAX && dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\nVertex\tDistance\tShortest Path\n");
    for (int i = 0; i < V; i++)
    {
        printf("%d\t%d\t\t", i, dist[i]);
        printPath(parent, i);
        printf("\n");
    }
    return 0;
}
