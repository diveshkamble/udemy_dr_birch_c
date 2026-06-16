#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

/* timed read line */
char *trl(int timeout)
{
    static char buf[512]; // data will be stored in memory even after the function returns

    /* Declares a File Descriptor Set. In Linux/unix everything(keyboard, files, network socket)
    is represented by a number called file descriptor. The keyboard/standard input is always
    file descriptor 0. The fd_set variable acts like a checklist of items we want to watch
    */
    fd_set rfds; // specific veriable type, a struct for select

    /* a built-in structure used to track precise time down to microseconds.
    Will hold our countdown timer
    */
    struct timeval tv; // timeout part of the select function
    int ret; // return value for select function

    /* Macro that clears the checklist - rfds, wiping out any
    random memory data so it starts completely empty
    */
    FD_ZERO(&rfds);

    /*Add the descriptor 0 to the checklist - keyboard/standard input
    */
    FD_SET(0, &rfds);

    /* sets the countdown timer. tv_sec takes the whole second passed into the function.
    tv_usec sets the remaining microseconds to 0*/
    tv.tv_sec = timeout;
    tv.tv_usec = 0; // milliseconds

    /* Core of the function. select() pauses the entire program
    and watches the file descriptors in rfds for up to tv seconds
    1) The 1 tells to scan the file descriptors from 0 up to 1
    2) If someone presses a key, select() wakes up immediately and returns a positive number.
    3) If the timer hits zero and no one typed anything, select() wakes up and returns 0
    */
    // select(number_of_file_descriptor, Read Checklist, Write Checklist, Exception Checklist, countdown timer )
    // number of file descriptor = Highest file descriptor + 1. i.e 0 + 1
    ret = select(1, &rfds, 0, 0, &tv);

    /* Did select() return a positive number and is file descriptor 0  the specific thing that woke it up?*/
    if (ret && FD_ISSET(0, &rfds))
    {
        /* Fills the entire 512 byte buffer with zero. clears out old text left over from previous time*/
        memset(buf,0, 512);

        /* Physically extracts the characted typed in by the user out of the keyboard
        stream and copies them into buf. Reads max 511 character leaving space for null terminator. 
        ret stores the number of characters read.
        */
        ret = read(0, buf,sizeof(buf) - 1);

        /* if ret encountered an error or read nothing, return a null pointer*/
        if(ret < 1)
            return 0;

        /* When you type something in a terminal and press Enter, newline character is included
        ret-- backs up the index by 1
        buf[ret] replaces that trailing \n character with string terminating null byte. 
        This cleans up "Enter" keypress from text line.
        */    
        ret--;
        buf[ret] = 0;

        return buf;
    }
    else
        return 0;

}

int main(){
    char *name;
    printf("What is your name? Think fast.\n");
    name = trl(3);
    if (name)
        printf("Hello %s\n", name);
    else
        printf("Too slow!\n");

    return 0;
}