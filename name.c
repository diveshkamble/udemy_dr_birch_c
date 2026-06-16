/* name.c */
#include<stdio.h>

int main()
{
  char name[80];
  
  printf("Using scanf: What is your name?\n");
  scanf("%s", name);
  scanf();
  printf("Hello %s\n", name);
  printf("Using fgets: What is your name?\n");
  fgets(name, 80, stdin);
  printf("Hello %s\n", name);
  
  return 0;

}
