#include<stdio.h>

 void linear(int a[100],int n, int x){
    int y = 0;
    for (int i = 0; i < n ; i++){
        if (a[i] == x){
            printf("\nElement %d found at index %d", x, i);
            y = 1;
            break;
            
        }
    if ( y == 0){
        printf("\nElement not found");
    }   
    }
}
int main(){
    int a[100], n, x;
    printf("Enter the size of an array: ");
    scanf("%d", &n);
    printf("Enter the %d elements of the array: ", n);
    for(int i = 0 ; i < n ; i++){
        scanf("%d", &a[i]);
    }
    printf("Enter the element to search: ");
    scanf("%d", &x);

    linear(a, n, x);

    return 0;
}

