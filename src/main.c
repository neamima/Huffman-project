#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/bt.h"
#include "../include/huffman.h"

int main(){

    int choice;
    char txtpath[256], datpath[256];
    char *compress = NULL, *text = NULL;
    FILE *rfile,*wfile;
    queue *queueroot=NULL;
    bt *btroot=NULL;


    while(1){
        printf("\n1. Compress a file \n2.decompress a file \n3.Exit \nEnter your choice: ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                printf("enter the path of your .txt file:");
                scanf("%s",txtpath);
                printf("enter where to store the compress data:");
                scanf("%s",datpath);
                rfile=fopen(txtpath,"r");
                if(!rfile){
                    printf("failed to open %s",rfile);
                    break;
                }
                wfile=fopen(datpath,"wb");
                if(!wfile){
                    printf("failed to open %s",wfile);
                    break;
                }
                char codechar[20];
                int freq[256]={0};
                char *code[256]={NULL};
                text=readtxtFile(rfile);
                countfreq(text,freq);
                queueroot=createQueue(freq);
                writequeue(wfile,queueroot);
                btroot=createTree(queueroot);
                generateCode(btroot,code,codechar,0);
                compress=compresstext(text,code);
                writebinaryfile(wfile,compress);
                fclose(rfile);
                fclose(wfile);
                free(text);
                free(compress);
                break;
            case 2:
                printf("enter the path of your .dat file:");
                scanf("%s",&datpath);
                printf("enter wher to store the text:");
                scanf("%s",&txtpath);
                rfile=fopen(datpath,"rb");
                if(!rfile){
                    printf("failed to open %s",rfile);
                    break;
                }
                wfile=fopen(txtpath,"w");
                if(!wfile){
                    printf("failed to open %s",wfile);
                    break;
                }
                queueroot=extractqueue(rfile);
                btroot=createTree(queueroot);
                compress=extractcomprestext(rfile);
                text=decompresstext(compress,btroot);
                fwrite(text,strlen(text),1,wfile);
                fclose(rfile);
                fclose(wfile);
                free(text);
                free(compress);
                break;
            case 3:
                return 0;
            default:
                printf("Invalide choice.\n");
        }
    }
    return 0;
}