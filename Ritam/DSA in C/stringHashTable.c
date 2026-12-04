#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include "sampleStrings.h"

#define TABLE_SIZE 100
#define STRING_SIZE 100

int tableSize=TABLE_SIZE;
int stSize=STRING_SIZE;

struct node{
    char val[STRING_SIZE];
    struct node* next;
};//For the chaing LL thing that happens in collisions

struct node* hashTable[TABLE_SIZE];



//required LL functions
void insertNodeStart(struct node **head,char val[]){
    struct node *newNode = malloc(sizeof(struct node));
    if(newNode == NULL) return;
    strcpy(newNode->val,val);
    newNode->next=*head;
    *head = newNode;
}

void deleteNodeByValue(struct node **head,char target[]){
    if (*head == NULL) {
        return;
    }

    struct node *ptr = *head;
    struct node *prePtr = ptr;
    ptr=ptr->next;
    //this skips the 1st node for now preptr is at 1st rn ptr is in next to reduce initial pointing complications using wtv loops etc

    while(ptr!=NULL){
        if(strcmp(ptr->val,target)==0){
            prePtr->next=ptr->next;
            struct node *temp=ptr;
            ptr=ptr->next;
            free(temp);
        }
        else{
            prePtr=ptr;
            ptr=ptr->next;
        }
    }

    //handle the 1st node now
    ptr = *head;
    if(strcmp(ptr->val,target)==0){
        *head=ptr->next;
        free(ptr);
    }
}

int findNodeByValue(struct node *head,char target[]){
    struct node *ptr = head;
    while(ptr!=NULL){
        if(strcmp(ptr->val,target)==0){
            return 1;
        }
        ptr=ptr->next;
    }
    return 0;
}

void displayChain(struct node *head){
    struct node *ptr = head;
    while(ptr!=NULL){
        printf("%s\n",ptr->val);
        ptr = ptr->next;
    }
}



//Hash Table functions
int generatehashIndex(char st[]){
    int multiplier=31;
    int i=0;
    while(st[i]!='\0'){
        i++;
    }
    int lenSt=i;
    char stUpr[lenSt+1];
    i=0;
    while(st[i]!='\0'){
        stUpr[i]=toupper((unsigned char)st[i]);
        i++;
    }
    stUpr[i]='\0';
    i=0;

    // int hashIndex=0;
    // while(stUpr[i]!='\0'){
    //     int ascii=(int)stUpr[i];
    //     hashIndex=hashIndex+ascii;
    //     i++;
    // }
    // hashIndex = hashIndex%tableSize;
    // return hashIndex


    int hashIndex=0;
    int power=1;
    i=0;
    while(stUpr[i]!='\0'){
        int ascii=(int)stUpr[i];
        hashIndex=(hashIndex+ascii*power)%tableSize;
        power=(power*multiplier)%tableSize;
        i++;
    }
    return hashIndex;
}

//hashTable
void initHashTable(){
    int i = 0;
    for(i=0;i<tableSize;i++){
        hashTable[i]=NULL;
    }
}

void insert(char st[]){
    int hashIndex = generatehashIndex(st);
    insertNodeStart(&hashTable[hashIndex],st);
}

void delete(char st[]){
    int hashIndex = generatehashIndex(st);
    deleteNodeByValue(&hashTable[hashIndex],st);
}

int find(char st[]){
    int hashIndex = generatehashIndex(st);
    return findNodeByValue(hashTable[hashIndex],st);
}

void display(){
    int i=0;
    for(i=0;i<tableSize;i++){
        displayChain(hashTable[i]);
    }
}

void displayAllChains(){
    int i=0;
    for(i=0;i<tableSize;i++){
        if(hashTable[i]!=NULL){
            printf("Chain %d:\n",i);
            displayChain(hashTable[i]);
            printf("\n");
        }
    }
}





int main(){
    initHashTable();
    int op,i,count;
    while(1){
        printf("\n\n---HASH TABLE MENU---\n1.Insert string\n2.Delete string\n3.Find string\n4.Display all\n5.Display collision chains\n6.Use a sample string dataset with 2000 strings\n7.Exit\n");
        printf("Enter your choice:");
        scanf("%d",&op);
        getchar();
        char st[stSize];
        printf("\n");
        switch(op){
            case 1:
                printf("Enter string: ");
                fgets(st, sizeof(st), stdin);
                st[strcspn(st, "\n")] = '\0';
                insert(st);
                printf("Inserting...");
                break;
            case 2:
                printf("Enter string to delete: ");
                fgets(st, sizeof(st), stdin);
                st[strcspn(st, "\n")] = '\0';
                delete(st);
                printf("All occourances removed\n");
                break;
            case 3:
                printf("Enter string to find: ");
                fgets(st, sizeof(st), stdin);
                st[strcspn(st, "\n")] = '\0';
                if(find(st)==1){
                    printf("String found!\n");
                }
                else{
                    printf("String not found.\n");
                }
                break;
            case 4:
                printf("All strings:\n");
                display();
                break;
            case 5:
                printf("All active collision chains:\n");
                displayAllChains();
                break;
            
            case 6:
                printf("How many sample strings to load (1-%d): ",
                    SAMPLE_STRING_COUNT);

                scanf("%d", &count);
                getchar();
                if(count < 1 || count > SAMPLE_STRING_COUNT){
                    printf("Invalid count.\n");
                    break;
                }
                for(i = 0; i < count; i++){
                    insert((char *)sampleStrings[i]);
                }
                printf("%d sample strings loaded.\n", count);
                break;
            
            case 7:
                return 0;
            default:
                printf("Invalid choice\n");
            
                

        }
    }
    
}