#include <stdio.h>
#include <stdlib.h>

// -------------------------
// Node Structure
// -------------------------
struct Node {
    char data;
    struct Node* left;
    struct Node* right;
};

// Function to create a new node
struct Node* newNode(char data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// -------------------------
// Traversal Functions
// -------------------------

// Inorder Traversal (Left -> Root -> Right)
void inorder(struct Node* root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%c ", root->data);
    inorder(root->right);
}

// Preorder Traversal (Root -> Left -> Right)
void preorder(struct Node* root) {
    if (root == NULL)
        return;
    printf("%c ", root->data);
    preorder(root->left);
    preorder(root->right);
}

// Postorder Traversal (Left -> Right -> Root)
void postorder(struct Node* root) {
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%c ", root->data);
}

// -------------------------
// Level Order Traversal (using Queue)
// -------------------------

// Simple Queue for Nodes
struct Queue {
    int front, rear;
    struct Node* arr[100];
};

void enqueue(struct Queue* q, struct Node* node) {
    q->arr[q->rear++] = node;
}

struct Node* dequeue(struct Queue* q) {
    return q->arr[q->front++];
}

int isEmpty(struct Queue* q) {
    return q->front == q->rear;
}

void levelOrder(struct Node* root) {
    if (root == NULL)
        return;

    struct Queue q = {0, 0};

    enqueue(&q, root);

    while (!isEmpty(&q)) {
        struct Node* node = dequeue(&q);
        printf("%c ", node->data);

        if (node->left)
            enqueue(&q, node->left);
        if (node->right)
            enqueue(&q, node->right);
    }
}

// -------------------------
// Main Function
// -------------------------
int main() {
    // Construct the example tree:
    //         A
    //        / \
    //       B   C
    //      / \   \
    //     D   E   F

    struct Node* root = newNode('A');
    root->left = newNode('B');
    root->right = newNode('C');
    root->left->left = newNode('D');
    root->left->right = newNode('E');
    root->right->right = newNode('F');

    printf("Inorder Traversal: ");
    inorder(root);
    printf("\n");

    printf("Preorder Traversal: ");
    preorder(root);
    printf("\n");

    printf("Postorder Traversal: ");
    postorder(root);
    printf("\n");

    printf("Level Order Traversal: ");
    levelOrder(root);
    printf("\n");

    return 0;
}
