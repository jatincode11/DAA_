#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct
{
    int id;
    int weight;
    int value;
    double ratio;
} Item;

int max(int a, int b)
{
    return (a > b) ? a : b;
}

// Sort items by value/weight ratio descending (helps both Backtracking bound & Branch-and-Bound)
int compareRatio(const void *a, const void *b)
{
    Item *i1 = (Item *)a;
    Item *i2 = (Item *)b;
    if (i2->ratio > i1->ratio)
        return 1;
    if (i2->ratio < i1->ratio)
        return -1;
    return 0;
}

// Fractional upper bound function used by both Backtracking and Branch-and-Bound
double computeBound(Item items[], int n, int W, int level, int currentWeight, int currentProfit)
{
    if (currentWeight >= W)
        return 0;

    double profitBound = currentProfit;
    int j = level;
    int totalWeight = currentWeight;

    while (j < n && totalWeight + items[j].weight <= W)
    {
        totalWeight += items[j].weight;
        profitBound += items[j].value;
        j++;
    }

    if (j < n)
    {
        profitBound += (double)(W - totalWeight) * items[j].ratio;
    }

    return profitBound;
}

// =========================================================================
// 1. BACKTRACKING APPROACH (DFS with Upper-Bound Pruning)
// =========================================================================
int btMaxProfit = 0;
long btNodesVisited = 0;

void knapsackBacktrackUtil(Item items[], int n, int W, int level, int currWeight, int currProfit)
{
    btNodesVisited++;

    if (currWeight <= W && currProfit > btMaxProfit)
    {
        btMaxProfit = currProfit;
    }

    if (level == n)
        return;

    // Prune if upper bound cannot beat best profit found so far
    if (computeBound(items, n, W, level, currWeight, currProfit) <= btMaxProfit)
    {
        return;
    }

    // Left branch: Include item[level]
    if (currWeight + items[level].weight <= W)
    {
        knapsackBacktrackUtil(items, n, W, level + 1,
                              currWeight + items[level].weight,
                              currProfit + items[level].value);
    }

    // Right branch: Exclude item[level]
    knapsackBacktrackUtil(items, n, W, level + 1, currWeight, currProfit);
}

int knapsackBacktracking(Item items[], int n, int W)
{
    btMaxProfit = 0;
    btNodesVisited = 0;
    knapsackBacktrackUtil(items, n, W, 0, 0, 0);
    return btMaxProfit;
}

// =========================================================================
// 2. BRANCH-AND-BOUND APPROACH (Best-First Search via Max-Heap on Bound)
// =========================================================================
typedef struct
{
    int level;
    int profit;
    int weight;
    double bound;
} BBNode;

typedef struct
{
    BBNode *arr;
    int size;
    int capacity;
} MaxHeap;

MaxHeap *createHeap(int capacity)
{
    MaxHeap *h = (MaxHeap *)malloc(sizeof(MaxHeap));
    h->arr = (BBNode *)malloc(capacity * sizeof(BBNode));
    h->size = 0;
    h->capacity = capacity;
    return h;
}

