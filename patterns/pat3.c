#include <stdio.h>

int main()
{
    int x,y,s;
       for(x=1;x<=5;x++)
        {
            for(s=5;s>x-1;s--)
            {
                printf(" ");
            }
            for(y=1;y<=x;y++)
            {
                printf("x");
            }
        printf("\n");
        }
    }


