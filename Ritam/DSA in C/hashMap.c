#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define TABLE_SIZE 100
#define KEY_SIZE 30
#define VALUE_SIZE 200

int tableSize=TABLE_SIZE;
int keySize=KEY_SIZE;
int valueSize=VALUE_SIZE;

struct node{
    char key[KEY_SIZE+1];
    char value[VALUE_SIZE+1];
    struct node* next;
    struct node *orderPrev;
    struct node* orderNext;
};//For the chaing LL thing that happens in collisions

struct node* hashTable[TABLE_SIZE];
struct node* orderHead;
struct node* orderTail;

//required LL functions
int insertNodeStart(struct node **head,char key[],char value[]){
    struct node *newNode = malloc(sizeof(struct node));
    if(newNode == NULL) return 1;
    strcpy(newNode->key,key);
    strcpy(newNode->value,value);
    newNode->next=*head;
    newNode->orderNext = NULL;
    newNode->orderPrev = orderTail;
    *head = newNode;
    if(orderHead==NULL){
        orderHead = newNode;
    }
    else{
        orderTail->orderNext = newNode;
    }
    orderTail=newNode;
    return 0;
}

int deleteNodeByKey(struct node **head,char targetKey[]){
    if (*head == NULL) {
        return 1;
    }

    struct node *ptr = *head;
    struct node *prePtr = ptr;
    ptr=ptr->next;
    //this skips the 1st node for now preptr is at 1st rn ptr is in next to reduce initial pointing complications using wtv loops etc

    while(ptr!=NULL){
        if(strcmp(ptr->key,targetKey)==0){
            prePtr->next=ptr->next;
            if(ptr->orderPrev!=NULL){
                ptr->orderPrev->orderNext=ptr->orderNext;
            }
            if(ptr->orderNext!=NULL){
                ptr->orderNext->orderPrev=ptr->orderPrev;
            }
            if(ptr==orderTail){
                orderTail=orderTail->orderPrev;
            }
            if(ptr==orderHead){
                orderHead=orderHead->orderNext;
            }
            struct node *temp=ptr;
            ptr=ptr->next;
            free(temp);
            return 0;
        }
        else{
            prePtr=ptr;
            ptr=ptr->next;
        }
    }

    //handle the 1st node now
    ptr = *head;
    if(strcmp(ptr->key,targetKey)==0){
        if(ptr->orderPrev!=NULL){
            ptr->orderPrev->orderNext=ptr->orderNext;
        }
        if(ptr->orderNext!=NULL){
                ptr->orderNext->orderPrev=ptr->orderPrev;
            }
        if(ptr==orderTail){
            orderTail=orderTail->orderPrev;
        }
        if(ptr==orderHead){
            orderHead=orderHead->orderNext;
        }
        *head=ptr->next;
        free(ptr);
        return 0;
    }
    return 1;
}

int findNodeByKey(struct node *head,char targetKey[]){
    struct node *ptr = head;
    while(ptr!=NULL){
        if(strcmp(ptr->key,targetKey)==0){
            return 1;
        }
        ptr=ptr->next;
    }
    return 0;
}

struct node *getNodeByKey(struct node *head,char targetKey[]){
    struct node *ptr = head;
    while(ptr!=NULL){
        if(strcmp(ptr->key,targetKey)==0){
            return ptr;
        }
        ptr=ptr->next;
    }
    return NULL;
}

