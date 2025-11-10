#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Queue {
    int arr[MAX];
    int front, rear;
};

void initQueue(struct Queue *q) {
    q->front = q->rear = -1;
}

int isEmpty(struct Queue *q) {
    return (q->front == -1);
}

int isFull(struct Queue *q) {
    return (q->rear == MAX - 1);
}

void enqueue(struct Queue *q, int val) {
    if (isFull(q)) {
        printf("Queue overflow!\n");
        return;
    }
    if (isEmpty(q))
        q->front = 0;
    q->rear++;
    q->arr[q->rear] = val;
}

int dequeue(struct Queue *q) {
    if (isEmpty(q)) {
        printf("Queue underflow!\n");
        return -1;
    }
    int val = q->arr[q->front];
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front++;
    return val;
}

int peek(struct Queue *q) {
    if (isEmpty(q)) return -1;
    return q->arr[q->front];
}

struct Queue mergeQueues(struct Queue *q1, struct Queue *q2) {
    struct Queue merged;
    initQueue(&merged);

    while (!isEmpty(q1) && !isEmpty(q2)) {
        if (peek(q1) <= peek(q2))
            enqueue(&merged, dequeue(q1));
        else
            enqueue(&merged, dequeue(q2));
    }

    while (!isEmpty(q1))
        enqueue(&merged, dequeue(q1));

    while (!isEmpty(q2))
        enqueue(&merged, dequeue(q2));

    return merged;
}

void printQueue(struct Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }
    for (int i = q->front; i <= q->rear; i++)
        printf("%d ", q->arr[i]);
    printf("\n");
}

int main() {
    struct Queue q1, q2, merged;
    initQueue(&q1);
    initQueue(&q2);

    int n1, n2, val;

    printf("Enter number of elements in Queue 1: ");
    scanf("%d", &n1);
    printf("Enter sorted elements for Queue 1: ");
    for (int i = 0; i < n1; i++) {
        scanf("%d", &val);
        enqueue(&q1, val);
    }

    printf("Enter number of elements in Queue 2: ");
    scanf("%d", &n2);
    printf("Enter sorted elements for Queue 2: ");
    for (int i = 0; i < n2; i++) {
        scanf("%d", &val);
        enqueue(&q2, val);
    }

    printf("\nQueue 1: ");
    printQueue(&q1);
    printf("Queue 2: ");
    printQueue(&q2);

    merged = mergeQueues(&q1, &q2);

    printf("\nMerged Queue: ");
    printQueue(&merged);

    return 0;
}
