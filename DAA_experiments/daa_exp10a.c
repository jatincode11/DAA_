#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define d 256

int main()
{
    char text[500], pattern[100];
    int q = 101;
    printf("Enter text string: ");
    scanf("%s", text);
    printf("Enter pattern string: ");
    scanf("%s", pattern);

    int M = strlen(pattern), N = strlen(text);
    int p = 0, t = 0, h = 1, matches = 0, spurious = 0;

    for (int i = 0; i < M - 1; i++)
        h = (h * d) % q;
    for (int i = 0; i < M; i++)
    {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    printf("\n");
    for (int i = 0; i <= N - M; i++)
    {
        if (p == t)
        {
            bool ok = true;
            for (int j = 0; j < M; j++)
                if (text[i + j] != pattern[j])
                {
                    ok = false;
                    break;
                }
            if (ok)
            {
                printf("Pattern found at index %d\n", i);
                matches++;
            }
            else
                spurious++;
        }
        if (i < N - M)
        {
            t = (d * (t - text[i] * h) + text[i + M]) % q;
            if (t < 0)
                t += q;
        }
    }
    printf("Total Valid Matches: %d | Spurious Hits: %d\n", matches, spurious);
    return 0;
}
