#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10

// Structure for linked list node
typedef struct Node {
    int key;
    int value;
    struct Node* next;
} Node;

// Function prototypes
int hashFunction(int key);
void insert(Node* hashTable[], int key, int value);
int search(Node* hashTable[], int key);
void display(Node* hashTable[]);
void freeTable(Node* hashTable[]);

int main() {
    Node* hashTable[TABLE_SIZE] = {NULL};
    
    // Insert some key-value pairs
    insert(hashTable, 5, 100);
    insert(hashTable, 15, 200);
    insert(hashTable, 25, 300);
    insert(hashTable, 6, 400);
    insert(hashTable, 16, 500);
    
    printf("Hash Table Contents:\n");
    display(hashTable);
    
    int searchKey = 15;
    printf("\nSearching for key %d:\n", searchKey);
    int result = search(hashTable, searchKey);
    
    if(result != -1) {
        printf("Key %d found with value: %d\n", searchKey, result);
    } else {
        printf("Key %d not found\n", searchKey);
    }
    
    searchKey = 99;
    printf("\nSearching for key %d:\n", searchKey);
    result = search(hashTable, searchKey);
    
    if(result != -1) {
        printf("Key %d found with value: %d\n", searchKey, result);
    } else {
        printf("Key %d not found\n", searchKey);
    }
    
    freeTable(hashTable);
    return 0;
}

int hashFunction(int key) {
    return key % TABLE_SIZE;
}

void insert(Node* hashTable[], int key, int value) {
    int index = hashFunction(key);
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    newNode->value = value;
    newNode->next = NULL;
    
    if(hashTable[index] == NULL) {
        hashTable[index] = newNode;
    } else {
        Node* temp = hashTable[index];
        while(temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

int search(Node* hashTable[], int key) {
    int index = hashFunction(key);
    Node* temp = hashTable[index];
    
    while(temp != NULL) {
        if(temp->key == key) {
            return temp->value;
        }
        temp = temp->next;
    }
    
    return -1;
}

void display(Node* hashTable[]) {
    for(int i = 0; i < TABLE_SIZE; i++) {
        printf("Index %d: ", i);
        Node* temp = hashTable[i];
        while(temp != NULL) {
            printf("(%d,%d) -> ", temp->key, temp->value);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void freeTable(Node* hashTable[]) {
    for(int i = 0; i < TABLE_SIZE; i++) {
        Node* temp = hashTable[i];
        while(temp != NULL) {
            Node* toFree = temp;
            temp = temp->next;
            free(toFree);
        }
    }
}