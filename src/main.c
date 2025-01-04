#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/bt.h"
#include "../include/huffman.h"

void printTree(bt* root, int space) {
    if (root == NULL) {
        return;
    }

    // Increase distance between levels
    space += 10;

    // Print right child first
    printTree(root->right, space);

    // Print the current node after space
    printf("\n");
    for (int i = 10; i < space; i++) {
        printf(" ");
    }
    if(root->data=='\0'){
        printf("*");
    }else {
        printf("%c\n", root->data);
    }
    // Print left child
    printTree(root->left, space);
}

void up(char *a[],char *b){
    for(int i = 0 ; i < 5 ; i++){
        if(!a[i]){
            a[i]=b;
            return;
        } else {
            int len=strlen(a[i])+2;
            char *temp=malloc(len);
            strcpy(temp,a[i]);
            a[i] = strdup(temp);
            free(temp);
            
        }
    }
}

int main(){
    char text[]="Je m'apelle amine mahraoui, je test une compression en utilisant huffman.";
    char temp[100];
    


    updateCount(freq,text,sizeof(text));
    queue *root=createQueue(freq);
    printqueue(root);
    printf("\n\n\n");
    bt *root2=createTree(root);
    updatecode(root2,code,temp,0);
    printcode(code);
    printf("\n\n\n");
    //printTree(root2,0);


    


    
    /*char *a[5]={NULL};
    
    
    char *b="1";
    up(a,b);

    for(int i = 0 ; i < 5 ; i++){
        printf("%s ",a[i]);
    }

    printf("\n");

    char *c="1";
    up(a,c);

    for(int i = 0 ; i < 5 ; i++){
        printf("%s ",a[i]);
    }

    return 0;*/

    


}
