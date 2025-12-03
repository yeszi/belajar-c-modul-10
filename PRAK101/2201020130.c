#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
} Node;

Node* newNode(int value) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->data = value;
    node->left = node->right = NULL;
    return node;
}

Node* insert(Node* root, int value) {
    if (root == NULL) return newNode(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else
        root->right = insert(root->right, value);
    return root;
}

void printTree(Node* root, int depth) {
    if (root == NULL) return;

    if (root->right != NULL)
        printTree(root->right, depth + 1);

    for (int i = 0; i < depth; i++)
        printf("   ");
    if (depth == 0)
        printf("%d (root)\n", root->data);
    else
        printf("%d\n", root->data);

    if (root->left != NULL)
        printTree(root->left, depth + 1);
}

int main() {
    Node *root = NULL;
    char lanjut;
    int angka;

    do {
        printf("Masukkan angka bulat: ");
        scanf("%d", &angka);
        root = insert(root, angka);

        printf("\nSusunan Binary Tree:\n");
        printTree(root, 0);

        printf("\nMasih ada masukan? (Y/T): ");
        scanf(" %c", &lanjut);
    } while (lanjut == 'Y' || lanjut == 'y');

    printf("\nProgram selesai.\n");
    return 0;
}
