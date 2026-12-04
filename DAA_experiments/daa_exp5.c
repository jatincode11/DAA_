#include <stdio.h>
#include <limits.h>

#define MAX 20

void printOptimalParens(int s[MAX][MAX], int i, int j)
{
    if (i == j)
        printf("A%d", i);
    else
    {
        printf("(");
        printOptimalParens(s, i, s[i][j]);
        printOptimalParens(s, s[i][j] + 1, j);
        printf(")");
    }
}

int main()
{
    int n, p[MAX];
    printf("Enter number of matrices: ");
    scanf("%d", &n);

    printf("Enter %d dimensions (p[0] to p[%d]): ", n + 1, n);
    for (int i = 0; i <= n; i++)
        scanf("%d", &p[i]);

    int m[MAX][MAX] = {0}, s[MAX][MAX] = {0};

    for (int L = 2; L <= n; L++)
    {
        for (int i = 1; i <= n - L + 1; i++)
        {
            int j = i + L - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++)
            {
                int cost = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (cost < m[i][j])
                {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    int seqCost = 0;
    for (int i = 2; i <= n; i++)
        seqCost += p[0] * p[i - 1] * p[i];

    printf("\nSequential Left-to-Right Cost : %d scalar multiplications\n", seqCost);
    printf("Optimal DP Parenthesization   : ");
    printOptimalParens(s, 1, n);
    printf("\nMinimum Scalar Multiplications: %d scalar multiplications\n", m[1][n]);
    return 0;
}
