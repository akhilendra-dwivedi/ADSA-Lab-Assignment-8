#include <stdio.h>
#include <stdlib.h>

void selectionSort(int arr[], int start, int end) {
    for (int i = start; i < end - 1; i++) {
        int min = i;
        for (int j = i + 1; j < end; j++) {
            if (arr[j] < arr[min])
                min = j;
        }
        int temp = arr[i];
        arr[i] = arr[min];
        arr[min] = temp;
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left, n2 = right - mid;
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) R[i] = arr[mid + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void hybridSort(int arr[], int n, int chunkSize) {
    for (int i = 0; i < n; i += chunkSize) {
        int end = (i + chunkSize > n) ? n : i + chunkSize;
        selectionSort(arr, i, end);
    }

    int size = chunkSize;
    while (size < n) {
        for (int left = 0; left < n; left += 2 * size) {
            int mid = left + size;
            int right = (left + 2 * size > n) ? n : left + 2 * size;
            if (mid < right)
                merge(arr, left, mid, right);
        }
        size *= 2;
    }
}

int main() {
    int n, chunkSize;
    printf("Enter array size: ");
    scanf("%d", &n);

    int *arr = (int*)malloc(n * sizeof(int));
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    printf("Enter chunk size: ");
    scanf("%d", &chunkSize);

    hybridSort(arr, n, chunkSize);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    free(arr);
    return 0;
}
