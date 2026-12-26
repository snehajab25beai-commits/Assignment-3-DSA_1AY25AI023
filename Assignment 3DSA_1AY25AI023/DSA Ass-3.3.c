#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* createNode(int x) {
    struct Node *newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->data = x;
    newNode->left = newNode->right = NULL;

    return newNode;
}

struct Node* insert(struct Node *root, int x) {
    if (root == NULL)
        return createNode(x);

    if (x < root->data)
        root->left = insert(root->left, x);

    else if (x > root->data)
        root->right = insert(root->right, x);

    else
        printf("Duplicate key not allowed\n");

    return root;
}

struct Node* searchRecursive(struct Node *root, int x) {
    if (root == NULL || root->data == x)
        return root;

    if (x < root->data)
        return searchRecursive(root->left, x);

    return searchRecursive(root->right, x);
}

struct Node* searchIterative(struct Node *root, int x) {
    while (root != NULL) {
        if (root->data == x)
            return root;

        if (x < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return NULL;
}

struct Node* maximum(struct Node *root) {
    while (root->right != NULL)
        root = root->right;

    return root;
}

struct Node* minimum(struct Node *root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

struct Node* deleteNode(struct Node *root, int x) {
    if (root == NULL)
        return NULL;

    if (x < root->data)
        root->left = deleteNode(root->left, x);

    else if (x > root->data)
        root->right = deleteNode(root->right, x);

    else {
        if (root->left == NULL) {
            struct Node *temp = root->right;
            free(root);
            return temp;
        }

        else if (root->right == NULL) {
            struct Node *temp = root->left;
            free(root);
            return temp;
        }

        struct Node *temp = maximum(root->left);

        root->data = temp->data;

        root->left =
            deleteNode(root->left, temp->data);
    }

    return root;
}

void inorder(struct Node *root) {
    if (root) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int count(struct Node *root) {
    if (!root)
        return 0;

    return 1 + count(root->left) + count(root->right);
}

int height(struct Node *root) {
    if (!root)
        return 0;

    int l = height(root->left);
    int r = height(root->right);

    return 1 + (l > r ? l : r);
}

int main() {
    struct Node *root = NULL;
    int choice, x;

    while (1) {
        printf("\n\n1.Insert");
        printf("\n2.Recursive Search");
        printf("\n3.Iterative Search");
        printf("\n4.Delete");
        printf("\n5.Inorder");
        printf("\n6.Minimum");
        printf("\n7.Maximum");
        printf("\n8.Height");
        printf("\n9.Node Count");
        printf("\n10.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("Enter value: ");
            scanf("%d", &x);
            root = insert(root, x);
            break;

        case 2:
            printf("Enter value: ");
            scanf("%d", &x);

            if (searchRecursive(root, x))
                printf("Element Found");
            else
                printf("Element Not Found");
            break;

        case 3:
            printf("Enter value: ");
            scanf("%d", &x);

            if (searchIterative(root, x))
                printf("Element Found");
            else
                printf("Element Not Found");
            break;

        case 4:
            printf("Enter value: ");
            scanf("%d", &x);
            root = deleteNode(root, x);
            printf("Node Deleted if present");
            break;

        case 5:
            printf("Inorder: ");
            inorder(root);
            break;

        case 6:
            if (root)
                printf("Minimum = %d",
                       minimum(root)->data);
            else
                printf("Tree is empty");
            break;

        case 7:
            if (root)
                printf("Maximum = %d",
                       maximum(root)->data);
            else
                printf("Tree is empty");
            break;

        case 8:
            printf("Height = %d", height(root));
            break;

        case 9:
            printf("Node Count = %d", count(root));
            break;

        case 10:
            exit(0);

        default:
            printf("Invalid Choice");
        }
    }

    return 0;
}
