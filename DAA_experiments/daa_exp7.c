#include <stdio.h>
#include <stdlib.h>

struct Item
{
    int weight, value;
    double ratio;
};

int max(int a, int b) { return (a > b) ? a : b; }

int cmpRatio(const void *a, const void *b)
{
    double r1 = ((struct Item *)a)->ratio, r2 = ((struct Item *)b)->ratio;
    return (r2 > r1) - (r2 < r1);
}

int main()
{
    int n, W;
    printf("Enter number of items: ");
    scanf("%d", &n);

    struct Item *items = (struct Item *)malloc(n * sizeof(struct Item));
    for (int i = 0; i < n; i++)
    {
        printf("Enter weight and value for item %d: ", i + 1);
        scanf("%d %d", &items[i].weight, &items[i].value);
        items[i].ratio = (double)items[i].value / items[i].weight;
    }
    printf("Enter knapsack capacity W: ");
    scanf("%d", &W);

    // Dynamic Programming (Optimal)
    int dp[n + 1][W + 1];
    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= W; w++)
        {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (items[i - 1].weight <= w)
                dp[i][w] = max(items[i - 1].value + dp[i - 1][w - items[i - 1].weight], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    // Greedy (Ratio-based)
    qsort(items, n, sizeof(struct Item), cmpRatio);
    int curW = 0, greedyVal = 0;
    for (int i = 0; i < n; i++)
    {
        if (curW + items[i].weight <= W)
        {
            curW += items[i].weight;
            greedyVal += items[i].value;
        }
    }

    printf("\nGreedy Profit (Ratio-based) : %d\n", greedyVal);
    printf("DP Optimal Profit           : %d\n", dp[n][W]);
    free(items);
    return 0;
}
