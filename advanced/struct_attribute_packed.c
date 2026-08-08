#include<stdio.h>
#include<stdbool.h>

__attribute__((__packed__)) struct employee_t{
    int id;
    char firstname[64];
    char lastname[64];
    float income;
    bool ismanager;

} ;

int main(){


    printf("Size of struct: %zu", sizeof(struct employee_t));
    return 0;
}