#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int board[20], solutions = 0;

bool isSafe(int row, int col)
{
    for (int i = 0; i < row; i++)
        if (board[i] == col || abs(board[i] - col) == abs(i - row))
            return false;
    return true;
}

void solve(int row, int n)
{
    if (row == n)
    {
        printf("\nSolution %d:\n", ++solutions);
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
                printf(board[i] == j ? " Q " : " . ");
            printf("\n");
        }
        return;
    }
    for (int col = 0; col < n; col++)
    {
        if (isSafe(row, col))
        {
            board[row] = col;
            solve(row + 1, n);
        }
    }
}

int main()
{
    int n;
    printf("Enter number of queens (N): ");
    scanf("%d", &n);
    solve(0, n);
    printf("\nTotal valid solutions for N = %d: %d\n", n, solutions);
    return 0;
}
