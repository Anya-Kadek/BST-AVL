#include <stdio.h>
#include <stdlib.h>

struct Node {
    int value;
    struct Node *left;
    struct Node *right;
};

struct Node* newNode(int value) {
    struct Node* temp = (struct Node*) malloc(sizeof(struct Node));
    temp->value = value;
    temp->left = temp->right = NULL;
    return temp;
}

struct Node* insert(struct Node* root, int value) {
    if (root == NULL)
        return newNode(value);

    if (value < root->value)
        root->left = insert(root->left, value);
    else if (value > root->value)
        root->right = insert(root->right, value);

    return root;
}

struct Node* minValueNode(struct Node* node) {
    struct Node* curr = node;
    while (curr->left != NULL)
        curr = curr->left;
    return curr;
}

struct Node* DELETE(struct Node* root, int key) {

    if (root == NULL)
        return NULL;

    if (key < root->value) {
        root->left = DELETE(root->left, key);
    }
    else if (key > root->value) {
        root->right = DELETE(root->right, key);
    }
    else {
        if (root->left == NULL)
            return root->right;

        if (root->right == NULL)
            return root->left;

        struct Node* succ = minValueNode(root->right);
        root->value = succ->value;

        root->right = DELETE(root->right, succ->value);
    }

    return root;
}

void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->value);
        inorder(root->right);
    }
}

int main() {
    struct Node* root = NULL;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Inorder sebelum delete: ");
    inorder(root);

    int key = 50; 
    root = DELETE(root, key);

    printf("\nInorder setelah delete node %d: ", key);
    inorder(root);

    return 0;
}
