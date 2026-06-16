#include<stdio.h>
#include<stdlib.h>
int main(){

    char name[50];
    char *name2;
    name2 = malloc(32);
    printf("Enter your name: ");
    scanf("%s", name);
    printf("Your name is %s\n", name);

    printf("Enter your name: ");
    scanf("%s",name2); 
    /* do not use ampersand (&) because then it will overwrite the memory address with the actual text user types in*/
    printf("Your name is %s\n", name2);
    free(name2);

    return 0;
}