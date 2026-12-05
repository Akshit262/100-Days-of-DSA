/*
Problem: Given a target distance and cars' positions & speeds, compute the number
of car fleets reaching the destination.
Sort cars by position in descending order and calculate time to reach target.

Input:
- First line: target and n
- Second line: n space-separated positions
- Third line: n space-separated speeds

Output:
- Print the number of car fleets.
*/

#include <stdio.h>
#include <stdlib.h>

struct Car {
    int position;
    int speed;
};

int compare(const void *a, const void *b) {
    struct Car *car1 = (struct Car *)a;
    struct Car *car2 = (struct Car *)b;

    return car2->position - car1->position;
}

int main() {
    int target, n;

    scanf("%d %d", &target, &n);

    struct Car cars[n];

    for (int i = 0; i < n; i++) {
        scanf("%d", &cars[i].position);
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &cars[i].speed);
    }

    qsort(cars, n, sizeof(struct Car), compare);

    double lastTime = -1.0;
    int fleets = 0;

    for (int i = 0; i < n; i++) {
        double time = (double)(target - cars[i].position) / cars[i].speed;

        if (time > lastTime) {
            fleets++;
            lastTime = time;
        }
    }

    printf("%d", fleets);

    return 0;
}
