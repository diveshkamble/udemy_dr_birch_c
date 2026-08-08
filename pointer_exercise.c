#include<stdio.h>
int main(){

    int x = 10;
    int *x_ptr = &x;
    printf("Value of x: %d\n",x );
    printf("Address of x: %p\n\n", &x);

    printf("Value of x_ptr: %p\n", x_ptr);
    printf("Address of x_ptr: %p\n\n", &x_ptr);

    printf("After operation:\n\n\n");
    *x_ptr = 13;

    printf("Value of x: %d\n",x );
    printf("Address of x: %p\n\n", &x);

    printf("Value of x_ptr: %p\n", x_ptr);
    printf("Address of x_ptr: %p\n\n", &x_ptr);



    return 0;
}