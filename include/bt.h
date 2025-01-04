#ifndef BT_H
#define BT_H


typedef struct bt {
    char data;
    int frequency;
    struct bt * left;
    struct bt * right;
} bt;

bt * createNode(char data,int frequency,bt *left,bt *right);
bt *insert(bt *root,char data,int frequency);
bt *deleteNode(bt *root,char data);
bt *search(bt *root,char data);
void print(bt *root);

#endif // BT_H