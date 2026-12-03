/*
Problem: Given meeting intervals, find minimum number of rooms required.
Sort by start time and use min-heap on end times.

Input:
- First line: integer n
- Next n lines: start time and end time of each meeting

Output:
- Print the minimum number of rooms required.
*/

#include <stdio.h>
#include <stdlib.h>

struct Meeting {
    int start;
    int end;
};

void swap(struct Meeting *a, struct Meeting *b) {
    struct Meeting temp = *a;
    *a = *b;
    *b = temp;
}

void sortMeetings(struct Meeting meetings[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (meetings[j].start > meetings[j + 1].start) {
                swap(&meetings[j], &meetings[j + 1]);
            }
        }
    }
}

void heapSwap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void push(int heap[], int *size, int value) {
    int i = *size;
    heap[i] = value;
    (*size)++;

    while (i > 0) {
        int parent = (i - 1) / 2;

        if (heap[parent] <= heap[i]) {
            break;
        }

        heapSwap(&heap[parent], &heap[i]);
        i = parent;
    }
}

int pop(int heap[], int *size) {
    int result = heap[0];

    (*size)--;

    if (*size > 0) {
        heap[0] = heap[*size];

        int i = 0;

        while (1) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < *size && heap[left] < heap[smallest]) {
                smallest = left;
            }

            if (right < *size && heap[right] < heap[smallest]) {
                smallest = right;
            }

            if (smallest == i) {
                break;
            }

            heapSwap(&heap[i], &heap[smallest]);
            i = smallest;
        }
    }

    return result;
}

int main() {
    int n;

    scanf("%d", &n);

    struct Meeting meetings[n];
    int heap[n];

    for (int i = 0; i < n; i++) {
        scanf("%d %d", &meetings[i].start, &meetings[i].end);
    }

    sortMeetings(meetings, n);

    int heapSize = 0;
    int maxRooms = 0;

    for (int i = 0; i < n; i++) {
        if (heapSize > 0 && heap[0] <= meetings[i].start) {
            pop(heap, &heapSize);
        }

        push(heap, &heapSize, meetings[i].end);

        if (heapSize > maxRooms) {
            maxRooms = heapSize;
        }
    }

    printf("%d", maxRooms);

    return 0;
}
