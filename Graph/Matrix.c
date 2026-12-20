#include<stdio.h>
#define N 100
typedef struct graph {
    int n; // so dinh
    int m;// so canh
    bool directed;
    const char* A[N][N];
} graph;

void init_graph (graph* g, int n, bool direc) {
    g->n =n;
    g->m=0;
    g->directed = direc;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++) {
            g-> A[i][j] = "0";
        }
    }
}

void addEdge( graph* g, int u, int v, const char* weight) {
    g->A[u][v] = weight;
    if(!g->directed) g->A[v][u]=weight;
    g->m++;
}

int isSame(const char* a, const char* b) {
    int i=0;
    while((a[i]!='\0') && (b[i]!='\0')){
        if(a[i]!= b[i]) return 0;
        i++;
    }
    return a[i]==b[i];
}

void BST(graph* g, int st,int n,const char* names[]){
    int start= st-1;
    int visited[n];
    for(int i=0;i<n;i++){
        visited[i]=0;
    }
    int queue[n];
    int front=0, rear=0;
    visited[start]=1;
    queue[rear++]=start;
    printf("BFS (bat dau tu %s): ", names[start]);
    while(front<rear) {
        int u= queue[front++];
        printf("%s ", names[u]);
        for (int v = 0; v < n; v++) {
            if(!visited[v] && ! isSame(g->A[u+1][v+1],"0")){
                visited[v]=1;
                queue[rear++]= v;
            }
        }
    }
    printf("\n");
}

int main () {
    const char* names[] = {"HN", "BN", "BG", "UB", "HP", "HD", "HY", "PL", "HB", "ST", "TN"};
    int n=11;
    graph g;
    init_graph(&g,n,0);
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
    // Ham in ra ma tran ke
    /*printf("     "); 
    for (int i = 0; i < n; i++) {
        printf("%-4s", names[i]);
    }
    printf("\n");

    for (int i = 1; i <=n; i++) {
        printf("%-4s ", names[i-1]);
        for (int j = 1; j <= n; j++) {
            printf("%-4s", g.A[i][j]);
        }
        printf("\n");
    }*/
    BST(&g,1,n,names);
}