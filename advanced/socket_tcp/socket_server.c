/*
TCP Server
*/

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

// #define PORT 8182

/*
after starting the server do:
netstat -an | grep LISTEN

To send data:
env - telnet localhost 8181
HEAD / HTTP/1.0
*/

int main(int argc, char *argv[]){

    if (argc < 2){
    printf("Usage: %s[PORT]\n", argv[0]);
    exit(1);
    }

    char *endptr;

    

    int s, c;    // socket file descriptior for server and client
    socklen_t address_length;       // necessary for accept function
    struct sockaddr_in srv;

    char buf[512];
    char *data;
    int n;
    int port = strtol(argv[1],&endptr ,10);
    address_length = 0;
    memset(&srv, 0, sizeof(srv));
    //memset(&client, 0, sizeof(client));

    s = socket(AF_INET, SOCK_STREAM, 0);
    if(s < 0){
        printf("socket() ERROR\n");
        return -1;
    }

    srv.sin_addr.s_addr = 0;  // can use INADDR_ANY
    srv.sin_family = AF_INET;
    srv.sin_port = htons(port);

    if (bind(s,(struct sockaddr *)&srv, sizeof(srv)))
    {
        printf("bind() ERROR\n");
        close(s);
        return -1;
    }

    if (listen(s, 5)){
        printf("listen() ERROR\n");
        close(s);
        return -1;
    }

    printf("Listening on 0.0.0.0:%d\n", port);

    c = accept(s, (struct sockaddr*)&srv, &address_length);

    if(c < 0){
        printf("accept() ERROR\n");
        close(s);
        return -1;
    }

    printf("Client connected\n");

    n = read(c, buf, 511);
    data = "httpd v1.0\n";
    write(c, data, strlen(data));
    write(1, buf, n);

    close(c);
    close(s);

    return 0;

}