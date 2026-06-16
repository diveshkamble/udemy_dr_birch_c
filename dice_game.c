#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int generate_random_number( int max){
    int x;
    x = rand() % max + 1;
    return x;
}
int main()
{   
    srand(getpid());
    int balance = 1000;
    int bet, guess, dice;
    while (1)
    {
        printf("Current Balance: %d\n",balance);
        printf("Enter your bet:\n");
        fflush(stdout);
        if(bet == 0){
            printf("Your bet was 0. Closing the game.\n");
            break;
        }
        scanf("%d", &bet);
        if (bet > balance){
            printf("You cannot bet more than your available balance\n");
            continue;
        }
        printf("Guess the number between (1 - 6). 0 to quit: \n");
        scanf("%d", &guess);
        if (guess == 0){
            break;
        }
        sleep(2);
        dice = generate_random_number(6);
        if(guess != dice){
            balance -= bet;
            printf("Sorry! You lost.\n");
        }
        else if(guess == dice){
            balance += bet * 3;
            printf("Congraturlations! You Won.\n");
        }
        
        if (balance <= 0){
            printf("Sorry you cannot play any further. Your balance is <= 0.\nCurrent Balance: %d", balance);
            break;
        }
        printf("Number was %d. Dice was %d\n", guess, dice);
    }
    printf("Thanks for playing\n");
    return 0;
}