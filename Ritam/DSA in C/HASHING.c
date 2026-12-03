#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define SIZE 100

int size=SIZE;
int hashTable[SIZE];

int generateHashKey(char s[]){
    int multiplier=5;
    int i=0;
    while(s[i]!='\0'){
        i++;
    }
    int lenS=i;
    char sUpr[lenS+1];
    i=0;
    while(s[i]!='\0'){
        sUpr[i]=toupper((unsigned char)s[i]);
        i++;
    }
    sUpr[i]='\0';
    i=0;

    // int hashKey=0;
    // while(sUpr[i]!='\0'){
    //     int ascii=(int)sUpr[i];
    //     hashKey=hashKey+ascii;
    //     i++;
    // }
    // hashKey = hashKey%size;
    // return hashKey


    int key=0;
    int power=1;
    i=0;
    while(sUpr[i]!='\0'){
        int ascii=(int)sUpr[i];
        key=(key+ascii*power)%size;
        power=(power*multiplier)%size;
        i++;
    }
    return key;
}