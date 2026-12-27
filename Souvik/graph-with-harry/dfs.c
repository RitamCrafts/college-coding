#include <stdio.h>

void initGrph(int v, int adj[v][v]){
    for(int i = 0; i<v; i++){
        for(int j = 0; j<v; j++){
            adj[i][j] = 0;
        }
    }
}

void addEdge(int v, int i, int j, int adj[v][v], int isDirected){
    if(isDirected != 0 && isDirected != 1){
        return;
    }

    if(i<0 || i>=v || j<0 || j>=v){
        return;
    }

    if(isDirected == 1){
        adj[i][j] = 1;
    }else{
        adj[i][j] = 1;
        adj[j][i] = 1;
    }
}

void dfs_visit(int v, int adj[v][v], int visited[v], int vertex) {

    visited[vertex] = 1;
    printf("%d ", vertex);

    for(int i = 0; i < v; i++) {
        if(adj[vertex][i] == 1 && visited[i] == 0) {
            dfs_visit(v, adj, visited, i);
        }
    }
}

void dfs(int start, int v, int adj[v][v]){
    int visited[v];
    for(int i = 0; i<v; i++){
        visited[i] = 0;
    }
    dfs_visit(v,adj,visited,start);
}

int main(){
    int v,e;
    int source,dest;
    int isDirected;

    printf("Enter No of vertices and edges: ");
    scanf("%d %d",&v,&e);

    int adj[v][v];
    initGrph(v,adj);

    printf("Enter Directed status(0/1): ");
    scanf("%d",&isDirected);

    for(int i = 0; i<e; i++){
        printf("Enter Source and destination: ");
        scanf("%d %d",&source,&dest);
        addEdge(v,source,dest,adj,isDirected);
    }

    int start;
    printf("Enter Start vertex: ");
    scanf("%d",&start);
    printf("Your DFS: \n");
    dfs(start,v,adj);
    return 0;
}