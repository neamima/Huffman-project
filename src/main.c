#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/bt.h"
#include "../include/huffman.h"



int main(){
    
    char *fileName="test.txt";

    FILE *rfile=fopen(fileName,"r");
    if(!rfile){
        printf("ERREUR R!!");
        return 0;
    }
    FILE *wfile=fopen("test.dat","wb");
    if(!wfile){
        printf("ERREUR W!!");
        return 0;
    }

    char *text=codeCharFile(rfile,wfile);
    char *comptext=compress(text,code);
    //printf("%s",comptext);
    int size=strlen(comptext);
    writecompress(comptext,wfile);

    
    

    fclose(rfile);
    fclose(wfile);


    FILE *rfile2=fopen("test.dat","r");
    FILE *wfile2=fopen("test2.txt","w");

    decompress(rfile2,wfile2);
    //queue *root=extractqueue(rfile);
    //char *text=extractcompresstext(rfile);
    //printf("%s",text);

    fclose(rfile2);
    fclose(wfile2);

    return 0;
}
