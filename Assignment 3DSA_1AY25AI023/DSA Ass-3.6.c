#include <stdio.h>
#include <stdlib.h>
#define MAX 20

struct node
{
    int vertex;
    struct node *next;
};

struct node *adj[MAX];
int visited[MAX];
int n = 6;

void addEdge(int u, int v)
{
    struct node *p;

    p = malloc(sizeof(struct node));
    p->vertex = v;
    p->next = adj[u];
    adj[u] = p;

    p = malloc(sizeof(struct node));
    p->vertex = u;
    p->next = adj[v];
    adj[v] = p;
}

// Recursive DFS
void dfs(int v)
{
    struct node *p;

    visited[v] = 1;
    printf("%d ", v);

    p = adj[v];

    while (p != NULL)
    {
        if (!visited[p->vertex])
            dfs(p->vertex);

        p = p->next;
    }
}

// BFS using queue
void bfs(int start)
{
    int q[MAX], front = 0, rear = -1;
    int v;
    struct node *p;

    for (v = 0; v < n; v++)
        visited[v] = 0;

    q[++rear] = start;
    visited[start] = 1;

    printf("BFS: ");

    while (front <= rear)
    {
        v = q[front++];
        printf("%d ", v);

        p = adj[v];

        while (p != NULL)
        {
            if (!visited[p->vertex])
            {
                visited[p->vertex] = 1;
                q[++rear] = p->vertex;
            }

            p = p->next;
        }
    }

    printf("\n");
}

// DFS spanning tree
void dfsTree(int v)
{
    struct node *p;

    visited[v] = 1;

    p = adj[v];

    while (p != NULL)
    {
        if (!visited[p->vertex])
        {
            printf("%d - %d\n", v, p->vertex);
            dfsTree(p->vertex);
        }

        p = p->next;
    }
}

// BFS spanning tree
void bfsTree(int start)
{
    int q[MAX], front = 0, rear = -1;
    int v;
    struct node *p;

    for (v = 0; v < n; v++)
        visited[v] = 0;

    q[++rear] = start;
    visited[start] = 1;

    printf("BFS Spanning Tree Edges:\n");

    while (front <= rear)
    {
        v = q[front++];

        p = adj[v];

        while (p != NULL)
        {
            if (!visited[p->vertex])
            {
                visited[p->vertex] = 1;
                printf("%d - %d\n", v, p->vertex);
                q[++rear] = p->vertex;
            }

            p = p->next;
        }
    }
}

// Connected components
void connected()
{
    int i, components = 0;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("Connected Components:\n");

    for (i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            components++;
            printf("Component %d: ", components);
            dfs(i);
            printf("\n");
        }
    }

    printf("Total components = %d\n", components);
}

int main()
{
    int i;

    for (i = 0; i < n; i++)
        adj[i] = NULL;

    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(2, 3);
    addEdge(3, 4);
    addEdge(4, 5);

    // DFS
    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("DFS: ");
    dfs(0);
    printf("\n");

    // BFS
    bfs(0);

    // Connected components
    connected();

    // DFS spanning tree
    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("\nDFS Spanning Tree Edges:\n");
    dfsTree(0);

    // BFS spanning tree
    bfsTree(0);

    return 0;
}

