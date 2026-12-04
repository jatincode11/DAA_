#include <stdio.h>
#define MAX 30

int w[MAX], n, target, chosen[MAX];

void subset(int index, int sum) {
    int i;
    if(sum==target) {
        printf("{ ");
        for(i=0;i<n;i++) if(chosen[i]) printf("%d ",w[i]);
        printf("}\n");
        return;
    }
    if(index==n || sum>target) return;

    chosen[index]=1;
    subset(index+1,sum+w[index]);
    chosen[index]=0;
    subset(index+1,sum);
}

int main(void) {
    int i;
    printf("Enter number of positive elements: "); scanf("%d",&n);
    if(n<1 || n>MAX) return 0;
    printf("Enter elements:\n");
    for(i=0;i<n;i++) scanf("%d",&w[i]);
    printf("Enter target sum: "); scanf("%d",&target);
    printf("Subsets with required sum:\n");
    subset(0,0);
    return 0;
}