void pushHeap(MaxHeap *h, BBNode node)
{
    if (h->size == h->capacity)
    {
        h->capacity *= 2;
        h->arr = (BBNode *)realloc(h->arr, h->capacity * sizeof(BBNode));
    }
    int i = h->size++;
    h->arr[i] = node;
    while (i != 0 && h->arr[(i - 1) / 2].bound < h->arr[i].bound)
    {
        BBNode temp = h->arr[i];
        h->arr[i] = h->arr[(i - 1) / 2];
        h->arr[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
}

BBNode popHeap(MaxHeap *h)
{
    BBNode root = h->arr[0];
    h->arr[0] = h->arr[--h->size];
    int i = 0;
    while (true)
    {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < h->size && h->arr[left].bound > h->arr[largest].bound)
            largest = left;
        if (right < h->size && h->arr[right].bound > h->arr[largest].bound)
            largest = right;
        if (largest == i)
            break;
        BBNode temp = h->arr[i];
        h->arr[i] = h->arr[largest];
        h->arr[largest] = temp;
        i = largest;
    }
    return root;
}

long bbNodesVisited = 0;

int knapsackBranchAndBound(Item items[], int n, int W)
{
    bbNodesVisited = 0;
    MaxHeap *pq = createHeap(1024);

    BBNode u, v;
    u.level = -1;
    u.profit = 0;
    u.weight = 0;
    u.bound = computeBound(items, n, W, 0, 0, 0);
    pushHeap(pq, u);

    int maxProfit = 0;

    while (pq->size > 0)
    {
        u = popHeap(pq);
        bbNodesVisited++;

        if (u.bound <= maxProfit || u.level == n - 1)
        {
            continue;
        }

        // Branch 1: Include next item (u.level + 1)
        v.level = u.level + 1;
        v.weight = u.weight + items[v.level].weight;
        v.profit = u.profit + items[v.level].value;

        if (v.weight <= W && v.profit > maxProfit)
        {
            maxProfit = v.profit;
        }
        v.bound = computeBound(items, n, W, v.level + 1, v.weight, v.profit);
        if (v.bound > maxProfit)
        {
            pushHeap(pq, v);
        }

        // Branch 2: Exclude next item (u.level + 1)
        v.weight = u.weight;
        v.profit = u.profit;
        v.bound = computeBound(items, n, W, v.level + 1, v.weight, v.profit);
        if (v.bound > maxProfit)
        {
            pushHeap(pq, v);
        }
    }

    free(pq->arr);
    free(pq);
    return maxProfit;
}

// =========================================================================
// 3. DYNAMIC PROGRAMMING APPROACH (Bottom-Up Tabulation)
// =========================================================================
int knapsackDP(Item items[], int n, int W)
{
    int **dp = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++)
    {
        dp[i] = (int *)calloc((W + 1), sizeof(int));
    }

    for (int i = 1; i <= n; i++)
    {
        for (int w = 1; w <= W; w++)
        {
            if (items[i - 1].weight <= w)
            {
                dp[i][w] = max(items[i - 1].value + dp[i - 1][w - items[i - 1].weight],
                               dp[i - 1][w]);
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    int ans = dp[n][W];
    for (int i = 0; i <= n; i++)
        free(dp[i]);
    free(dp);
    return ans;
}

int main()
{
    int n = 18;
    int W = 120;
    Item items[18] = {
        {1, 12, 48, 0}, {2, 18, 60, 0}, {3, 25, 85, 0}, {4, 10, 32, 0}, {5, 15, 50, 0}, {6, 22, 66, 0}, {7, 8, 28, 0}, {8, 30, 90, 0}, {9, 14, 42, 0}, {10, 19, 55, 0}, {11, 21, 61, 0}, {12, 9, 25, 0}, {13, 16, 44, 0}, {14, 24, 64, 0}, {15, 11, 29, 0}, {16, 27, 70, 0}, {17, 13, 33, 0}, {18, 20, 48, 0}};

    for (int i = 0; i < n; i++)
    {
        items[i].ratio = (double)items[i].value / items[i].weight;
    }
    // Sort items by value/weight ratio descending
    qsort(items, n, sizeof(Item), compareRatio);

    int iterations = 10000;
    clock_t start, end;
    int profitBT = 0, profitBB = 0, profitDP = 0;

    // 1. Backtracking
    start = clock();
    for (int i = 0; i < iterations; i++)
    {
        profitBT = knapsackBacktracking(items, n, W);
    }
    end = clock();
    double timeBT = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 2. Branch-and-Bound
    start = clock();
    for (int i = 0; i < iterations; i++)
    {
        profitBB = knapsackBranchAndBound(items, n, W);
    }
    end = clock();
    double timeBB = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 3. Dynamic Programming
    start = clock();
    for (int i = 0; i < iterations; i++)
    {
        profitDP = knapsackDP(items, n, W);
    }
    end = clock();
    double timeDP = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("--- 0/1 Knapsack Paradigm Comparison (N = %d, W = %d, %d runs) ---\n\n", n, W, iterations);
    printf("Method             | Optimal Profit | Nodes Explored | Time (sec)\n");
    printf("-------------------------------------------------------------------\n");
    printf("Backtracking       | %-14d | %-14ld | %f\n", profitBT, btNodesVisited, timeBT);
    printf("Branch-and-Bound   | %-14d | %-14ld | %f\n", profitBB, bbNodesVisited, timeBB);
    printf("Dynamic Programming| %-14d | N/A (Table)    | %f\n", profitDP, timeDP);

    return 0;
}
