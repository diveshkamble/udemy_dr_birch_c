#include<stdio.h>
#define F fflush(stdout)
#define ADDITION 1
#define SUBTRACTION 2
#define DIVISION 3
#define MULTIPLICATION 4
/*
addition
subtraction
division
multiplication
*/

void addition(int *target, int a, int b){
    *target = a + b;
    return;
}
void subtraction(int *target, int a, int b){
    *target = a - b;
    return;
}
void division(int *target, int a, int b){
    *target = a / b;
    return;
}
void multiplication(int *target, int a, int b){
    *target = a * b;
    return;
}

int main(){
    int x, y,op, result;
    void (*fp)(int*, int, int); // function pointer
    printf("Press 1 for addition\nPress 2 for subtraction\nPress 3 for division\nPress 4 for multiplication\nPress 0 to quit: ");
    scanf("%d",&op);
    if(op == 0)
    {
        return 0;
    }
    printf("Number 1: "); F;
    scanf("%d", &x);
    printf("Number 2: "); F;
    scanf("%d", &y);

    switch(op){
        case ADDITION:
            fp = addition;
            break;
        case SUBTRACTION:
            fp = subtraction;
            break;
        case DIVISION:
            fp = division;
            break;
        case MULTIPLICATION:
            fp = multiplication;
            break;
        default:
            return 0;

    }

    (fp)(&result, x, y);
    printf("\nResult: %d\n",result);
    return 0;   
}