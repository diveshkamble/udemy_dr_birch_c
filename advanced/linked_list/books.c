#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_book
{
    char title[64];
    int pages;
    struct s_book *next;
};

typedef struct s_book Book;
Book *first;
int numBooks;

void addBook(char *title, int pages)
{
    Book *p, *new;
    if (!first)
    {
        p = malloc(sizeof(Book));
        memset(p, 0, sizeof(Book));
        numBooks++;
        strncpy(p->title, title, 63);
        p->pages = pages;
        p->next = NULL;
        first = p;
        return;
    }
    for (p = first; p->next != NULL; p = p->next)
        ;
    new = malloc(sizeof(Book));
    memset(new, 0, sizeof(Book));
    numBooks++;
    strncpy(new->title, title, 63);
    new->pages = pages;
    p->next = new;
    new->next = NULL;
    return;
}

void viewBooks(void)
{
    Book *ptr;
    ptr = first;
    while (ptr != NULL)
    {
        printf("Book Title: %s\nPages: %d\n\n", ptr->title, ptr->pages);
        ptr = ptr->next;
    }
}

void listBooks(char *searchStr)
{
    Book *p;

    for (p = first; p; p = p->next)
    {
        if (!searchStr || !strcmp(searchStr, p->title))
            printf("Pages: %5d\tTitle: '%s'\n", p->pages, p->title);
    }
    return;
}

int removeBooks(char *searchStr)
{
    Book *p, *ph;

    for (p = first; p; ph = p ,p = p->next)
    {
        if (!searchStr || !strcmp(searchStr, p->title))
        {
            if(first == p)
            {
                first = p-> next;
            } else{
            ph->next = (p->next)?p->next:0;
            }
            free(p);
            return 1;
        }
            
    }
    return 0;
}

int main()
{

    first = NULL;
    numBooks = 0;
    addBook("The C Programming Language", 300);
    addBook("Clean Code", 800);
    addBook("Effective C", 485);
    addBook("Practical C", 139);
    addBook("Embedded C", 1200);

    listBooks(NULL);
    printf("\n\n");

    int ret = removeBooks("Effective C");



    // viewBooks();
    listBooks(NULL);

    return 0;
}
