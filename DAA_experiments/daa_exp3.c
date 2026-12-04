#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int **allocateMatrix(int n)
{
    int **mat = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
        mat[i] = (int *)calloc(n, sizeof(int));
    return mat;
}

void freeMatrix(int **mat, int n)
{
    for (int i = 0; i < n; i++)
        free(mat[i]);
    free(mat);
}

// --- TRADITIONAL MATRIX MULTIPLICATION O(n^3) ---
void traditionalMultiply(int **A, int **B, int **C, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int sum = 0;
            for (int k = 0; k < n; k++)
            {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
}

// --- HELPER FUNCTIONS FOR STRASSEN'S ---
void addMatrix(int **A, int **B, int **C, int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

void subMatrix(int **A, int **B, int **C, int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}

// --- STRASSEN'S MATRIX MULTIPLICATION O(n^2.81) ---
void strassenMultiply(int **A, int **B, int **C, int n)
{
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    int **A11 = allocateMatrix(k), **A12 = allocateMatrix(k), **A21 = allocateMatrix(k), **A22 = allocateMatrix(k);
    int **B11 = allocateMatrix(k), **B12 = allocateMatrix(k), **B21 = allocateMatrix(k), **B22 = allocateMatrix(k);
    int **C11 = allocateMatrix(k), **C12 = allocateMatrix(k), **C21 = allocateMatrix(k), **C22 = allocateMatrix(k);
    int **P1 = allocateMatrix(k), **P2 = allocateMatrix(k), **P3 = allocateMatrix(k), **P4 = allocateMatrix(k);
    int **P5 = allocateMatrix(k), **P6 = allocateMatrix(k), **P7 = allocateMatrix(k);
    int **tempA = allocateMatrix(k), **tempB = allocateMatrix(k);

    // Divide matrices into 4 sub-matrices
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    // 7 Strassen Products:
    // P1 = A11 * (B12 - B22)
    subMatrix(B12, B22, tempB, k);
    strassenMultiply(A11, tempB, P1, k);

    // P2 = (A11 + A12) * B22
    addMatrix(A11, A12, tempA, k);
    strassenMultiply(tempA, B22, P2, k);

    // P3 = (A21 + A22) * B11
    addMatrix(A21, A22, tempA, k);
    strassenMultiply(tempA, B11, P3, k);

    // P4 = A22 * (B21 - B11)
    subMatrix(B21, B11, tempB, k);
    strassenMultiply(A22, tempB, P4, k);

    // P5 = (A11 + A22) * (B11 + B22)
    addMatrix(A11, A22, tempA, k);
    addMatrix(B11, B22, tempB, k);
    strassenMultiply(tempA, tempB, P5, k);

    // P6 = (A12 - A22) * (B21 + B22)
    subMatrix(A12, A22, tempA, k);
    addMatrix(B21, B22, tempB, k);
    strassenMultiply(tempA, tempB, P6, k);

    // P7 = (A11 - A21) * (B11 + B12)
    subMatrix(A11, A21, tempA, k);
    addMatrix(B11, B12, tempB, k);
    strassenMultiply(tempA, tempB, P7, k);

    // Combine into C quadrants:
    // C11 = P5 + P4 - P2 + P6
    addMatrix(P5, P4, tempA, k);
    subMatrix(tempA, P2, tempB, k);
    addMatrix(tempB, P6, C11, k);

    // C12 = P1 + P2
    addMatrix(P1, P2, C12, k);

    // C21 = P3 + P4
    addMatrix(P3, P4, C21, k);

    // C22 = P5 + P1 - P3 - P7
    addMatrix(P5, P1, tempA, k);
    subMatrix(tempA, P3, tempB, k);
    subMatrix(tempB, P7, C22, k);

    // Merge C quadrants back into C
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }

    // Free allocated sub-matrices
    freeMatrix(A11, k);
    freeMatrix(A12, k);
    freeMatrix(A21, k);
    freeMatrix(A22, k);
    freeMatrix(B11, k);
    freeMatrix(B12, k);
    freeMatrix(B21, k);
    freeMatrix(B22, k);
    freeMatrix(C11, k);
    freeMatrix(C12, k);
    freeMatrix(C21, k);
    freeMatrix(C22, k);
    freeMatrix(P1, k);
    freeMatrix(P2, k);
    freeMatrix(P3, k);
    freeMatrix(P4, k);
    freeMatrix(P5, k);
    freeMatrix(P6, k);
    freeMatrix(P7, k);
    freeMatrix(tempA, k);
    freeMatrix(tempB, k);
}

int main()
{
    int n = 128; // Must be a power of 2
    int **A = allocateMatrix(n);
    int **B = allocateMatrix(n);
    int **C_trad = allocateMatrix(n);
    int **C_strassen = allocateMatrix(n);

    srand(time(NULL));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }
    }

    clock_t start, end;

    // 1. Traditional Multiplication
    start = clock();
    traditionalMultiply(A, B, C_trad, n);
    end = clock();
    double timeTrad = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 2. Strassen's Multiplication
    start = clock();
    strassenMultiply(A, B, C_strassen, n);
    end = clock();
    double timeStrassen = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("--- Performance Comparison (Matrix Size: %d x %d) ---\n", n, n);
    printf("Traditional Multiplication Time : %f seconds\n", timeTrad);
    printf("Strassen's Multiplication Time  : %f seconds\n", timeStrassen);

    freeMatrix(A, n);
    freeMatrix(B, n);
    freeMatrix(C_trad, n);
    freeMatrix(C_strassen, n);
    return 0;
}
