#include <stdio.h>
#include <stdlib.h>
#include "../include/bt.h"
#include "../include/huffman.h"



int main(){
    
    char *fileName="C:\\Users\\amine\\OneDrive\\Bureau\\test\\test.txt";


    codeCharFile(fileName);
    printcode(code);

    return 0;
}
