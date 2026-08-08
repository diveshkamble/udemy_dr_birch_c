#include<ncurses.h>
int main(){
    int x,y;

    initscr();
    clear();

    getyx(stdscr, y, x);

    printw(              "x = %d\n"
                         "y = %d\n",
                        x,y);

    refresh();

    y = 5;
    x = 10;     

    move(y, x);

    printw("Move here!");
    refresh();

    getch();
    endwin();
    return 0;

}