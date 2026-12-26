#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct node
{
    char data;
    struct node *left, *right;
};

struct node *queue[MAX];
int front = 0, rear = -1;

void enqueue(struct node *p)
{
    queue[++rear] = p;
}

struct node *dequeue()
{
    return queue[front++];
}

struct node *create(char a[])
{
    struct node *root, *p;
    int i = 1;

    if(a[0] == '#')
        return NULL;

    root = (struct node *)malloc(sizeof(struct node));
    root->data = a[0];
    root->left = root->right = NULL;

    enqueue(root);

    while(front <= rear)
    {
        p = dequeue();

        if(a[i] != '#')
        {
            p->left = (struct node *)malloc(sizeof(struct node));
            p->left->data = a[i];
            p->left->left = p->left->right = NULL;
            enqueue(p->left);
        }
        i++;

        if(a[i] != '#')
        {
            p->right = (struct node *)malloc(sizeof(struct node));
            p->right->data = a[i];
            p->right->left = p->right->right = NULL;
            enqueue(p->right);
        }
        i++;
    }

    return root;
}

void preorder(struct node *p)
{
    if(p != NULL)
    {
        printf("%c ", p->data);
        preorder(p->left);
        preorder(p->right);
    }
}

void inorder(struct node *p)
{
    if(p != NULL)
    {
        inorder(p->left);
        printf("%c ", p->data);
        inorder(p->right);
    }
}

void postorder(struct node *p)
{
    if(p != NULL)
    {
        postorder(p->left);
        postorder(p->right);
        printf("%c ", p->data);
    }
}

void iterativeInorder(struct node *root)
{
    struct node *stack[MAX];
    struct node *p = root;
    int top = -1;

    while(p != NULL || top != -1)
    {
        while(p != NULL)
        {
            stack[++top] = p;
            p = p->left;
        }

        p = stack[top--];
        printf("%c ", p->data);
        p = p->right;
    }
}

void levelorder(struct node *root)
{
    struct node *q[MAX];
    int f = 0, r = -1;

    if(root == NULL)
        return;

    q[++r] = root;

    while(f <= r)
    {
        struct node *p = q[f++];
        printf("%c ", p->data);

        if(p->left != NULL)
            q[++r] = p->left;

        if(p->right != NULL)
            q[++r] = p->right;
    }
}

int nodes(struct node *p)
{
    if(p == NULL)
        return 0;

    return 1 + nodes(p->left) + nodes(p->right);
}

int leaves(struct node *p)
{
    if(p == NULL)
        return 0;

    if(p->left == NULL && p->right == NULL)
        return 1;

    return leaves(p->left) + leaves(p->right);
}

int degree2(struct node *p)
{
    if(p == NULL)
        return 0;

    if(p->left != NULL && p->right != NULL)
        return 1 + degree2(p->left) + degree2(p->right);

    return degree2(p->left) + degree2(p->right);
}

int height(struct node *p)
{
    int l, r;

    if(p == NULL)
        return 0;

    l = height(p->left);
    r = height(p->right);

    return 1 + (l > r ? l : r);
}

int main()
{
    struct node *root;
    char a[MAX][10];
    int i = 0, n, l, d, h;

    printf("Enter level order elements (# for no child):\n");

    while(scanf("%s", a[i]) == 1)
    {
        if(a[i][0] == '\0')
            break;
        i++;
        if(i == MAX)
            break;
    }

    root = create((char *)a);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nInorder: ");
    inorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\nIterative Inorder: ");
    iterativeInorder(root);

    printf("\nLevel Order: ");
    levelorder(root);

    n = nodes(root);
    l = leaves(root);
    d = degree2(root);
    h = height(root);

    printf("\n\nTotal Nodes: %d", n);
    printf("\nLeaf Nodes: %d", l);
    printf("\nDegree 2 Nodes: %d", d);
    printf("\nHeight: %d", h);

    printf("\nMaximum Nodes: %d", (1 << h) - 1);

    printf("\nFull Binary Tree: ");
    if(l == d + 1)
        printf("Yes");
    else
        printf("No");

    printf("\nCheck n0 = n2 + 1: ");
    printf("%d = %d + 1", l, d);

    return 0;
}
