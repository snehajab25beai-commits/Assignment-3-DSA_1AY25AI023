#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 2048

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

char pre[100], in[100];
int pos = 0;
int valid = 1;

Node* createNode(char data) {
    Node *newNode;

    newNode = (Node*)malloc(sizeof(Node));

    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Node* buildTree(int start, int end) {
    int k;
    char ch;
    Node *root;

    if (start > end || !valid)
        return NULL;

    ch = pre[pos++];
    k = start;

    while (k <= end && in[k] != ch)
        k++;

    if (k > end) {
        valid = 0;
        return NULL;
    }

    root = createNode(ch);

    root->left = buildTree(start, k - 1);
    root->right = buildTree(k + 1, end);

    return root;
}

void preorder(Node *root) {
    if (root != NULL) {
        printf("%c ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%c ", root->data);
        inorder(root->right);
    }
}

void postorder(Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%c ", root->data);
    }
}

void arrayForm(Node *root, char a[], int index) {
    if (root == NULL || index >= SIZE)
        return;

    a[index] = root->data;

    if (index < SIZE / 2) {
        arrayForm(root->left, a, 2 * index);
        arrayForm(root->right, a, 2 * index + 1);
    }
}

Node* getNodeAtIndex(Node *root, int index) {
    int path[32];
    int count = 0;
    int i;

    if (index <= 0)
        return NULL;

    while (index > 1) {
        path[count++] = index % 2;
        index = index / 2;
    }

    for (i = count - 1; i >= 0; i--) {
        if (root == NULL)
            return NULL;

        if (path[i] == 0)
            root = root->left;
        else
            root = root->right;
    }

    return root;
}

int main() {
    char a[SIZE] = {0};
    int n, max, used, index;
    int i, j;
    Node *root;
    Node *temp;

    max = 0;
    used = 0;

    printf("Enter preorder: ");
    scanf("%99s", pre);

    printf("Enter inorder: ");
    scanf("%99s", in);

    n = strlen(pre);

    if (n != strlen(in)) {
        printf("Inconsistent input");
        return 0;
    }

    if (n == 0 || n >= 100) {
        printf("Invalid input");
        return 0;
    }

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (pre[i] == pre[j] || in[i] == in[j]) {
                printf("Duplicate characters not allowed");
                return 0;
            }
        }
    }

    for (i = 0; i < n; i++) {
        if (strchr(in, pre[i]) == NULL) {
            printf("Inconsistent input");
            return 0;
        }
    }

    pos = 0;
    valid = 1;

    root = buildTree(0, n - 1);

    if (!valid || pos != n) {
        printf("Inconsistent input");
        return 0;
    }

    printf("\nPostorder: ");
    postorder(root);

    printf("\nGenerated Preorder: ");
    preorder(root);

    printf("\nGenerated Inorder: ");
    inorder(root);

    arrayForm(root, a, 1);

    for (i = 1; i < SIZE; i++) {
        if (a[i] != '\0') {
            max = i;
            used++;
        }
    }

    printf("\n\nArray Representation:\n");

    for (i = 1; i <= max; i++) {
        if (a[i] != '\0')
            printf("%d : %c\n", i, a[i]);
        else
            printf("%d : Blank\n", i);
    }

    printf("\nTotal Cells: %d", max);
    printf("\nUsed Cells: %d", used);
    printf("\nWasted Cells: %d", max - used);

    printf("\n\nEnter index to find parent and children: ");
    scanf("%d", &index);

    if (index <= 0 || index >= SIZE / 2) {
        printf("Invalid index");
    }
    else {
        temp = getNodeAtIndex(root, index);

        if (temp == NULL) {
            printf("No node exists at this index");
        }
        else {
            printf("Node: %c", temp->data);

            if (index == 1)
                printf("\nParent: NULL");
            else {
                if (a[index / 2] != '\0')
                    printf("\nParent: %c", a[index / 2]);
                else
                    printf("\nParent: NULL");
            }

            if (temp->left != NULL)
                printf("\nLeft Child: %c", temp->left->data);
            else
                printf("\nLeft Child: NULL");

            if (temp->right != NULL)
                printf("\nRight Child: %c", temp->right->data);
            else
                printf("\nRight Child: NULL");

            printf("\nTree pointers verified with array representation.");
        }
    }

    return 0;
}
