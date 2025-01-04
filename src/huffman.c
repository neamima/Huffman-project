#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/huffman.h"
#include "../include/bt.h"

char *code[256]={NULL};



void updateCount(int *tab, char *text,int size){
    for (char *data=text;data<text+size;data++){
        tab[data[0]]+=1;
    }
}

queue *createEleQueue(char data,int frequency,bt *left,bt *right){
    queue *root=(queue*)malloc(sizeof(queue));
    root->pointer=createNode(data,frequency,left,right);
    root->nxt=NULL;
    return root;
}

queue *insertQueue(queue *root, queue *ele){
    if (!root){
        return ele;
    }
    if(root->pointer->frequency<ele->pointer->frequency){
        root->nxt=insertQueue(root->nxt,ele);
        return root;
    }else {
        ele->nxt=root;
        return ele;
    }

}

queue *createQueue(int *tab){
    queue *root=NULL;
    for (int i=0;i<256;i++){
        if(tab[i]!=0){
            queue *ele=createEleQueue(i,tab[i],NULL,NULL);
            root=insertQueue(root,ele);
        }
    }
    return root;
}

queue *deleteEleQueue(queue *root, char data){
    if(!root){
        return root;
    }
    if(root->pointer->data==data){
        queue *temp=root->nxt;
        free(root);
        return temp;
    }else{
        root->nxt=deleteEleQueue(root->nxt,data);
        return root;
    }

}

void printqueue(queue *root){
    if(!root){
        return;
    }
    printf("data : %c \t frequency : %d \n",root->pointer->data,root->pointer->frequency);
    printqueue(root->nxt);
}

bt *createTree(queue *root){
    if(!root){
        return NULL;
    }
    if(!root->nxt){
        return root->pointer;
    }
    queue *temp=createEleQueue('\0',root->pointer->frequency+root->nxt->pointer->frequency,root->pointer,root->nxt->pointer);
    root=deleteEleQueue(root,root->pointer->data);
    root=deleteEleQueue(root,root->pointer->data);
    root=insertQueue(root,temp);
    return createTree(root);
}




void updatecode(bt *root,char *code[],char *codechar, int length){
    if(!root){
        return;
    }
    if(!root->left && !root->right){
        codechar[length] = '\0';
        code[root->data] = strdup(codechar);
        return;
    }
    codechar[length] = '0';
    updatecode(root->left, code, codechar, length + 1);
    codechar[length] = '1';
    updatecode(root->right, code, codechar, length + 1);
}

void printcode(char *code[]){
    for(int i=0;i<256;i++){
        if(code[i]){
            printf("%c -> %s\n",i,code[i]);
        }
    }
}

char **codeCharFile(char *fileName){
    int freq[256]={0};
    char codechar[20];
    
    FILE *file=fopen(fileName,"r");
    if(!file){
        printf("ERROR");
        return NULL;
    }
    fseek(file,0L,SEEK_END);
    size_t file_size = ftell(file);
    fseek(file,0L,SEEK_SET);
    char *text=(char*)malloc(file_size);
    char charac=fgetc(file);
    for(int i=0;i<file_size;i++){
        text[i]=charac;
        charac = fgetc(file);
    }
    fclose(file);

    updateCount(freq,text,file_size);
    queue *root=createQueue(freq);
    bt *root2=createTree(root);



    updatecode(root2,code,codechar,0);
    return code;
}