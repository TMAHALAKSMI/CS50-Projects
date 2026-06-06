#include <cs50.h>
#include <stdio.h>

int main(void){
    long int n;
    do{
        n=get_long("number:");
    }while(n <= 0);
    char s[32];
    sprintf(s,"%li",n);

    int len=0;
    for(int i=0;s[i] !='\0';i++){
        len++;
    }
    int f1 = s[0]-'0';
    int f2 = (s[0]-'0')*10+s[1] -'0';

    if((f2 == 34||f2 == 37) && len == 15){
            printf("AMEX\n");
        }
    else if((f2>=51 && f2<=55) && len==16){
            printf("MASTERCARD\n");
        }
    else if(f1==4 && (len==13 || len==16)){
            printf("Visa\n");
        }
        else{
            printf("Invalid\n");
        }
}
