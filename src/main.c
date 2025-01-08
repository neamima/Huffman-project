#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/bt.h"
#include "../include/huffman.h"



int main(){
    
    char *fileName="C:\\Users\\amine\\OneDrive\\Bureau\\test\\test.txt";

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
    int size=strlen(comptext);
    writecompress(comptext,wfile);

    
    

    fclose(rfile);
    fclose(wfile);

    return 0;
}
