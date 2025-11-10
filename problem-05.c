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
struct Node* merge(struct Node **h1, struct Node **h2) {
    struct Node *p = *h1, *q = *h2;
    struct Node *head = NULL, *t = NULL;
    if (!p) return q;
    if (!q) return p;
    if (p->val <= q->val) {
        head = p;
        p = p->next;
    } else {
        head = q;
        q = q->next;
    }
    t = head;
    while (p && q) {
        if (p->val <= q->val) {
            t->next = p;
            t = p;
            p = p->next;
        } else {
            t->next = q;
            t = q;
            q = q->next;
        }
    }
    if (p) t->next = p;
    if (q) t->next = q;

    return head;
}
void printList(struct Node* head) {
    while (head) {
        printf("%d -> ", head->val);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* h1 = createNode(-10);
    h1->next = createNode(0);
    h1->next->next = createNode(40);
    struct Node* h2 = createNode(30);
    h2->next = createNode(35);
    h2->next->next = createNode(90);

    printf("List 1: ");
    printList(h1);
    printf("List 2: ");
    printList(h2);

    struct Node* merged = merge(&h1, &h2);

    printf("\nMerged List(Ascending): ");
    printList(merged);

    return 0;
}
