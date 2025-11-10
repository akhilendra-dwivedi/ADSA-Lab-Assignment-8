#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct StackFrame {
    int left, mid, right;
    int stage; 
};

struct Stack {
    struct StackFrame arr[MAX];
    int top;
};

void push(struct Stack *s, struct StackFrame frame) {
    s->arr[++s->top] = frame;
}

struct StackFrame pop(struct Stack *s) {
    return s->arr[s->top--];
}

int isEmpty(struct Stack *s) {
    return s->top == -1;
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1, n2 = right - mid;
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L);
    free(R);
}

void iterativeMergeSort(int arr[], int n) {
    struct Stack stack;
    stack.top = -1;
    int curr_size, left_start;
    for (curr_size = 1; curr_size < n; curr_size *= 2) {
        for (left_start = 0; left_start < n - 1; left_start += 2 * curr_size) {
            int mid = left_start + curr_size - 1;
            int right_end = (left_start + 2 * curr_size - 1 < n - 1) ? 
                             (left_start + 2 * curr_size - 1) : (n - 1);
            struct StackFrame frame = {left_start, mid, right_end, 0};
            push(&stack, frame);
        }
        while (!isEmpty(&stack)) {
            struct StackFrame f = pop(&stack);
            if (f.mid < f.right)
                merge(arr, f.left, f.mid, f.right);
        }
    }
}

int main() {
    int n;
    printf("Enter array size: ");
    scanf("%d", &n);
    int *arr = (int*)malloc(n * sizeof(int));
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
    iterativeMergeSort(arr, n);
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    free(arr);
    return 0;
}
