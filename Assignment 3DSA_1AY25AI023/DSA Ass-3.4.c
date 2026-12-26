#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    int lthread, rthread;
    struct node *left, *right;
};

struct node *head;

struct node *create(int x)
{
    struct node *p = malloc(sizeof(struct node));

    p->data = x;
    p->left = p->right = NULL;
    p->lthread = p->rthread = 0;

    return p;
}

// Insert into ordinary BST
struct node *bstInsert(struct node *root, int x)
{
    if (root == NULL)
        return create(x);

    if (x < root->data)
        root->left = bstInsert(root->left, x);

    else if (x > root->data)
        root->right = bstInsert(root->right, x);

    return root;
}

// Find leftmost node
struct node *leftMost(struct node *p)
{
    if (p == head)
        return head;

    while (p->lthread == 0)
        p = p->left;

    return p;
}

// Convert ordinary tree to threaded tree
void makeThreads(struct node *p, struct node **prev)
{
    if (p == NULL)
        return;

    makeThreads(p->left, prev);

    if (p->left == NULL)
    {
        p->left = *prev;
        p->lthread = 1;
    }

    if (*prev != head && (*prev)->right == NULL)
    {
        (*prev)->right = p;
        (*prev)->rthread = 1;
    }

    *prev = p;

    makeThreads(p->right, prev);
}

// Inorder traversal without recursion or stack
void inorder()
{
    struct node *p = leftMost(head->left);

    printf("Inorder: ");

    while (p != head)
    {
        printf("%d ", p->data);

        if (p->rthread == 1)
            p = p->right;
        else
            p = leftMost(p->right);
    }

    printf("\n");
}

// Insert right child, preserving old right subtree
void insert_right(int parent, int child)
{
    struct node *p = head->left;
    struct node *q;
    struct node *temp;
    struct node *pred;

    while (p != head)
    {
        if (parent == p->data)
            break;

        if (parent < p->data)
        {
            if (p->lthread == 1)
                break;
            p = p->left;
        }
        else
        {
            if (p->rthread == 1)
                break;
            p = p->right;
        }
    }

    if (p == head || p->data != parent)
    {
        printf("Parent not found\n");
        return;
    }

    q = head->left;

    while (q != head)
    {
        if (q->data == child)
        {
            printf("Duplicate not allowed\n");
            return;
        }

        if (child < q->data)
        {
            if (q->lthread == 1) break;
            q = q->left;
        }
        else
        {
            if (q->rthread == 1) break;
            q = q->right;
        }
    }

    if (child <= parent)
    {
        printf("Child must be greater than parent\n");
        return;
    }

    temp = create(child);

    if (p->rthread == 1)
    {
        temp->right = p->right;
        temp->rthread = 1;

        temp->left = p;
        temp->lthread = 1;

        p->right = temp;
        p->rthread = 0;
    }
    else
    {
        // Old right subtree becomes new child's right subtree
        temp->right = p->right;
        temp->rthread = 0;

        temp->left = p;
        temp->lthread = 1;

        pred = leftMost(temp->right);

        if (pred->lthread == 1 && pred->left == p)
            pred->left = temp;

        p->right = temp;
        p->rthread = 0;
    }

    printf("Right child inserted\n");
}

// Print link information
void printLinks()
{
    struct node *p = leftMost(head->left);

    while (p != head)
    {
        printf("\nNode %d", p->data);

        if (p->lthread)
            printf("\nLeft thread -> %d", p->left->data);
        else
            printf("\nLeft child -> %d", p->left->data);

        if (p->rthread)
            printf("\nRight thread -> %d", p->right->data);
        else
            printf("\nRight child -> %d", p->right->data);

        printf("\n");

        if (p->rthread)
            p = p->right;
        else
            p = leftMost(p->right);
    }
}

int main()
{
    struct node *root = NULL;
    struct node *prev;
    int a[] = {50,30,70,20,40,60,80};
    int i, nullCount = 0, threadCount = 0;

    head = create(-1);
    head->left = head;
    head->right = head;
    head->lthread = 1;
    head->rthread = 1;

    for (i = 0; i < 7; i++)
        root = bstInsert(root, a[i]);

    // Count ordinary NULL links
    // For n nodes, NULL links = n + 1
    nullCount = 7 + 1;

    head->left = root;
    head->lthread = 0;

    prev = head;
    makeThreads(root, &prev);

    prev->right = head;
    prev->rthread = 1;

    printf("NULL links before threading = %d\n", nullCount);
    printf("Threads after threading = %d\n", nullCount);

    inorder();

    printf("\nThread information:\n");
    printLinks();

    insert_right(60, 65);

    printf("\nAfter insertion:\n");
    inorder();

    return 0;
}
