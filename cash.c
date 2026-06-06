#include <cs50.h>
#include <stdio.h>
int main(void){
     int cent,coin=0;
     do{
        cent=get_int("Change owed?" );
     }while(cent<0);

     //quarters
     coin+=cent /25;
     cent=cent%25;
     //dimes
     coin+=cent/10;
     cent=cent%10;
     //nickels
     coin+=cent/5;
     cent=cent%5;
     //pennis
     coin+=cent;

     printf("%d\n",coin);
}
