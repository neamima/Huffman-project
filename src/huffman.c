#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/huffman.h"
#include "../include/bt.h"

queue *createEleQueue(char data,int freq,bt *left,bt *right){
    queue *root=(queue*)malloc(sizeof(queue));
    root->pointer=createNode(data,freq,left,right);
    root->nxt=NULL;
    return root;
}


void countfreq(char *text,int *freq){
    int i=0;
    while(text[i]!='\0'){
        char charactere=text[i];
        freq[charactere]+=1;
        i++;
    }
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

queue *createQueue(int *freq){
    queue *root=NULL;
    for (int i=0;i<256;i++){
        if(freq[i]!=0){
            queue *ele=createEleQueue(i,freq[i],NULL,NULL);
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

int sizequeue(queue *root){
   if(!root){
    return 0;
   }
   return 1+sizequeue(root->nxt);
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

void generateCode(bt *root,char *code[],char *codechar, int length){
    if(!root){
        return;
    }
    if(!root->left && !root->right){
        codechar[length] = '\0';
        code[root->data] = strdup(codechar);
        return;
    }
    codechar[length] = '0';
    generateCode(root->left, code, codechar, length + 1);
    codechar[length] = '1';
    generateCode(root->right, code, codechar, length + 1);
}

char *compresstext(char *text, char *code[]) {
    int size = strlen(text);
    int total_size = 0;
    for (int i = 0; i < size; i++) {
        total_size += strlen(code[(unsigned char)text[i]]);
    }
    char *textcompress = (char *)malloc(total_size + 1);
    if (!textcompress) {
        return NULL;
    }
    textcompress[0] = '\0';
    for (int i = 0; i < size; i++) {
        strcat(textcompress, code[(unsigned char)text[i]]);
    }
    return textcompress;
}


char *decompresstext(char *textcompress,bt *root){
    int size=strlen(textcompress);
    char *text =(char *)malloc(size);
    if (!textcompress) {
        return NULL;
    }
    text[0]='\0';
    int i=0,j=0;
    while(textcompress[i] != '\0'){
        bt *temp=root;
        while(temp->left && temp->right){
            if(textcompress[i]=='0'){
                temp=temp->left;
            } else {
                temp=temp->right;
            }
            i++;
        }
        text[j]=temp->data;
        j++;
    }
    text[j]='\0';
    return text;
}


char *readtxtFile(FILE *rfile){
    fseek(rfile, 0, SEEK_END);
    long file_size = ftell(rfile);
    fseek(rfile, 0, SEEK_SET);
    char *content = (char *)malloc(file_size + 1);
    if (content == NULL) {
        perror("Memory allocation failed");
        fclose(rfile);
        return NULL;
    }
    fread(content, 1, file_size, rfile);
    content[file_size] = '\0';
    return content;
}

void writetxtfile(FILE *wfile,char *text){
    int size =strlen(text);
    fwrite(text,size*sizeof(char),1,wfile);
}

void writequeue(FILE *wfile,queue *root){
    int size=sizequeue(root);
    fwrite(&size,sizeof(int),1,wfile);
    queue *temp=root;
    while(temp){
        fwrite(&temp->pointer->data,sizeof(char),1,wfile);
        fwrite(&temp->pointer->frequency,sizeof(int),1,wfile);
        temp=temp->nxt;
    }
}

void writebinaryfile(FILE *wfile,char *textcompress){
    int size=strlen(textcompress);
    fwrite(&size,sizeof(int),1,wfile);
    int rest = size%8,i,j;
    if(rest){
        for(i=0;i<8-rest;i++){
            textcompress[size+i]='0';
        }
        textcompress[size+i]='\0';
    }
    int newsize=strlen(textcompress);
    for(i =0;i<newsize/8;i++){
        int byte=0;
        for (j=0;j<8;j++){
            if(textcompress[i*8+j]=='0'){
                byte=byte << 1;
            } else {
                byte =(byte << 1) + 1;
            }
        }
        fwrite(&byte,1,1,wfile);
    }
}


queue *extractqueue(FILE *rfile){
    int size,i;
    fread(&size,sizeof(int),1,rfile);
    char data;
    int frequency;
    fread(&data,sizeof(char),1,rfile);
    fread(&frequency,sizeof(int),1,rfile);
    queue *root=createEleQueue(data,frequency,NULL,NULL);
    queue *temp=root;
    for (i=1;i<size;i++){
        fread(&data,sizeof(char),1,rfile);
        fread(&frequency,sizeof(int),1,rfile);
        queue *ele=createEleQueue(data,frequency,NULL,NULL);
        temp->nxt=ele;
        temp=temp->nxt;
    }
    return root;
}


char *extractcomprestext(FILE *rfile){
    int real_size,i,j,byte,mask=128;
    fread(&real_size,sizeof(int),1,rfile);
    int size=real_size+(8-real_size%8);
    char *compresstext=(char*)malloc(size);
    for (i=0;i<size/8;i++){
        fread(&byte,1,1,rfile);
        for(j=0;j<8;j++){
            if(byte & mask){
                compresstext[i*8+j]='1';
            } else {
                compresstext[i*8+j]='0';
            }
            byte = byte << 1;
        }
    }
    compresstext[real_size]='\0';
    return compresstext;
}