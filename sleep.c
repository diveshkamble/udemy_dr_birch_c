#include<stdio.h>
 #include<unistd.h> /*only for linux for sleep()*/


int main()
{
 printf("Wait while processing..."); 
 /*
 Why fflush(stdout)
 Because the printf() call does not contain newline character, it is buffered and not written to the ouput stream. Calling fflush writes out the output.
 Writing fflush can be avoided by adding a newline character (/n)

 */
 fflush(stdout); 
 sleep(5);
 printf("OK!\n");
 return 0;
}
