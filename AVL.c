#include <stdio.h>
#include <stdlib.h>

struct Node {
    int value;
    int height;
    struct Node *left;
    struct Node *right;
};
int tinggi(struct Node *n){
    if(n == NULL) return 0;
    return n->height;
}
int max(int a, int b){
    return (a > b) ? a : b;
}
struct Node* buatNode(int x){
    struct Node *baru = (struct Node*)malloc(sizeof(struct Node));
    baru->value = x;
    baru->left = NULL;
    baru->right = NULL;
    baru->height = 1;
    return baru;
}
struct Node* rotasiKanan(struct Node *y){
    struct Node *x = y->left;
    struct Node *t2 = x->right;

    x->right = y;
    y->left = t2;

    y->height = 1 + max(tinggi(y->left), tinggi(y->right));
    x->height = 1 + max(tinggi(x->left), tinggi(x->right));
    return x;
}
struct Node* rotasiKiri(struct Node *x){
    struct Node *y = x->right;
    struct Node *t2 = y->left;

    y->left = x;
    x->right = t2;

    x->height = 1 + max(tinggi(x->left), tinggi(x->right));
    y->height = 1 + max(tinggi(y->left), tinggi(y->right));
    return y;
}
int getBalance(struct Node *n){
    if(n == NULL) return 0;
    return tinggi(n->left) - tinggi(n->right);
}
struct Node* insertAVL(struct Node *node, int key){

    if(node == NULL){
        return buatNode(key);}
    if(key < node->value){
        node->left = insertAVL(node->left, key);
    } else if(key > node->value){
        node->right = insertAVL(node->right, key);
    } else {
        return node;
    }
    node->height = 1 + max(tinggi(node->left), tinggi(node->right));
    int balance = getBalance(node);
    if(balance > 1 && key < node->left->value){
        return rotasiKanan(node);
    }
    if(balance < -1 && key > node->right->value){
        return rotasiKiri(node);
    }
    if(balance > 1 && key > node->left->value){
        node->left = rotasiKiri(node->left);
        return rotasiKanan(node);
    }
    if(balance < -1 && key < node->right->value){
        node->right = rotasiKanan(node->right);
        return rotasiKiri(node);
    }
    return node;
}
void inorder(struct Node *root){
    if(root != NULL){
        inorder(root->left);
        printf("%d ", root->value);
        inorder(root->right);}
}
int main(){
    struct Node *root = NULL;

    root = insertAVL(root, 30);
    root = insertAVL(root, 20);
    root = insertAVL(root, 40);
    root = insertAVL(root, 10); 

    printf("Inorder AVL Tree: ");
    inorder(root);
    return 0;
}
