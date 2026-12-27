#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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

bool check_same(struct TreeNode *root1, struct TreeNode *root2){
    if(root1 == NULL && root2 == NULL) return true;

    if((root1 == NULL && root2 != NULL) || (root1 != NULL && root2 == NULL)) return false;
    if(root1->data != root2->data) return false;
    
    return check_same(root1->left,root2->left) && check_same(root1->right,root2->right);
}

int main(){
    struct TreeNode *root1 = createNode(1);
    root1->left = createNode(2);
    root1->right = createNode(3);
    struct TreeNode *root2 = createNode(1);
    root2->left = createNode(2);
    root2->right = createNode(4);

    if(check_same(root1,root2) == true) printf("Same.\n");
    else printf("Not Same.\n");
    return 0;
}