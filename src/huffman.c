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

size_t sizequeue(queue *root){
    size_t size=0;
    while(root){
        size++;
        root=root->nxt;
    }
    return size;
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

char *readfile(FILE *rfile){
    if(!rfile){
        printf("ERROR");
        return NULL;
    }
    fseek(rfile,0L,SEEK_END);
    size_t file_size = ftell(rfile);
    fseek(rfile,0L,SEEK_SET);
    char *text=(char*)malloc(file_size);
    char charac=fgetc(rfile);
    for(int i=0;i<file_size;i++){
        text[i]=charac;
        charac = fgetc(rfile);
    }
    text[file_size]='\0';
    return text;
}

char *codeCharFile(FILE *rfile,FILE *wfile){
    int freq[256]={0};
    char codechar[20];
    
    char *text=readfile(rfile);
    int file_size=strlen(text);

    updateCount(freq,text,file_size);
    queue *root=createQueue(freq);
    queue *temp =root;
    size_t size=sizequeue(temp);
    


    fwrite(&size,sizeof(int),1,wfile);

    while(temp){
        fwrite(&temp->pointer->data,sizeof(char),1,wfile);
        fwrite(&temp->pointer->frequency,sizeof(int),1,wfile);
        temp=temp->nxt;
    }



    bt *root2=createTree(root);
    updatecode(root2,code,codechar,0);

    
    return text;
}

char *compress(char *text,char **code){
    int size=strlen(text);
    char *comptext=(char*)malloc(8*size);
    memset(comptext, 0, 8 * size);
    char charac=text[0];
    int i=1;
    while(code[charac] != NULL){
        strcat(comptext,code[charac]);
        i++;
        charac=text[i];
    }


    return comptext;
}

void writecompress(char *compresstext,FILE *wfile){
    int size=strlen(compresstext);
    fwrite(&size,sizeof(int),1,wfile);
    int rest=size%8,i,j,byte=0b0;
    if(rest){
        for(i=0;i<8-rest;i++){
            compresstext[size+i]='0';
        }
        compresstext[size+i+1]='\0';
    }
    for(i=0;i<(size/8)+1;i++){
        for(j=0;j<8;j++){
            char bit=compresstext[i*8+j];
            if(bit=='1'){
                byte=(byte << 1) | 1;
            }else if(bit=='0'){
                byte=(byte << 1) | 0;
            }
        }
        fwrite(&byte,1,1,wfile);
        byte=0b0;
    }

}



queue *extractqueue(FILE *rfile){
    int size,i,frequency;
    char data;
    
    fread(&size,sizeof(int),1,rfile);
    fread(&data,sizeof(char),1,rfile);
    fread(&frequency,sizeof(int),1,rfile);
    queue *root=createEleQueue(data,frequency,NULL,NULL);
    queue *temp=root;
    for(i=0;i<size-1;i++){
        fread(&data,sizeof(char),1,rfile);
        fread(&frequency,sizeof(int),1,rfile);
        queue *ele =createEleQueue(data,frequency,NULL,NULL);
        temp->nxt=ele;
        temp=temp->nxt;
    }
    return root;
}
char *extractcompresstext(FILE *rfile){
    int size,byte=0,mask=128,i,j;
    fread(&size,sizeof(int),1,rfile);
    //printf("%d    ",size);
    char *text=(char*)malloc(8*size);
    memset(text, 0, 8 * size);
    for(i=0;i<(size/8);i++){
        fread(&byte,1,1,rfile);
        for (j=0;j<8;j++){
            if(byte&mask){
                text[i*8+j]='1';
            }else{
                text[i*8+j]='0';
            }
            byte = byte << 1;
        }
    }
    text[size]='\0';
    return text;
}

char *decompresstext(char *comptext,bt *root){
    bt *temp=root;
    char *text=(char*)malloc(8*strlen(comptext));
    memset(text, 0, 8 * strlen(comptext));
    int i=0,j=0;
    while(comptext[i]!='\0'){
        while(temp->left && temp->right){
            //printf("%c",comptext[i]);
            if(comptext[i]=='0'){
                temp=temp->left;
            }else {
                temp=temp->right;
            }
            i++;
        }
        text[j]=temp->data;
        j++;
        temp=root;
    }
    
    return text;
}

void decompress(FILE *rfile,FILE *wfile){
    queue *root=extractqueue(rfile);
    bt *root2=createTree(root);
    char *comptext=extractcompresstext(rfile);
    //printf("%s",comptext);
    char *text=decompresstext(comptext,root2);
    fputs(text,wfile);
}