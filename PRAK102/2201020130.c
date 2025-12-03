#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    int height;
    struct Node *left, *right;
} Node;

// Mendapatkan tinggi node
int height(Node* n) {
    return n ? n->height : 0;
}

// Nilai maksimum
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Membuat node baru
Node* newNode(int value) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->data = value;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

// Rotasi kanan
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

// Rotasi kiri
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

// Mendapatkan balance factor
int getBalance(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

// Insert AVL Tree
Node* insert(Node* node, int key) {
    if (node == NULL)
        return newNode(key);

    if (key < node->data)
        node->left = insert(node->left, key);
    else if (key > node->data)
        node->right = insert(node->right, key);
    else
        return node; // duplikat

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    // KASUS ROTASI
    if (balance > 1 && key < node->left->data)
        return rotateRight(node);
    if (balance < -1 && key > node->right->data)
        return rotateLeft(node);
    if (balance > 1 && key > node->left->data) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && key < node->right->data) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

// Cetak tree (inorder display)
void printTree(Node* root, int depth) {
    if (root == NULL) return;
    if (root->right) printTree(root->right, depth + 1);

    for (int i = 0; i < depth; i++) printf("   ");
    printf("%d\n", root->data);

    if (root->left) printTree(root->left, depth + 1);
}

int main() {
    Node *root = NULL;
    char lanjut;
    int angka;

    do {
        printf("Masukkan angka bulat: ");
        scanf("%d", &angka);
        root = insert(root, angka);

        printf("\nSusunan AVL Tree:\n");
        printTree(root, 0);

        printf("\nMasih ada masukan? (Y/T): ");
        scanf(" %c", &lanjut);
    } while (lanjut == 'Y' || lanjut == 'y');

    printf("\nProgram selesai.\n");
    return 0;
}
