#include <stdio.h>

int main()
{
    int x,y,s;
       for(x=5;x>=1;x--)
        {
            for(s=5;s>x;s--)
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


