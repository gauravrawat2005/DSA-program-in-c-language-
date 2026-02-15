#include <stdio.h>
#include <stdlib.h>

// Structure for BST node
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

// Function prototypes
Node* createNode(int data);
Node* insert(Node* root, int data);
Node* search(Node* root, int target);
void inorderTraversal(Node* root);
void freeTree(Node* root);

int main() {
    Node* root = NULL;
    
    // Insert nodes
    int values[] = {50, 30, 20, 40, 70, 60, 80};
    int n = sizeof(values) / sizeof(values[0]);
    
    for(int i = 0; i < n; i++) {
        root = insert(root, values[i]);
    }
    
    printf("BST Inorder Traversal: ");
    inorderTraversal(root);
    printf("\n");
    
    int searchKey = 40;
    printf("\nSearching for %d in BST:\n", searchKey);
    Node* result = search(root, searchKey);
    
    if(result != NULL) {
        printf("Node with value %d found in the BST\n", result->data);
    } else {
        printf("Node with value %d not found in the BST\n", searchKey);
    }
    
    searchKey = 100;
    printf("\nSearching for %d in BST:\n", searchKey);
    result = search(root, searchKey);
    
    if(result != NULL) {
        printf("Node with value %d found in the BST\n", result->data);
    } else {
        printf("Node with value %d not found in the BST\n", searchKey);
    }
    
    freeTree(root);
    return 0;
}

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, int data) {
    if(root == NULL) {
        return createNode(data);
    }
    
    if(data < root->data) {
        root->left = insert(root->left, data);
    } else if(data > root->data) {
        root->right = insert(root->right, data);
    }
    
    return root;
}

Node* search(Node* root, int target) {
    if(root == NULL || root->data == target) {
        return root;
    }
    
    if(target < root->data) {
        return search(root->left, target);
    }
    
    return search(root->right, target);
}

void inorderTraversal(Node* root) {
    if(root != NULL) {
        inorderTraversal(root->left);
        printf("%d ", root->data);
        inorderTraversal(root->right);
    }
}

void freeTree(Node* root) {
    if(root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}