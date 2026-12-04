#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define d 256

// =========================================================================
// 1. NAIVE STRING MATCHING ALGORITHM O(N * M)
// =========================================================================
int naiveSearch(const char pattern[], const char text[], int M, int N)
{
    int matches = 0;
    for (int i = 0; i <= N - M; i++)
    {
        int j;
        for (j = 0; j < M; j++)
        {
            if (text[i + j] != pattern[j])
            {
                break;
            }
        }
        if (j == M)
        {
            matches++;
        }
    }
    return matches;
}

// =========================================================================
// 2. RABIN-KARP ALGORITHM (Average O(N + M), Worst O(N * M))
// =========================================================================
int rabinKarpSearch(const char pattern[], const char text[], int M, int N, int q)
{
    int p = 0, t = 0, h = 1;
    int matches = 0;

    for (int i = 0; i < M - 1; i++)
    {
        h = (h * d) % q;
    }

    for (int i = 0; i < M; i++)
    {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (int i = 0; i <= N - M; i++)
    {
        if (p == t)
        {
            int j;
            for (j = 0; j < M; j++)
            {
                if (text[i + j] != pattern[j])
                    break;
            }
            if (j == M)
                matches++;
        }

        if (i < N - M)
        {
            t = (d * (t - text[i] * h) + text[i + M]) % q;
            if (t < 0)
                t += q;
        }
    }
    return matches;
}

// =========================================================================
// 3. KNUTH-MORRIS-PRATT (KMP) ALGORITHM Theta(N + M)
// =========================================================================
void computeLPS(const char pattern[], int M, int lps[])
{
    int len = 0;
    lps[0] = 0;
    int i = 1;

    while (i < M)
    {
        if (pattern[i] == pattern[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            if (len != 0)
            {
                len = lps[len - 1];
            }
            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}

int kmpSearch(const char pattern[], const char text[], int M, int N)
{
    int *lps = (int *)malloc(M * sizeof(int));
    computeLPS(pattern, M, lps);

    int i = 0, j = 0, matches = 0;
    while (i < N)
    {
        if (pattern[j] == text[i])
        {
            j++;
            i++;
        }
        if (j == M)
        {
            matches++;
            j = lps[j - 1];
        }
        else if (i < N && pattern[j] != text[i])
        {
            if (j != 0)
            {
                j = lps[j - 1];
            }
            else
            {
                i++;
            }
        }
    }

    free(lps);
    return matches;
}

int main()
{
    int N = 100000; // Text length = 100,000
    int M = 500;    // Pattern length = 500
    int runs = 50;  // Repeat to get measurable CPU time

    char *text = (char *)malloc((N + 1) * sizeof(char));
    char *pattern = (char *)malloc((M + 1) * sizeof(char));

    // --- CASE A: WORST-CASE REPETITIVE TEXT ("AAAA...B") ---
    memset(text, 'A', N);
    text[N] = '\0';
    memset(pattern, 'A', M - 1);
    pattern[M - 1] = 'B';
    pattern[M] = '\0';

    clock_t start, end;
    int cNaive = 0, cRK = 0, cKMP = 0;

    start = clock();
    for (int r = 0; r < runs; r++)
        cNaive = naiveSearch(pattern, text, M, N);
    end = clock();
    double tNaiveWorst = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    for (int r = 0; r < runs; r++)
        cRK = rabinKarpSearch(pattern, text, M, N, 101);
    end = clock();
    double tRKWorst = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    for (int r = 0; r < runs; r++)
        cKMP = kmpSearch(pattern, text, M, N);
    end = clock();
    double tKMPWorst = ((double)(end - start)) / CLOCKS_PER_SEC;

    // --- CASE B: RANDOM TEXT ---
    srand(42);
    for (int i = 0; i < N; i++)
        text[i] = 'A' + (rand() % 26);
    for (int i = 0; i < M; i++)
        pattern[i] = text[1000 + i]; // Embed valid pattern

    start = clock();
    for (int r = 0; r < runs; r++)
        cNaive = naiveSearch(pattern, text, M, N);
    end = clock();
    double tNaiveRand = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    for (int r = 0; r < runs; r++)
        cRK = rabinKarpSearch(pattern, text, M, N, 101);
    end = clock();
    double tRKRand = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    for (int r = 0; r < runs; r++)
        cKMP = kmpSearch(pattern, text, M, N);
    end = clock();
    double tKMPRand = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("=== String Matching Performance Comparison (N = %d, M = %d, %d runs) ===\n\n", N, M, runs);
    printf("Algorithm   | Worst-Case Repetitive (sec) | Random Text (sec)\n");
    printf("---------------------------------------------------------------\n");
    printf("Naive       | %-27f | %f\n", tNaiveWorst, tNaiveRand);
    printf("Rabin-Karp  | %-27f | %f\n", tRKWorst, tRKRand);
    printf("KMP         | %-27f | %f\n", tKMPWorst, tKMPRand);

    free(text);
    free(pattern);
    return 0;
}
