#ifndef HUFFMAN_H
#define HUFFMAN_H

#include "./bt.h"

typedef struct queue {
    bt *pointer;
    struct queue *nxt;
} queue;

extern int freq[256];
extern char *code[256];

void updateCount(int *tab, char *text,int size);
queue *createEleQueue(char data,int frequency,bt *left,bt *right);
queue *insertQueue(queue *root,queue *ele);
queue *createQueue(int *tab);
void printqueue(queue *root);
queue *deleteEleQueue(queue *root,char data);

bt *createTree(queue *root);
void updatecode(bt *root,char *code[],char *codechar, int length);
void printcode(char *code[]);
char *codeCharFile(FILE *rfile, FILE *wfile);
char *compress(char *text,char **code);
void writecompress(char *compresstext,FILE *wfile);
queue *extractqueue(FILE *rfile);
char *extractcompresstext(FILE *rfile);
char *decompresstext(char *comptext,bt *root);
void decompress(FILE *rfile,FILE *wfile);

#endif // HUFFMAN_H