#ifndef HUFFMAN_H
#define HUFFMAN_H

#include "./bt.h"

typedef struct queue {
    bt *pointer;
    struct queue *nxt;
} queue;


queue *createEleQueue(char data,int freq,bt *left,bt *right);
void countfreq(char *text,int *freq);
queue *insertQueue(queue *root, queue *ele);
int sizequeue(queue *root);
queue *createQueue(int *freq);
queue *deleteEleQueue(queue *root, char data);
bt *createTree(queue *root);
void generateCode(bt *root,char *code[],char *codechar, int length);
char *compresstext(char *text,char *code[]);
char *decompresstext(char *textcompress,bt *root);
char *readtxtFile(FILE *rfile);
void writetxtfile(FILE *wfile,char *text);
void writequeue(FILE *wfile,queue *root);
void writebinaryfile(FILE *wfile,char *textcompress);
queue *extractqueue(FILE *rfile);
char *extractcomprestext(FILE *rfile);




#endif // HUFFMAN_H