#include <stdio.h>
#include <stdlib.h>

int count = 0;
int cmp(const void *a, const void *b) { return (*(int *)a - *(int *)b); }

void sumOfSubsets(int set[], int sub[], int n, int sz, int cur, int idx, int target, int rem)
{
    if (cur == target)
    {
        printf("Solution %d: { ", ++count);
        for (int i = 0; i < sz; i++)
            printf("%d ", sub[i]);
        printf("}\n");
        return;
    }
    if (idx >= n || cur + rem < target || cur + set[idx] > target)
        return;

    sub[sz] = set[idx];
    sumOfSubsets(set, sub, n, sz + 1, cur + set[idx], idx + 1, target, rem - set[idx]);
    sumOfSubsets(set, sub, n, sz, cur, idx + 1, target, rem - set[idx]);
}

int main()
{
    int n, target, total = 0;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int *set = (int *)malloc(n * sizeof(int));
    int *sub = (int *)malloc(n * sizeof(int));
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &set[i]);
        total += set[i];
    }

    printf("Enter target sum: ");
    scanf("%d", &target);

    qsort(set, n, sizeof(int), cmp);
    printf("\n");
    sumOfSubsets(set, sub, n, 0, 0, 0, target, total);
    if (count == 0)
        printf("No subset found.\n");

    free(set);
    free(sub);
    return 0;
}
