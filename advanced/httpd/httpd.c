#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>

// #define PORT 8181

#define LISTENADDR "127.0.0.1" // "0.0.0.0"

struct sHttpRequest
{
    char method[8];
    char url[128];
};
typedef struct sHttpRequest httpreq;

struct sFile
{
    char filename[64];
    char *fc; /* file contents*/
    int size;
};

typedef struct sFile File;
/* Global*/
char *errormsg;

/*
When to use sockaddr_in and when to use sockaddr?

bind(), accept() and listen() need to work with any network protocol - IPv4, IPv6, etc.
so a generic sturct was created - sockaddr
These functions are hardcoded to accept a pointer to generic struct sockaddr
*/

/* Returns 0 on error, or it returns socket file descriptor for new socket*/
int srv_init(int portno)
{
    int s;
    struct sockaddr_in srv;
    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0)
    {
        return 0;
    }

    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr(LISTENADDR);
    srv.sin_port = htons(portno);

    if (bind(s, (struct sockaddr *)&srv, sizeof(srv)))
    {
        close(s);
        errormsg = "bind() ERROR";
        return 0;
    }

    if (listen(s, 5))
    {
        close(s);
        errormsg = "listen() error";
        return 0;
    }

    return s;
}

/* return 0 on error or returns httpreq structure*/
httpreq *parse_http(char *str)
{
    httpreq *req;
    char *p;

    req = malloc(sizeof(httpreq));
    // memset(&req, 0, sizeof(httpreq));

    for (p = str; *p && *p != ' '; p++)
        ;
    if (*p == ' ')
        *p = 0;
    else
    {

        errormsg = "parse_http() NOSPACE error";
        free(req);
        return 0;
    }

    strncpy(req->method, str, 7);

    for (str = ++p; *p && *p != ' '; p++)
        ;
    if (*p == ' ')
        *p = 0;
    else
    {

        errormsg = "parse_http() 2ND SPACE error";
        free(req);
        return 0;
    }
    strncpy(req->url, str, 127);

    return req;
}

/* return 0 on error, or return the data */
char *cli_read(int c)
{
    static char buf[512];
    memset(buf, 0, 512);
    if (read(c, buf, 511) < 0)
    {
        errormsg = "read() error";
        return 0;
    }
    else
        return buf;
}

void http_response(int c, char *contentype, char *data)
{
    char buf[512];
    int n;

    n = strlen(data);
    memset(buf, 0, 512);
    snprintf(buf, 511,
             "Content-Type: %s\n"
             "Content-Length: %d\n"
             "\n%s\n",
             contentype, n, data);

    n = strlen(buf);
    write(c, buf, n);
    return;
}

void http_headers(int c, int code)
{
    char buf[512];
    int n;
    memset(buf, 0, 512);
    snprintf(buf, 512,
             "HTTP/1.0 %d OK\n"
             "Server: httpd.c\n"
             "Cache-Control: no-store, no-cache, max-age=0, private\n"
             "Content-Language: en\n"
             "Expires: -1\n"
             "X-Frame-Options: SAMEORIGIN\n",
             code);

    n = strlen(buf);
    write(c, buf, n);
    return;
}

/* return 0 on error or a file structure*/
File *readfile(char *filename)
{
    char buf[512];
    char *p;
    int n, x, fd;
    File *f;

    fd = open(filename, O_RDONLY);

    if (fd < 0)
    {
        printf("File read filed.\n");
        return 0;
    }

    f = malloc(sizeof(struct sFile));
    if (!f)
    {
        printf("malloc failed!\n");
        close(fd);
        return 0;
    }

    //strncpy(f->filename, filename, 63); /* strncpy stops copying if it encounters null bytes and copies the null bytes for the rest of the buffer*/
    memcpy(f->filename, filename, 63);

    f->fc = malloc(512);

    x = 0;
    while (1)
    {
        memset(buf, 0, 512);
        n = read(fd, buf, 512);
        if (!n)
            break;
        else if (x == -1)
        {
            close(fd);
            free(f->fc);
            free(f);
            return 0;
        }

        memcpy((f->fc)+x, buf, n);
        x += n;
        f->fc = realloc(f->fc, (512 + x)); /* This is not safe and can cause bugs. If realloc fails, then it will return NULL pointer which will overwrite the original pointer.*/
    
        // char *temp = realloc(temp, (512+x));
        // if(!temp){
        //     free(f->fc);
        //     close(fd);
        //     return NULL;
        // }
        // f->fc = temp;
    }

    f->size = x;
    close(fd);
    return f;
}

