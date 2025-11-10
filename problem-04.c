#include <stdio.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node *next;
};

struct Node* createNode(int val) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->val = val;
    newNode->next = NULL;
    return newNode;
}

void append(struct Node **head, int val) {
    struct Node* newNode = createNode(val);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node* temp = *head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
}

void selectionSort(struct Node **head) {
    struct Node *i, *j, *min, *prev_i = NULL, *prev_j, *prev_min, *temp;
    for (i = *head; i && i->next; i = i->next) {
        min = i;
        prev_min = prev_i;
        prev_j = i;
        for (j = i->next; j; j = j->next) {
            if (j->val < min->val) {
                min = j;
                prev_min = prev_j;
            }
            prev_j = j;
        }
        if (min != i) {
            if (prev_i) prev_i->next = min;
            else *head = min;
            if (prev_min) prev_min->next = i;
            temp = i->next;
            i->next = min->next;
            min->next = temp;
            i = min;
        }
        prev_i = i;
    }
}

void printList(struct Node* head) {
    while (head) {
        printf("%d -> ", head->val);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head = NULL;
    int n, val;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        append(&head, val);
    }
    printf("Original list: ");
    printList(head);
    selectionSort(&head);
    printf("Sorted list: ");
    printList(head);
    return 0;
}
