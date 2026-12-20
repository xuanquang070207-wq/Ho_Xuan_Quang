#include<stdio.h>
#include<stdlib.h>
#define N 100
typedef struct node{
    int dest ;
    const char* weight;
    struct node* near;
} node;

typedef struct graph {
    node* AList[N]
} graph;
node* createnode(int dest,const char* weight) {
    node* newnode= (node*)malloc(sizeof(node));
    newnode->dest = dest;
    newnode->weight= weight;
    newnode->near= NULL;
    return newnode;
} 

void init_graph(graph* g,int n){
    for(int i=0;i<n;i++) {
        g->AList[i]=NULL;
    }
}

void addEdge(graph* g,int u,int v, const char* weight){
    int i=u-1;
    int j=v-1;
    node* node1= createnode(j,weight);
    node1->near = g->AList[i];
    g->AList[i]= node1;
    node* node2 = createnode(i, weight);
    node2->near = g->AList[j];
    g->AList[j] = node2;
}
void BST(graph* g, int st,int n, const char* names[]) {
    int start = st - 1;
    int visited[n];
    for(int i=0;i<n;i++){
        visited[i]=0;
    }
    int queue[n];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("\nBFS (bat dau tu %s): ", names[start]);
    while (front < rear) {
        int u = queue[front++];
        printf("%s ", names[u]);

        node* temp = g->AList[u];
        while (temp != NULL) {
            int v = temp->dest;
            if (!visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
            temp = temp->near;
        }
    }
    printf("\n");
}

int main () {
    const char* names[] = {"HN", "BN", "BG", "UB", "HP", "HD", "HY", "PL", "HB", "ST", "TN"};
    int n=11;
    graph g;
    init_graph(&g,n);
    addEdge(&g, 1, 6, "D1");   // HN - HD
    addEdge(&g, 6, 7, "D2");   // HD - HY
    addEdge(&g, 7, 8, "D3");   // HY - PL
    addEdge(&g, 1, 8, "D4");   // HN - PL
    addEdge(&g, 1, 9, "D5");   // HN - HB
    addEdge(&g, 1, 10, "D6");  // HN - ST
    addEdge(&g, 1, 11, "D7");  // HN - TN
    addEdge(&g, 1, 2, "D8");   // HN - BN
    addEdge(&g, 2, 3, "D9");   // BN - BG
    addEdge(&g, 3, 4, "D10");  // BG - UB
    addEdge(&g, 2, 4, "D11");  // BN - UB
    addEdge(&g, 4, 5, "D12");  // UB - HP
    addEdge(&g, 5, 6, "D13");  // HP - HD
    BST(&g,1,n,names);
}