#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --- MERGE SORT ---
void merge(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(int arr[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// --- QUICK SORT ---
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high)
{
    int pivot = arr[high]; // Last element as pivot
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main()
{
    int n = 50000;
    int *original = (int *)malloc(n * sizeof(int));
    int *arrMerge = (int *)malloc(n * sizeof(int));
    int *arrQuick = (int *)malloc(n * sizeof(int));

    srand(time(NULL));
    for (int i = 0; i < n; i++)
    {
        original[i] = rand() % 100000;
    }

    // Copy the exact same dataset for both algorithms
    memcpy(arrMerge, original, n * sizeof(int));
    memcpy(arrQuick, original, n * sizeof(int));

    clock_t start, end;

    // 1. Measure Merge Sort
    start = clock();
    mergeSort(arrMerge, 0, n - 1);
    end = clock();
    double timeMerge = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 2. Measure Quick Sort
    start = clock();
    quickSort(arrQuick, 0, n - 1);
    end = clock();
    double timeQuick = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("--- Performance Comparison (N = %d elements) ---\n", n);
    printf("Merge Sort Time : %f seconds\n", timeMerge);
    printf("Quick Sort Time : %f seconds\n", timeQuick);

    free(original);
    free(arrMerge);
    free(arrQuick);
    return 0;
}
