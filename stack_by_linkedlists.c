#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* link;
} Node;

Node* push(Node* start, int val) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Heap Overflow! Cannot push %d\n", val);
        return start;
    }
    newNode->data = val;
    newNode->link = start;
    printf("[Stack] Pushed: %d\n", val);
    return newNode;
}

Node* pop(Node* start, int* poppedVal) {
    if (start == NULL) {
        printf("[Stack] Underflow: Stack is empty!\n");
        return NULL;
    }
    Node* temp = start;
    *poppedVal = temp->data;
    start = start->link;
    free(temp);
    return start;
}

int peek(Node* start) {
    if (start == NULL) {
        printf("[Stack] Stack is empty!\n");
        return -1;
    }
    return start->data;
}

void display(Node* start) {
    if (start == NULL) {
        printf("[Stack] Empty\n");
        return;
    }
    printf("[Stack] Top -> ");
    Node* curr = start;
    while (curr != NULL) {
        printf("%d -> ", curr->data);
        curr = curr->link;
    }
    printf("NULL\n");
}

int main() {
    Node* start = NULL;
    int choice, val, poppedVal;

    while (1) {
        printf("\n--- STACK MENU ---\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &val);
                start = push(start, val);
                break;

            case 2:
                if (start != NULL) {
                    start = pop(start, &poppedVal);
                    printf("[Stack] Popped: %d\n", poppedVal);
                } else {
                    printf("[Stack] Underflow: Stack is empty!\n");
                }
                break;

            case 3:
                val = peek(start);
                if (val != -1) {
                    printf("[Stack] Top element: %d\n", val);
                }
                break;

            case 4:
                display(start);
                break;

            case 5:
                while (start != NULL) {
                    start = pop(start, &poppedVal);
                }
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}