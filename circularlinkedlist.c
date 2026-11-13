#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* link;
} Node;

Node* createNode(int val) {
    Node* newnode = (Node*)malloc(sizeof(Node));
    if (!newnode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newnode->data = val;
    newnode->link = newnode;
    return newnode;
}

Node* insertFront(Node* start, int val) {
    Node* newnode = createNode(val);
    if (start == NULL) {
        return newnode;
    }
    Node* curr = start;
    while (curr->link != start) {
        curr = curr->link;
    }
    newnode->link = start;
    curr->link = newnode;
    return newnode;
}

Node* insertEnd(Node* start, int val) {
    Node* newnode = createNode(val);
    if (start == NULL) {
        return newnode;
    }
    Node* curr = start;
    while (curr->link != start) {
        curr = curr->link;
    }
    curr->link = newnode;
    newnode->link = start;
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
    for (int i = 1; i < pos - 1 && curr->link != start; i++) {
        curr = curr->link;
    }
    if (curr->link == start && pos > 2) {
        printf("Position out of range!\n");
        return start;
    }
    Node* newnode = createNode(val);
    newnode->link = curr->link;
    curr->link = newnode;
    return start;
}

Node* insertLeftOfValue(Node* start, int target, int val) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    if (start->data == target) {
        return insertFront(start, val);
    }
    Node* curr = start;
    while (curr->link != start && curr->link->data != target) {
        curr = curr->link;
    }
    if (curr->link == start) {
        printf("Target value %d not found!\n", target);
        return start;
    }
    Node* newnode = createNode(val);
    newnode->link = curr->link;
    curr->link = newnode;
    return start;
}

Node* deleteFront(Node* start) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    if (start->link == start) {
        printf("Deleted: %d\n", start->data);
        free(start);
        return NULL;
    }
    Node* curr = start;
    while (curr->link != start) {
        curr = curr->link;
    }
    Node* temp = start;
    printf("Deleted: %d\n", temp->data);
    start = start->link;
    curr->link = start;
    free(temp);
    return start;
}

Node* deleteEnd(Node* start) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    if (start->link == start) {
        printf("Deleted: %d\n", start->data);
        free(start);
        return NULL;
    }
    Node* curr = start;
    while (curr->link->link != start) {
        curr = curr->link;
    }
    printf("Deleted: %d\n", curr->link->data);
    free(curr->link);
    curr->link = start;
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
    for (int i = 1; i < pos - 1 && curr->link != start; i++) {
        curr = curr->link;
    }
    if (curr->link == start) {
        printf("Position out of range!\n");
        return start;
    }
    Node* target = curr->link;
    printf("Deleted: %d\n", target->data);
    curr->link = target->link;
    free(target);
    return start;
}

Node* deleteByValue(Node* start, int val) {
    if (start == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    if (start->data == val) {
        return deleteFront(start);
    }
    Node* curr = start;
    while (curr->link != start && curr->link->data != val) {
        curr = curr->link;
    }
    if (curr->link == start) {
        printf("Value %d not found!\n", val);
        return start;
    }
    Node* target = curr->link;
    printf("Deleted: %d\n", target->data);
    curr->link = target->link;
    free(target);
    return start;
}

Node* reverseList(Node* start) {
    if (start == NULL || start->link == start) {
        return start;
    }
    Node* prev = NULL;
    Node* curr = start;
    Node* nextNode = NULL;

    do {
        nextNode = curr->link;
        curr->link = prev;
        prev = curr;
        curr = nextNode;
    } while (curr != start);

    start->link = prev;
    return prev;
}

void display(Node* start) {
    if (start == NULL) {
        printf("Circular List is empty\n");
        return;
    }
    Node* curr = start;
    printf("Start -> ");
    do {
        printf("%d -> ", curr->data);
        curr = curr->link;
    } while (curr != start);
    printf("(Back to Start)\n");
}

int main() {
    Node* start = NULL;
    int choice, val, pos, target;

    while (1) {
        printf("\n--- CIRCULAR SINGLY LINKED LIST MENU ---\n");
        printf("1. Insert Front\n");
        printf("2. Insert End\n");
        printf("3. Insert at Position\n");
        printf("4. Insert Left of a Value\n");
        printf("5. Delete Front\n");
        printf("6. Delete End\n");
        printf("7. Delete at Position\n");
        printf("8. Delete by Value\n");
        printf("9. Reverse List\n");
        printf("10. Display\n");
        printf("11. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                start = insertFront(start, val);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                start = insertEnd(start, val);
                break;
            case 3:
                printf("Enter position: ");
                scanf("%d", &pos);
                printf("Enter value: ");
                scanf("%d", &val);
                start = insertAtPosition(start, pos, val);
                break;
            case 4:
                printf("Enter target value: ");
                scanf("%d", &target);
                printf("Enter new value to insert left: ");
                scanf("%d", &val);
                start = insertLeftOfValue(start, target, val);
                break;
            case 5:
                start = deleteFront(start);
                break;
            case 6:
                start = deleteEnd(start);
                break;
            case 7:
                printf("Enter position: ");
                scanf("%d", &pos);
                start = deleteAtPosition(start, pos);
                break;
            case 8:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                start = deleteByValue(start, val);
                break;
            case 9:
                start = reverseList(start);
                printf("Circular List Reversed.\n");
                break;
            case 10:
                display(start);
                break;
            case 11:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}