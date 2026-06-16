#include<stdio.h>
#include<string.h>
int main(){

    char name[50];
    char *p;

    strncpy(name, "I love C!\n", sizeof(name) - 1);
    p = name; // can also be written as &name[0]. This points to the first character of array.
    // p = p + 1; // p will now to the next character in the string. Output:  love C!
    printf("%s", p);
    printf("%c\n", *p); // Dont access the pointer. Access the first character this pointer is pointing to.
    return 0;
}