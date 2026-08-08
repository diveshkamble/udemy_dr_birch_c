#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define IP "87.248.100.216" /* www.google.in */
#define PORT 80              /* http port */

int main()
{

    int s;                   /* socket file descriptor */
    struct sockaddr_in sock; /* This is where we put our ip address */

    char buf[2048];
    char *data;

    data = "GET / HTTP/1.0\r\n\r\n"; /* Dont use /n/n as it might not work on some web servers */

    s = socket(AF_INET, SOCK_STREAM, 0); /* initialize our socket*/
    printf("Socket s = %d\n", s);
    if (s < 0)
    {
        printf("socket() ERROR\n.");
        return -1;
    }

    sock.sin_addr.s_addr = inet_addr(IP);
    sock.sin_port = htons(PORT);
    sock.sin_family = AF_INET;

    if (connect(s, (struct sockaddr *)&sock, sizeof(struct sockaddr_in)) != 0)
    {
        printf("connect() error!\n");
        close(s);
        return -1;
    }

    write(s, data, strlen(data)); /* Write data to server */
    read(s, buf, 2047); /* Read data from server and put it into buffer */
    close(s);

    printf("\n%s\n", buf); /* Print buffer to stdout*/

    return 0;
}
