#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int a[MAX][MAX];
int n, directed, edges = 0;

struct node
{
    int vertex;
    struct node *next;
};

struct node *list[MAX];

void insertEdge(int u, int v)
{
    struct node *p;

    if (u < 0 || v < 0 || u >= n || v >= n || u == v)
    {
        printf("Invalid edge\n");
        return;
    }

    if (a[u][v] == 1)
    {
        printf("Edge already exists\n");
        return;
    }

    a[u][v] = 1;

    p = malloc(sizeof(struct node));
    p->vertex = v;
    p->next = list[u];
    list[u] = p;

    if (!directed)
    {
        a[v][u] = 1;

        p = malloc(sizeof(struct node));
        p->vertex = u;
        p->next = list[v];
        list[v] = p;
    }

    edges++;
}

void deleteEdge(int u, int v)
{
    struct node *p, *prev;

    if (u < 0 || v < 0 || u >= n || v >= n ||
        a[u][v] == 0)
    {
        printf("Edge not found\n");
        return;
    }

    a[u][v] = 0;

    prev = NULL;
    p = list[u];

    while (p != NULL)
    {
        if (p->vertex == v)
        {
            if (prev == NULL)
                list[u] = p->next;
            else
                prev->next = p->next;

            free(p);
            break;
        }

        prev = p;
        p = p->next;
    }

    if (!directed)
    {
        a[v][u] = 0;

        prev = NULL;
        p = list[v];

        while (p != NULL)
        {
            if (p->vertex == u)
            {
                if (prev == NULL)
                    list[v] = p->next;
                else
                    prev->next = p->next;

                free(p);
                break;
            }

            prev = p;
            p = p->next;
        }
    }

    edges--;
}

int adjacent(int u, int v)
{
    if (u < 0 || v < 0 || u >= n || v >= n)
        return 0;

    return a[u][v];
}

int isEmpty()
{
    return edges == 0;
}

void displayMatrix()
{
    int i, j;

    printf("\nAdjacency Matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%d ", a[i][j]);

        printf("\n");
    }
}

void displayList()
{
    int i;
    struct node *p;

    printf("\nAdjacency List:\n");

    for (i = 0; i < n; i++)
    {
        printf("%d -> ", i);

        p = list[i];

        while (p != NULL)
        {
            printf("%d -> ", p->vertex);
            p = p->next;
        }

        printf("NULL\n");
    }
}

void degrees()
{
    int i, j, in, out, degree;

    for (i = 0; i < n; i++)
    {
        in = out = degree = 0;

        for (j = 0; j < n; j++)
        {
            out += a[i][j];
            in += a[j][i];
        }

        if (directed)
            printf("Vertex %d: In=%d Out=%d\n",
                   i, in, out);
        else
        {
            degree = out;
            printf("Vertex %d: Degree=%d\n",
                   i, degree);
        }
    }
}

int main()
{
    int i, u, v, ch, j;
    int count = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter 0 for undirected, 1 for directed: ");
    scanf("%d", &directed);

    for (i = 0; i < n; i++)
        list[i] = NULL;

    while (1)
    {
        printf("\n1.Insert Edge");
        printf("\n2.Delete Edge");
        printf("\n3.Adjacent");
        printf("\n4.Is Empty");
        printf("\n5.Display Matrix");
        printf("\n6.Display List");
        printf("\n7.Degrees");
        printf("\n8.Memory Usage");
        printf("\n9.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter u and v: ");
                scanf("%d%d", &u, &v);
                insertEdge(u, v);
                break;

            case 2:
                printf("Enter u and v: ");
                scanf("%d%d", &u, &v);
                deleteEdge(u, v);
                break;

            case 3:
                printf("Enter u and v: ");
                scanf("%d%d", &u, &v);

                if (adjacent(u, v))
                    printf("Adjacent\n");
                else
                    printf("Not adjacent\n");
                break;

            case 4:
                if (isEmpty())
                    printf("Graph is empty\n");
                else
                    printf("Graph is not empty\n");
                break;

            case 5:
                displayMatrix();
                break;

            case 6:
                displayList();
                break;

            case 7:
                degrees();
                break;

            case 8:
                for (i = 0; i < n; i++)
                {
                    for (j = 0; j < n; j++)
                        count += a[i][j];
                }

                printf("Matrix memory = %lu bytes\n",
                       (unsigned long)(n*n*sizeof(int)));

                printf("List node memory = %lu bytes\n",
                       (unsigned long)(count*sizeof(struct node)));

                printf("List total approximate memory = %lu bytes\n",
                       (unsigned long)(n*sizeof(struct node *) +
                       count*sizeof(struct node)));

                break;

            case 9:
                return 0;
        }
    }
}

