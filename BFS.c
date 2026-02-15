#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

// Structure for graph
typedef struct Graph {
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Structure for queue
typedef struct Queue {
    int items[MAX_VERTICES];
    int front;
    int rear;
} Queue;

// Function prototypes
void initGraph(Graph* g, int vertices);
void addEdge(Graph* g, int src, int dest);
void initQueue(Queue* q);
bool isEmpty(Queue* q);
void enqueue(Queue* q, int value);
int dequeue(Queue* q);
void BFS(Graph* g, int startVertex, int target);

int main() {
    Graph g;
    initGraph(&g, 7);
    
    // Add edges
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 1, 4);
    addEdge(&g, 2, 5);
    addEdge(&g, 2, 6);
    
    printf("Graph adjacency matrix created with 7 vertices\n");
    printf("Edges: 0-1, 0-2, 1-3, 1-4, 2-5, 2-6\n\n");
    
    int startVertex = 0;
    int target = 5;
    
    printf("BFS traversal starting from vertex %d, searching for %d:\n", 
           startVertex, target);
    BFS(&g, startVertex, target);
    
    return 0;
}

void initGraph(Graph* g, int vertices) {
    g->numVertices = vertices;
    for(int i = 0; i < vertices; i++) {
        for(int j = 0; j < vertices; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

void addEdge(Graph* g, int src, int dest) {
    g->adjMatrix[src][dest] = 1;
    g->adjMatrix[dest][src] = 1;  // For undirected graph
}

void initQueue(Queue* q) {
    q->front = -1;
    q->rear = -1;
}

bool isEmpty(Queue* q) {
    return q->rear == -1;
}

void enqueue(Queue* q, int value) {
    if(q->rear == MAX_VERTICES - 1) {
        printf("Queue is full\n");
        return;
    }
    
    if(q->front == -1) {
        q->front = 0;
    }
    
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(Queue* q) {
    if(isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    
    int item = q->items[q->front];
    q->front++;
    
    if(q->front > q->rear) {
        q->front = q->rear = -1;
    }
    
    return item;
}

void BFS(Graph* g, int startVertex, int target) {
    bool visited[MAX_VERTICES] = {false};
    Queue q;
    initQueue(&q);
    
    visited[startVertex] = true;
    enqueue(&q, startVertex);
    
    printf("BFS Traversal: ");
    
    while(!isEmpty(&q)) {
        int currentVertex = dequeue(&q);
        printf("%d ", currentVertex);
        
        if(currentVertex == target) {
            printf("\nTarget %d found in BFS traversal!\n", target);
            return;
        }
        
        for(int i = 0; i < g->numVertices; i++) {
            if(g->adjMatrix[currentVertex][i] == 1 && !visited[i]) {
                visited[i] = true;
                enqueue(&q, i);
            }
        }
    }
    
    printf("\nTarget %d not found in BFS traversal\n", target);
}