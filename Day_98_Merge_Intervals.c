/*
Problem: Given intervals, merge all overlapping ones.
Sort first, then compare with previous.

Input:
- First line: integer n
- Next n lines: start and end of each interval

Output:
- Print the merged non-overlapping intervals.
*/

#include <stdio.h>
#include <stdlib.h>

struct Interval {
    int start;
    int end;
};

int compare(const void *a, const void *b) {
    struct Interval *x = (struct Interval *)a;
    struct Interval *y = (struct Interval *)b;

    if (x->start != y->start) {
        return x->start - y->start;
    }

    return x->end - y->end;
}

int main() {
    int n;

    scanf("%d", &n);

    struct Interval intervals[n];

    for (int i = 0; i < n; i++) {
        scanf("%d %d", &intervals[i].start, &intervals[i].end);
    }

    qsort(intervals, n, sizeof(struct Interval), compare);

    int currentStart = intervals[0].start;
    int currentEnd = intervals[0].end;

    for (int i = 1; i < n; i++) {
        if (intervals[i].start <= currentEnd) {
            if (intervals[i].end > currentEnd) {
                currentEnd = intervals[i].end;
            }
        } else {
            printf("%d %d\n", currentStart, currentEnd);

            currentStart = intervals[i].start;
            currentEnd = intervals[i].end;
        }
    }

    printf("%d %d", currentStart, currentEnd);

    return 0;
}
