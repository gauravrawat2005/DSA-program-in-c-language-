#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

// Structure for graph
typedef struct Graph {
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Function prototypes
void initGraph(Graph* g, int vertices);
void addEdge(Graph* g, int src, int dest);
void DFS(Graph* g, int startVertex, int target);
void DFSUtil(Graph* g, int vertex, bool visited[], int target, bool* found);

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
    
    printf("DFS traversal starting from vertex %d, searching for %d:\n", 
           startVertex, target);
    DFS(&g, startVertex, target);
    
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

void DFS(Graph* g, int startVertex, int target) {
    bool visited[MAX_VERTICES] = {false};
    bool found = false;
    
    printf("DFS Traversal: ");
    DFSUtil(g, startVertex, visited, target, &found);
    
    if(!found) {
        printf("\nTarget %d not found in DFS traversal\n", target);
    }
}

void DFSUtil(Graph* g, int vertex, bool visited[], int target, bool* found) {
    visited[vertex] = true;
    printf("%d ", vertex);
    
    if(vertex == target) {
        printf("\nTarget %d found in DFS traversal!\n", target);
        *found = true;
        return;
    }
    
    for(int i = 0; i < g->numVertices; i++) {
        if(g->adjMatrix[vertex][i] == 1 && !visited[i]) {
            DFSUtil(g, i, visited, target, found);
            if(*found) {
                return;
            }
        }
    }
}