#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* createNode(int val) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// --- RECURSIVE OPERATIONS ---
struct Node* insertRecursive(struct Node* root, int val) {
    if (root == NULL) return createNode(val);
    if (val < root->data)
        root->left = insertRecursive(root->left, val);
    else if (val > root->data)
        root->right = insertRecursive(root->right, val);
    return root;
}

struct Node* searchRecursive(struct Node* root, int key) {
    if (root == NULL || root->data == key)
        return root;
    if (key < root->data)
        return searchRecursive(root->left, key);
    return searchRecursive(root->right, key);
}

// --- ITERATIVE OPERATIONS ---
struct Node* insertIterative(struct Node* root, int val) {
    struct Node* newNode = createNode(val);
    if (root == NULL) return newNode;

    struct Node *curr = root, *parent = NULL;
    while (curr != NULL) {
        parent = curr;
        if (val < curr->data)
            curr = curr->left;
        else if (val > curr->data)
            curr = curr->right;
        else {
            free(newNode); // Ignore duplicates
            return root;
        }
    }
    if (val < parent->data)
        parent->left = newNode;
    else
        parent->right = newNode;
    return root;
}

struct Node* searchIterative(struct Node* root, int key) {
    while (root != NULL && root->data != key) {
        if (key < root->data)
            root = root->left;
        else
            root = root->right;
    }
    return root;
}

void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void freeTree(struct Node* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    int n = 10000;
    int *arr = (int*)malloc(n * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }

    struct Node *rootRec = NULL, *rootIter = NULL;
    clock_t start, end;

    // 1. Measure Recursive Insertion
    start = clock();
    for (int i = 0; i < n; i++) {
        rootRec = insertRecursive(rootRec, arr[i]);
    }
    end = clock();
    double timeRecInsert = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 2. Measure Iterative Insertion
    start = clock();
    for (int i = 0; i < n; i++) {
        rootIter = insertIterative(rootIter, arr[i]);
    }
    end = clock();
    double timeIterInsert = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 3. Measure Recursive Search (searching all elements)
    start = clock();
    for (int i = 0; i < n; i++) {
        searchRecursive(rootRec, arr[i]);
    }
    end = clock();
    double timeRecSearch = ((double)(end - start)) / CLOCKS_PER_SEC;

    // 4. Measure Iterative Search (searching all elements)
    start = clock();
    for (int i = 0; i < n; i++) {
        searchIterative(rootIter, arr[i]);
    }
    end = clock();
    double timeIterSearch = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("--- Performance Comparison (N = %d elements) ---\n", n);
    printf("Recursive Insertion Time : %f seconds\n", timeRecInsert);
    printf("Iterative Insertion Time : %f seconds\n", timeIterInsert);
    printf("Recursive Search Time    : %f seconds\n", timeRecSearch);
    printf("Iterative Search Time    : %f seconds\n", timeIterSearch);

    freeTree(rootRec);
    freeTree(rootIter);
    free(arr);
    return 0;
}