void displayChain(struct node *head){
    struct node *ptr = head;
    while(ptr!=NULL){
        printf("\n");
        printf("Key:%s\n",ptr->key);
        printf("Value:%s\n",ptr->value);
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
    orderHead=NULL;
    orderTail=NULL;
}

int find(char key[]){
    int hashIndex = generatehashIndex(key);
    return findNodeByKey(hashTable[hashIndex],key);
}

struct node *get(char key[]){
    int hashIndex = generatehashIndex(key);
    return getNodeByKey(hashTable[hashIndex],key);
}

char *getValue(char key[]){
    int hashIndex = generatehashIndex(key);
    struct node *requiredNode = getNodeByKey(hashTable[hashIndex],key);
    if(requiredNode==NULL) return NULL;
    else return requiredNode->value;
}

int put(char key[],char value[]){
    if(strlen(key)>keySize || strlen(value)>valueSize){
        return -1;
    }
    int hashIndex = generatehashIndex(key);
    struct node *editNode = getNodeByKey(hashTable[hashIndex],key);
    if(editNode==NULL){
        return insertNodeStart(&hashTable[hashIndex],key,value);
    }
    else{
        strcpy(editNode->value,value);
        return 0;
    }
}

int delete(char key[]){
    int hashIndex = generatehashIndex(key);
    return deleteNodeByKey(&hashTable[hashIndex],key);
}

void display(){
    struct node *ptr=orderHead;
    while(ptr!=NULL){
        printf("Key:%s\nValue:%s\n\n",ptr->key,ptr->value);
        ptr=ptr->orderNext;
    }
}

void displayChainWise(){
    int i=0;
    for(i=0;i<tableSize;i++){
        displayChain(hashTable[i]);
    }
}

void displayAllChains(){
    int i=0;
    printf(" -----\n");
    for(i=0;i<tableSize;i++){
        if(hashTable[i]!=NULL){
            printf("Chain %d:\n",i);
            displayChain(hashTable[i]);
            printf(" -----\n");
        }
    }
}

void displayKeys(){
    struct node *ptr=orderHead;
    while(ptr!=NULL){
        printf("%s\n",ptr->key);
        ptr=ptr->orderNext;
    }
}

void displayValues(){
    struct node *ptr=orderHead;
    while(ptr!=NULL){
        printf("%s\n",ptr->value);
        ptr=ptr->orderNext;
    }
}

int main(){
    initHashTable();
    int op,i,count;
    while(1){
        printf("\nHASH MAP MENU\n1.Put (Insert/Update)\n2.Get value\n3.Delete\n4.Display all\n5.Display all keys\n6.Display all values\n7.Display collision chains/buckets(ADVANCED)\n8.Exit\n");
        printf("Enter your choice:");
        scanf("%d",&op);
        getchar();
        char key[keySize+1];
        char value[valueSize+1];
        char *valuePtr;
        int response;
        printf("\n");
        switch(op){
            case 1:
                printf("Enter key: ");
                fgets(key, sizeof(key), stdin);
                key[strcspn(key, "\n")] = '\0';
                printf("Enter value: ");
                fgets(value, sizeof(value), stdin);
                value[strcspn(value, "\n")] = '\0';
                if(strlen(key)>keySize || strlen(value)>valueSize){
                    printf("Key and Value must have a maximum size of %d and %d respectively!\n",keySize,valueSize);
                    printf("You have exceeded that for either one or both.\n");
                    printf("Insertion Failed!\n");
                    break;
                }
                response=put(key,value);
                if(response!=0) printf("Insertion Failed!\n");
                break;
            case 2:
                printf("Enter KEY with the value: ");
                fgets(key, sizeof(key), stdin);
                key[strcspn(key, "\n")] = '\0';
                valuePtr=getValue(key);
                if(valuePtr != NULL){
                    strcpy(value, valuePtr);
                    printf("Value: %s\n", value);
                }
                else{
                    printf("Key not found.\n");
                }
                break;
            case 3:
                printf("Enter key to delete: ");
                fgets(key, sizeof(key), stdin);
                key[strcspn(key, "\n")] = '\0';
                response=delete(key);
                if(response==1) printf("Key not found.\n");
                else if(response!=0) printf("Deletion Failed.\n");
                break;
            case 4:
                printf("All entries:\n\n");
                display();
                break;
            case 5:
                printf("All keys:\n");
                displayKeys();
                break;
            case 6:
                printf("All values:\n");
                displayValues();
                break;
            case 7:
                printf("All values in buckets:\n\n");
                displayAllChains();
                break;
            case 8:
                return 0;
            default:
                printf("Wrong choice!\n\n");
                

        }
        printf("\n");
    }
    
}