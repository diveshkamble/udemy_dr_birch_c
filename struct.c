#include<stdio.h>
#include<string.h>

struct Person{
    char first_name[32];
    char last_name[32];
    int age;
};

int print_person( struct Person p){
    printf("First Name: %s\nLast Name: %s\nAge: %d\n\n", p.first_name, p.last_name, p.age);
}


int main(){

    /* First method*/
    /* Designated Initialized: Declaration and Initializer at the Same time*/
    struct Person p1 = {
        .first_name = "John",
        .last_name = "Doe",
        .age = 20

    };
    print_person(p1); 
    
    /*Second method*/
    /*Sequential Initialization*/
    struct Person p2 = {"Jane","Doe", 21};
    print_person(p2);

    /* Third method*/
    /*Member by Member assignment*/
    struct Person p3;
    strncpy(p3.first_name, "Divesh", sizeof(p3.first_name)-1);
    strncpy(p3.last_name, "Kamble", sizeof(p3.last_name)-1);
    p3.age = 29;
    
    print_person(p3);
    


    return 0;
}