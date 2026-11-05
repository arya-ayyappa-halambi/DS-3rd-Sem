#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* link;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->link = NULL;
    return newNode;
}

Node* insertEnd(Node* start, int value) {
    Node* newNode = createNode(value);
    if (start == NULL) {
        return newNode;
    }
    Node* curr = start;
    while (curr->link != NULL) {
        curr = curr->link;
    }
    curr->link = newNode;
    return start;
}

Node* reverseList(Node* start) {
    Node* prev = NULL;
    Node* curr = start;
    Node* nextNode = NULL;

    while (curr != NULL) {
        nextNode = curr->link;
        curr->link = prev;
        prev = curr;
        curr = nextNode;
    }
    return prev;
}

Node* sortList(Node* start) {
    if (start == NULL || start->link == NULL) {
        return start;
    }

    int swapped;
    Node* ptr1;
    Node* lptr = NULL;

    do {
        swapped = 0;
        ptr1 = start;

        while (ptr1->link != lptr) {
            if (ptr1->data > ptr1->link->data) {
                int temp = ptr1->data;
                ptr1->data = ptr1->link->data;
                ptr1->link->data = temp;
                swapped = 1;
            }
            ptr1 = ptr1->link;
        }
        lptr = ptr1;
    } while (swapped);

    return start;
}

Node* concatenateLists(Node* start1, Node* start2) {
    if (start1 == NULL) return start2;
    if (start2 == NULL) return start1;

    Node* curr = start1;
    while (curr->link != NULL) {
        curr = curr->link;
    }
    curr->link = start2;
    return start1;
}

void display(Node* start) {
    if (start == NULL) {
        printf("List is empty\n");
        return;
    }
    Node* curr = start;
    while (curr != NULL) {
        printf("%d -> ", curr->data);
        curr = curr->link;
    }
    printf("NULL\n");
}

int main() {
    Node* start1 = NULL;
    Node* start2 = NULL;

    start1 = insertEnd(start1, 50);
    start1 = insertEnd(start1, 20);
    start1 = insertEnd(start1, 40);
    start1 = insertEnd(start1, 10);
    start1 = insertEnd(start1, 30);

    printf("Original List 1:   ");
    display(start1);

    start1 = sortList(start1);
    printf("Sorted List 1:     ");
    display(start1);

    start1 = reverseList(start1);
    printf("Reversed List 1:   ");
    display(start1);

    start2 = insertEnd(start2, 100);
    start2 = insertEnd(start2, 200);
    start2 = insertEnd(start2, 300);

    printf("\nList 2:            ");
    display(start2);

    start1 = concatenateLists(start1, start2);
    printf("Concatenated List: ");
    display(start1);

    return 0;
}