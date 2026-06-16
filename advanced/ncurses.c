#include<ncurses.h>
/* Do no uses stdio when using ncurses. Also cannot use printf*/

int main(){
    char letter;

    initscr(); //  to initialize screen/window
    printw("Enter a letter: ");
    refresh();
    letter = getch();

    clear();

    printw("You pushed '%c'", letter);
    refresh();

    getch();

    endwin();

}