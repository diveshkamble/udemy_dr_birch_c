#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
int main()
{
    int x = 10;
    puts("Starting Countdown...");
    for(int i = x; i >= 0; i--){
        printf("COUNTDOWN: %d", i);
        fflush(stdout);
        sleep(1);
        system("clear");
    }
    puts("BOOOOOM!");
    return 0;
}