#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/bt.h"
#include "../include/huffman.h"



int main(){
    
    char *fileName="C:\\Users\\amine\\OneDrive\\Bureau\\test\\test.txt";


    char *text=codeCharFile(fileName);
    char *comptext=compress(text,code);
    printf("%s",comptext);

    return 0;
}
