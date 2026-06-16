#include<stdio.h>
#include<assert.h>
int main(){

    int number;
    printf("Enter a number for multiplication table\n");
    fflush(stdout);
    scanf("%d", &number);
    assert((number<13) && (number>0));
    for(int i = 1; i <= 12; i++ ){
        printf("%2d X %2d = %3d\n", number, i, (number*i));
    }
    return 0;
}