#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

struct TreeNode{
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
};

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

int height(struct TreeNode *root){
    if(isEmpty(root)) return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1+leftHeight>rightHeight?leftHeight:rightHeight;
}

bool check_height_balance(struct TreeNode *root){
    if(isEmpty(root)) return false;
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    int diff = abs(leftHeight-rightHeight);

    if(diff > 1) return false;

    return check_height_balance(root->left) && check_height_balance(root->right);
}

int main(){
    struct TreeNode *root = createNode(3);
    root->left = createNode(9);
    root->left->right = createNode(11);

    if(check_height_balance(root) == true) printf("yes.\n");
    else printf("No.\n");
    return 0;
}