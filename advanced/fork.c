#include <stdio.h>
#include <unistd.h>

int main()
{
    int x;
    FILE *fd;

    x = fork(); // returns 0 for new process and PID for old process. pid_t is pid number type

 
    while (1)
    {
        fd = fopen("test.txt", "a");
        fprintf(fd, "%d\n", x);
        fclose(fd);
        sleep(1);
    }

    return 0;
}