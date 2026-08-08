#include<stdio.h>

union myunion{
    int x;
    char c;
    short s;
};
int main(){


    union myunion u;
    u.x = 0x41434344;
    printf("%hx %hx\n",u.s,u.c);

    return 0;

}