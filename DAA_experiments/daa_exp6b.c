#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>

#define V 6
#define E 9

struct Edge
{
    int src, dest, weight;
};

// --- BELLMAN-FORD ALGORITHM O(V * E) ---
void bellmanFord(struct Edge edges[], int numEdges, int src, int dist[], bool printOutput)
{
    for (int i = 0; i < V; i++)
    {
        dist[i] = INT_MAX;
    }
    dist[src] = 0;

    // Step 1: Relax all edges |V| - 1 times
    for (int i = 1; i <= V - 1; i++)
    {
        bool updated = false;
        for (int j = 0; j < numEdges; j++)
        {
            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;
            if (dist[u] != INT_MAX && dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
        if (!updated)
            break; // Early exit optimization if no distances changed
    }

    // Step 2: Check for negative-weight cycles on the V-th iteration
    for (int j = 0; j < numEdges; j++)
    {
        int u = edges[j].src;
        int v = edges[j].dest;
        int w = edges[j].weight;
        if (dist[u] != INT_MAX && dist[u] + w < dist[v])
        {
            if (printOutput)
            {
                printf("Graph contains a negative-weight cycle!\n");
            }
            return;
        }
    }

    if (printOutput)
    {
        printf("Bellman-Ford Shortest Distances (Source: %d):\n", src);
        for (int i = 0; i < V; i++)
        {
            printf("Vertex %d -> %d\n", i, dist[i]);
        }
    }
}

// --- DIJKSTRA'S ALGORITHM O(V^2) (For Comparison) ---
void dijkstra(int graph[V][V], int src, int dist[])
{
    bool visited[V];
    for (int i = 0; i < V; i++)
    {
        dist[i] = INT_MAX;
        visited[i] = false;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++)
    {
        int min = INT_MAX, u = -1;
        for (int v = 0; v < V; v++)
        {
            if (!visited[v] && dist[v] <= min)
            {
                min = dist[v];
                u = v;
            }
        }
        if (u == -1)
            break;
        visited[u] = true;

        for (int v = 0; v < V; v++)
        {
            if (!visited[v] && graph[u][v] != 0 && dist[u] != INT_MAX && dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
}

int main()
{
    // Directed graph with non-negative weights (so both algorithms can be compared fairly)
    struct Edge edges[E] = {
        {0, 1, 4}, {0, 2, 2}, {1, 2, 1}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}};

    int graph[V][V] = {0};
    for (int i = 0; i < E; i++)
    {
        graph[edges[i].src][edges[i].dest] = edges[i].weight;
    }

    int distBF[V], distDijk[V];

    // Print shortest paths once
    bellmanFord(edges, E, 0, distBF, true);

    // Run 100,000 iterations to measure timing difference clearly
    int iterations = 100000;
    clock_t start, end;

    start = clock();
    for (int i = 0; i < iterations; i++)
    {
        bellmanFord(edges, E, 0, distBF, false);
    }
    end = clock();
    double timeBF = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < iterations; i++)
    {
        dijkstra(graph, 0, distDijk);
    }
    end = clock();
    double timeDijk = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\n--- Performance Comparison (%d runs) ---\n", iterations);
    printf("Bellman-Ford Execution Time : %f seconds\n", timeBF);
    printf("Dijkstra Execution Time     : %f seconds\n", timeDijk);

    return 0;
}
