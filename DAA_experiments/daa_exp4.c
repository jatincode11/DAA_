#include <stdio.h>
#include <stdlib.h>

struct Activity
{
    int id, start, finish;
};

int compareFinish(const void *a, const void *b)
{
    return ((struct Activity *)a)->finish - ((struct Activity *)b)->finish;
}

int main()
{
    int n;
    printf("Enter number of activities: ");
    scanf("%d", &n);

    struct Activity *arr = (struct Activity *)malloc(n * sizeof(struct Activity));
    for (int i = 0; i < n; i++)
    {
        arr[i].id = i + 1;
        printf("Enter start and finish time for Activity %d: ", i + 1);
        scanf("%d %d", &arr[i].start, &arr[i].finish);
    }

    qsort(arr, n, sizeof(struct Activity), compareFinish);

    printf("\nSorted Activities (ID : [Start, Finish]):\n");
    for (int i = 0; i < n; i++)
        printf("A%d : [%d, %d]\n", arr[i].id, arr[i].start, arr[i].finish);

    printf("\nSelected Non-Overlapping Activities:\n");
    int last = 0, count = 1;
    printf("A%d [%d, %d]\n", arr[0].id, arr[0].start, arr[0].finish);

    for (int i = 1; i < n; i++)
    {
        if (arr[i].start >= arr[last].finish)
        {
            printf("A%d [%d, %d]\n", arr[i].id, arr[i].start, arr[i].finish);
            last = i;
            count++;
        }
    }
    printf("\nMaximum number of compatible activities: %d\n", count);
    free(arr);
    return 0;
}
