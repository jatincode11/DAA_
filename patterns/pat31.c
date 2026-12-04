#include <stdio.h>

int main() {
    int i, j, n = 16;

    for(i = 1; i <= 4; i++) {
        for(j = 1; j <= 4; j++) {
            printf("%d ", n);
            n--;
        }
        printf("\n");
    }

    return 0;
}