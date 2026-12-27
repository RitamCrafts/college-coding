#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 1000
struct Queue{
    int front;
    int rear;
    struct TreeNode *arr[MAX_SIZE];
};

struct TreeNode{
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
};

void init(struct Queue *q){
    q->front = -1;
    q->rear = -1;
}

bool isEmptyQueue(struct Queue *q){
    return q->front == -1;
}

bool isFullQueue(struct Queue *q){
    return q->rear == MAX_SIZE-1;
}

bool isEmpty(struct TreeNode *root){
    return root == NULL;
}

struct TreeNode *createNode(int val){
    struct TreeNode *newNode = (struct TreeNode *)malloc(sizeof(struct TreeNode));
    newNode->data = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void enqueue(struct Queue *q,struct TreeNode *newNode){
    if(isFullQueue(q)){
        printf("Queue Overflow.\n");
        return;
    }
    if(q->front == -1){
        q->front = 0;
    }
    q->rear++;
    q->arr[q->rear] = newNode;
}

struct TreeNode *deQueue(struct Queue *q){
    if(isEmptyQueue(q)){
        printf("Empty Queue.\n");
        return NULL;
    }

    struct TreeNode *poppedNode = q->arr[q->front];
    if(q->front == q->rear){
        init(q);
    }else{
        q->front++;
    }

    return poppedNode;
}

void levelOrder(struct TreeNode *root){
    struct Queue *q = malloc(sizeof(struct Queue));
    init(q);
    if(isEmpty(root)) return;
    enqueue(q,root);


    while(!isEmptyQueue(q)){
        struct TreeNode *topElement = deQueue(q);
        printf("%d ",topElement->data);
        if(topElement->left != NULL){
            enqueue(q,topElement->left);
        }

        if(topElement->right != NULL){
            enqueue(q,topElement->right);
        }

    }
}

int main(){
    struct TreeNode *root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);


    root->right->right = createNode(6);

    printf("Level Order: \n");
    levelOrder(root);
    printf("\n");
    return 0;
}