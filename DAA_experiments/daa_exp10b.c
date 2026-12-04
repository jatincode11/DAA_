#include <stdio.h>
#include <string.h>

int main()
{
    char text[500], pattern[100];
    printf("Enter text string: ");
    scanf("%s", text);
    printf("Enter pattern string: ");
    scanf("%s", pattern);

    int M = strlen(pattern), N = strlen(text);
    int lps[100], len = 0, i = 1;
    lps[0] = 0;

    while (i < M)
    {
        if (pattern[i] == pattern[len])
            lps[i++] = ++len;
        else if (len != 0)
            len = lps[len - 1];
        else
            lps[i++] = 0;
    }

    printf("\nLPS Array: [ ");
    for (int k = 0; k < M; k++)
        printf("%d ", lps[k]);
    printf("]\n");

    i = 0;
    int j = 0, matches = 0;
    while (i < N)
    {
        if (pattern[j] == text[i])
        {
            j++;
            i++;
        }
        if (j == M)
        {
            printf("Pattern found at index %d\n", i - j);
            matches++;
            j = lps[j - 1];
        }
        else if (i < N && pattern[j] != text[i])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
    printf("Total Valid Matches: %d\n", matches);
    return 0;
}
