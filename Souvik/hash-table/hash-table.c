#include <stdio.h>

#define SIZE 100

int hash(int n){
    return n%10;
}

int insertValue(int arr[], int hash_index, int val){
    int start = hash_index;

    while(arr[hash_index] != -1){
        hash_index = (hash_index + 1) % SIZE;

        if(hash_index == start){
            return 0; 
        }
    }

    arr[hash_index] = val;
    return 1; 
}

int main(){
    int n;

    printf("Enter Total Size of numbers: ");
    scanf("%d", &n);

    int arr[SIZE];

    for(int i = 0; i < SIZE; i++){
        arr[i] = -1;
    }

    for(int i = 0; i < n; i++){
        int val;

        printf("Enter Value: ");
        scanf("%d", &val);

        int hash_index = hash(val);
        if(insertValue(arr, hash_index, val)){
            printf("Inserted successfully\n");
        }
        else{
            printf("Hash table is full!\n");
        }
    }

    printf("\nHash Table:\n");

    for(int i = 0; i < SIZE; i++){
        if(arr[i] == -1) continue;
        printf("Index %d: %d\n", i, arr[i]);
    }

    return 0;
}