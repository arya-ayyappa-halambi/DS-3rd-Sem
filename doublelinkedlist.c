#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int val) {
    Node* newnode = (Node*)malloc(sizeof(Node));
    if (!newnode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newnode->data = val;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

Node* createList(Node* start, int n) {
    int val;
    Node* curr = start;
    if (curr != NULL) {
        while (curr->right != NULL) {
            curr = curr->right;
        }
    }
    for (int i = 0; i < n; i++) {
        printf("Enter value for node %d: ", i + 1);
        scanf("%d", &val);
        Node* newnode = createNode(val);
        if (start == NULL) {
            start = curr = newnode;
        } else {
            curr->right = newnode;
            newnode->left = curr;
            curr = newnode;
        }
    }
    return start;
}

Node* insertFront(Node* start, int val) {
    Node* newnode = createNode(val);
    if (start == NULL) {
        return newnode;
    }
    newnode->right = start;
    start->left = newnode;
    return newnode;
}

Node* insertEnd(Node* start, int val) {
    Node* newnode = createNode(val);
    if (start == NULL) {
        return newnode;
    }
    Node* curr = start;
    while (curr->right != NULL) {
        curr = curr->right;
    }
    curr->right = newnode;
    newnode->left = curr;
    return start;
}

Node* insertAtPosition(Node* start, int pos, int val) {
    if (pos < 1) {
        printf("Invalid position!\n");
        return start;
    }
    if (pos == 1) {
        return insertFront(start, val);
    }
    if (start == NULL) {
        printf("Position out of range!\n");
        return NULL;
    }
    Node* curr = start;
    for (int i = 1; i < pos - 1 && curr != NULL; i++) {
        curr = curr->right;
    }
    if (curr == NULL) {
        printf("Position out of range!\n");
        return start;
    }
    Node* newnode = createNode(val);
    newnode->right = curr->right;
    newnode->left = curr;
    if (curr->right != NULL) {
        curr->right->left = newnode;
    }
    curr->right = newnode;
    return start;
}

Node* insertLeftOfValue(Node* start, int target, int val) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    Node* curr = start;
    while (curr != NULL && curr->data != target) {
        curr = curr->right;
    }
    if (curr == NULL) {
        printf("Target node %d not found!\n", target);
        return start;
    }
    if (curr == start) {
        return insertFront(start, val);
    }
    Node* newnode = createNode(val);
    newnode->right = curr;
    newnode->left = curr->left;
    curr->left->right = newnode;
    curr->left = newnode;
    return start;
}

Node* deleteFront(Node* start) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    Node* temp = start;
    printf("Deleted: %d\n", temp->data);
    start = start->right;
    if (start != NULL) {
        start->left = NULL;
    }
    free(temp);
    return start;
}

Node* deleteEnd(Node* start) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    if (start->right == NULL) {
        printf("Deleted: %d\n", start->data);
        free(start);
        return NULL;
    }
    Node* curr = start;
    while (curr->right != NULL) {
        curr = curr->right;
    }
    printf("Deleted: %d\n", curr->data);
    curr->left->right = NULL;
    free(curr);
    return start;
}

Node* deleteAtPosition(Node* start, int pos) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    if (pos < 1) {
        printf("Invalid position!\n");
        return start;
    }
    if (pos == 1) {
        return deleteFront(start);
    }
    Node* curr = start;
    for (int i = 1; i < pos && curr != NULL; i++) {
        curr = curr->right;
    }
    if (curr == NULL) {
        printf("Position out of range!\n");
        return start;
    }
    printf("Deleted: %d\n", curr->data);
    if (curr->right != NULL) {
        curr->right->left = curr->left;
    }
    if (curr->left != NULL) {
        curr->left->right = curr->right;
    }
    free(curr);
    return start;
}

Node* deleteByValue(Node* start, int val) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    Node* curr = start;
    while (curr != NULL && curr->data != val) {
        curr = curr->right;
    }
    if (curr == NULL) {
        printf("Value %d not found!\n", val);
        return start;
    }
    if (curr == start) {
        return deleteFront(start);
    }
    printf("Deleted: %d\n", curr->data);
    if (curr->right != NULL) {
        curr->right->left = curr->left;
    }
    if (curr->left != NULL) {
        curr->left->right = curr->right;
    }
    free(curr);
    return start;
}

Node* reverseList(Node* start) {
    if (start == NULL || start->right == NULL) {
        return start;
    }
    Node* curr = start;
    Node* temp = NULL;

    while (curr != NULL) {
        temp = curr->left;
        curr->left = curr->right;
        curr->right = temp;
        curr = curr->left;
    }

    if (temp != NULL) {
        start = temp->left;
    }
    return start;
}

void display(Node* start) {
    if (start == NULL) {
        printf("Doubly Linked List is empty\n");
        return;
    }
    Node* curr = start;
    printf("NULL <-> ");
    while (curr != NULL) {
        printf("%d <-> ", curr->data);
        curr = curr->right;
    }
    printf("NULL\n");
}

int main() {
    Node* start = NULL;
    int choice, n, val, pos, target;

    while (1) {
        printf("\n--- DOUBLY LINKED LIST MENU ---\n");
        printf("1. Create List\n");
        printf("2. Insert Front\n");
        printf("3. Insert End\n");
        printf("4. Insert at Position\n");
        printf("5. Insert Left of a Value\n");
        printf("6. Delete Front\n");
        printf("7. Delete End\n");
        printf("8. Delete at Position\n");
        printf("9. Delete by Value\n");
        printf("10. Reverse List\n");
        printf("11. Display\n");
        printf("12. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of nodes: ");
                scanf("%d", &n);
                start = createList(start, n);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                start = insertFront(start, val);
                break;
            case 3:
                printf("Enter value: ");
                scanf("%d", &val);
                start = insertEnd(start, val);
                break;
            case 4:
                printf("Enter position: ");
                scanf("%d", &pos);
                printf("Enter value: ");
                scanf("%d", &val);
                start = insertAtPosition(start, pos, val);
                break;
            case 5:
                printf("Enter target value: ");
                scanf("%d", &target);
                printf("Enter new value to insert left: ");
                scanf("%d", &val);
                start = insertLeftOfValue(start, target, val);
                break;
            case 6:
                start = deleteFront(start);
                break;
            case 7:
                start = deleteEnd(start);
                break;
            case 8:
                printf("Enter position: ");
                scanf("%d", &pos);
                start = deleteAtPosition(start, pos);
                break;
            case 9:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                start = deleteByValue(start, val);
                break;
            case 10:
                start = reverseList(start);
                printf("Doubly Linked List Reversed.\n");
                break;
            case 11:
                display(start);
                break;
            case 12:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}