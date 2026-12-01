/*
Problem: Given n real numbers in [0,1), sort using bucket sort algorithm.
Distribute into buckets, sort each, concatenate.

Input:
- First line: integer n
- Second line: n real numbers in the range [0,1)

Output:
- Print the sorted array.

Example:
Input:
5
0.42 0.32 0.23 0.52 0.25

Output:
0.23 0.25 0.32 0.42 0.52
*/

#include <stdio.h>
#include <stdlib.h>

struct Bucket {
    double *values;
    int size;
    int capacity;
};

void insertBucket(struct Bucket *bucket, double value) {
    if (bucket->size == bucket->capacity) {
        bucket->capacity *= 2;
        bucket->values = realloc(
            bucket->values,
            bucket->capacity * sizeof(double)
        );
    }

    bucket->values[bucket->size] = value;
    bucket->size++;
}

void insertionSort(struct Bucket *bucket) {
    for (int i = 1; i < bucket->size; i++) {
        double key = bucket->values[i];
        int j = i - 1;

        while (j >= 0 && bucket->values[j] > key) {
            bucket->values[j + 1] = bucket->values[j];
            j--;
        }

        bucket->values[j + 1] = key;
    }
}

int main() {
    int n;

    scanf("%d", &n);

    struct Bucket buckets[n];

    for (int i = 0; i < n; i++) {
        buckets[i].size = 0;
        buckets[i].capacity = 2;
        buckets[i].values = malloc(2 * sizeof(double));
    }

    for (int i = 0; i < n; i++) {
        double value;

        scanf("%lf", &value);

        int index = (int)(value * n);

        if (index >= n) {
            index = n - 1;
        }

        insertBucket(&buckets[index], value);
    }

    for (int i = 0; i < n; i++) {
        insertionSort(&buckets[i]);
    }

    int first = 1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            if (!first) {
                printf(" ");
            }

            printf("%.2f", buckets[i].values[j]);
            first = 0;
        }
    }

    for (int i = 0; i < n; i++) {
        free(buckets[i].values);
    }

    return 0;
}
