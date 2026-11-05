#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* link;
} Node;

Node* enqueue(Node** start, Node* rear, int val) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return rear;
    }
    newNode->data = val;
    newNode->link = NULL;

    if (*start == NULL) {
        *start = newNode;
        return newNode;
    }

    rear->link = newNode;
    return newNode;
}

Node* dequeue(Node* start, Node** rear, int* dequeuedVal) {
    if (start == NULL) {
        printf("[Queue] Underflow: Queue is empty!\n");
        return NULL;
    }

    Node* temp = start;
    *dequeuedVal = temp->data;
    start = start->link;

    if (start == NULL) {
        *rear = NULL;
    }

    free(temp);
    return start;
}

int peek(Node* start) {
    if (start == NULL) {
        printf("[Queue] Queue is empty!\n");
        return -1;
    }
    return start->data;
}

void display(Node* start) {
    if (start == NULL) {
        printf("Queue is empty\n");
        return;
    }
    Node* curr = start;
    printf("Front (Start) -> ");
    while (curr != NULL) {
        printf("%d -> ", curr->data);
        curr = curr->link;
    }
    printf("NULL (Rear)\n");
}

int main() {
    Node* start = NULL;
    Node* rear = NULL;
    int choice, val, dequeuedVal;

    while (1) {
        printf("\n--- QUEUE MENU ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to enqueue: ");
                scanf("%d", &val);
                rear = enqueue(&start, rear, val);
                printf("[Queue] Enqueued: %d\n", val);
                break;

            case 2:
                if (start != NULL) {
                    start = dequeue(start, &rear, &dequeuedVal);
                    printf("[Queue] Dequeued: %d\n", dequeuedVal);
                } else {
                    printf("[Queue] Underflow: Queue is empty!\n");
                }
                break;

            case 3:
                val = peek(start);
                if (val != -1) {
                    printf("[Queue] Front element: %d\n", val);
                }
                break;

            case 4:
                display(start);
                break;

            case 5:
                while (start != NULL) {
                    start = dequeue(start, &rear, &dequeuedVal);
                }
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}