/* 1 = everything okay, 0 error*/
int sendfile(int c, char *contenttype, File *file)
{

    char buf[512];
    char *p;
    int n, x;

    if (!file)
    {
        return 0;
    }
    else
  printf(
    "file->filename\t'%s'\n"
    "file->size\t'%d'\n\n",
     file->filename, file->size);

    memset(buf, 0, 512);
    snprintf(buf, 511,
             "Content-Type: %s\n"
             "Content-Length: %d\n\n",
             contenttype, file->size);

    n = strlen(buf);
    write(c, buf, n);

    n = file->size;
    p = file->fc;
    while (1)
    {

        x = write(c, p, (n < 512) ? n : 512);
        if (x < 1)
            return 0;
        n -= x;
        if (n < 1)
            break;
        else
            p += x;

        
    }
    return 1;
}

void cli_conn(int s, int c)
{
    httpreq *req;
    // char buff[512];
    char *p;
    char *res;
    char str[8 + 128];
    File *f;
    p = cli_read(c);
    if (!p)
    {
        fprintf(stderr, "%s\n", errormsg);
        close(c);
        return;
    }

    req = parse_http(p);
    if (!req)
    {
        fprintf(stderr, "%s\n", errormsg);
        close(c);
        return;
    }

    printf("'%s'\n'%s'\n", req->method, req->url);

    if (!strcmp(req->method, "GET") && (!strncmp(req->url, "/img/", 5)))
    {
        if(strstr(req->url, "..")){
            res = "Access Denied";
            http_headers(c, 300); /* Not found*/
            http_response(c, "text/plain", res);

        }
        memset(str, 0, 96);
        snprintf(str, 135, ".%s", req->url);
        printf("opening '%s'\n", str);
        f = readfile(str);
        if (!f)
        {
            res = "File not found";
            http_headers(c, 404); /* Not found*/
            http_response(c, "text/plain", res);
        }
        else
        {
            {
                http_headers(c, 200);

                if (!sendfile(c, "image/png", f))
                {
                    res = "HTTP Server Error";
                    http_response(c, "text/plain", res);
                }
            }
        }
    }

    if (!strcmp(req->method, "GET") && (!strcmp(req->url, "/app/webpage")))
    {
        res = "<html><body><img src = '/img/test.png' alt='image'></body></html>";

        http_headers(c, 200); /*  Okay */
        http_response(c, "text/html", res);
    }
    else
    {
        res = "File not found";
        http_headers(c, 404); /* Not found*/
        http_response(c, "text/plain", res);
    }

    free(req);
    close(c);
    return;
}

/* returns 0  on error, or returns new clients socket file descriptor*/
int cli_accept(int s)
{
    int c;
    socklen_t addrlen;

    addrlen = 0;
    struct sockaddr_in cli;
    memset(&cli, 0, sizeof(cli));
    addrlen = sizeof(cli);

    c = accept(s, (struct sockaddr *)&cli, &addrlen);

    if (c < 0)
    {
        errormsg = "accept() ERROR";
        return 0;
    }

    return c;
}

int main(int argc, char *argv[])
{
    int s, c;
    char *port;
    // char *template;
    // httpreq *req;
    // char buff[512];

    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <listening port>\n", argv[0]);
        return -1;
    }
    else
        port = argv[1];

    s = srv_init(atoi(port));

    if (!s)
    {
        fprintf(stderr, "%s\n", errormsg);
        return -1;
    }

    printf("Listening on %s:%s\n", LISTENADDR, port);
    while (1)
    {
        c = cli_accept(s);
        if (!c)
        {
            fprintf(stderr, "%s\n", errormsg);
            continue;
        }

        printf("Incoming connection\n");
        if (!fork())
        {
            cli_conn(s, c);
        }
    }
    return -1;
}