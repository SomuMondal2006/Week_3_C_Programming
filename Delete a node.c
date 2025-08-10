//Delete a node
//https://www.geeksforgeeks.org/problems/delete-a-node-in-single-linked-list/1



#include <stdio.h>
#include <stdlib.h> 

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

struct Node* deleteNode(struct Node* head, int x) {
    if (head == NULL) return NULL;

    if (x == 1) {
        struct Node* temp = head;
        head = head->next;
        free(temp);
        return head;
    }

    struct Node* temp = head;
    int i;

    for (i = 1; i < x - 1 && temp != NULL && temp->next != NULL; i++) {
        temp = temp->next;
    }

    if (temp != NULL && temp->next != NULL) {
        struct Node* nodeToDelete = temp->next;
        temp->next = nodeToDelete->next;
        free(nodeToDelete);
    }

    return head;
}

void printList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL) printf(" -> ");
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int n, x, value, i;
    struct Node* head = NULL;
    struct Node* tail = NULL;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if (n < 2) {
        printf("List size must be at least 2.\n");
        return 1;
    }

    printf("Enter %d node values: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &value);
        struct Node* newNode = createNode(value);
        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    printf("Enter position x to delete (1-based index): ");
    scanf("%d", &x);

    if (x < 1 || x > n) {
        printf("Invalid position.\n");
        return 1;
    }

    head = deleteNode(head, x);

    printf("Modified Linked List: ");
    printList(head);

    return 0;
}

