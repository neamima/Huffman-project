#include <stdio.h>
#include <stdlib.h>
#include "../include/bt.h"
#include "../include/huffman.h"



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
    
    return 0;
}
