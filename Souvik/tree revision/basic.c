#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

struct TreeNode{
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct TreeNode *createNode(int val){
    struct TreeNode *newNode = (struct TreeNode *)malloc(sizeof(struct TreeNode));
    newNode->data = val;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

bool isEmpty(struct TreeNode *root){
    return root == NULL;
}


int maxDepth(struct TreeNode *root){
    if(isEmpty(root)){
        return 0;
    }

    int leftDepth = maxDepth(root->left);
    int rightDepth = maxDepth(root->right);

    return 1+(leftDepth>rightDepth?leftDepth:rightDepth);
}

void swapPointer(struct TreeNode **ptr1, struct TreeNode **ptr2){
    struct TreeNode *temp = *ptr1;
    *ptr1 = *ptr2;
    *ptr2 = temp;
}

struct TreeNode *invertTree(struct TreeNode *root){
    if(isEmpty(root)) return NULL;
    swapPointer(&root->left,&root->right);
    invertTree(root->left);
    invertTree(root->right);

    return root;
}

void inOrder(struct TreeNode *root){
    if(isEmpty(root)) return;

    inOrder(root->left);
    printf("%d ",root->data);
    inOrder(root->right);
}

int main(){
    struct TreeNode *root = createNode(100);
    root->left = createNode(40);
    root->right = createNode(120);
    root->right->right = createNode(240);

    printf("MAX Depth: %d \n",maxDepth(root));

    printf("Before invert: \n");
    inOrder(root);
    printf("After Invert: \n");
    invertTree(root);
    inOrder(root);
    return 0;
}