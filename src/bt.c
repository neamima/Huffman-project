#include <stdio.h>
#include <stdlib.h>
#include "../include/bt.h"
#include "../include/huffman.h"

bt *createNode(char data,int frequency,bt *left,bt *right){
    bt *root=(bt*)malloc(sizeof(bt));
    root->data=data;
    root->frequency=frequency;
    root->left=left;
    root->right=right;
    return root;
}

bt *insert(bt *root, char data,int frequency) {
    if (!root) {
        return createNode(data,frequency,NULL,NULL);
    }
    if (!root->left) {
        root->left = createNode(data,frequency,NULL,NULL);
    } else if (!root->right) {
        root->right = createNode(data,frequency,NULL,NULL);
    } else {
        insert(root->left, data,frequency);
    }
    return root;
}



bt *search(bt *root,char data){
    if(!root){
        return root;
    }
    if(root->data==data){
        return root;
    }
    bt *left=search(root->left,data);
    bt *right=search(root->right,data);
    return left ? left : right;
}

bt *deleteNode(bt *root,char data){
    if(!root){
        return root;
    }
    
    if(root->data == data){
        if(root->left){
            root->data=root->left->data;
            root->left=deleteNode(root->left,root->data);
        } else if (root->right){
            root->data=root->right->data;
            root->right=deleteNode(root->right,root->data);
        } else {
            free(root);
            return NULL;
        }
        return root;
    }
    if(!search(root,data)){
        return root;
    }
    if(search(root->left,data)){
        root->left=deleteNode(root->left,data);
    }
    if(search(root->right,data)){
        root->right=deleteNode(root->right,data);
    }
    return root;
}

void print(bt *root){
    if(!root){
        return;
    }
    print(root->right);
    printf("%c",root->data);
    print(root->left);
}
