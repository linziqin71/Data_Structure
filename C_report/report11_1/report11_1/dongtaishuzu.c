#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

int* create_scores(int capacity) {
    if (capacity <= 0 || (size_t)capacity > SIZE_MAX / sizeof(int)) return NULL;
    return malloc((size_t)capacity * sizeof(int));
}

int main(void) {
    int capacity = 3, count = 0, value, ch;
    int* scores = create_scores(capacity);
    if (scores == NULL) { puts("Initial allocation failed."); return 1; }
    printf("array address=%p; pointer variable address=%p\n", (void*)scores, (void*)&scores);
    printf("Initial count=%d capacity=%d\n", count, capacity);
    while (1) {
        printf("Score (0-100, -1 to end): ");
        int result = scanf("%d", &value);
        if (result == EOF) break;
        if (result != 1) {
            puts("Invalid integer; try again.");
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            if (ch == EOF) break;
            continue;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        if (value == -1) break;
        if (value < 0 || value > 100) { puts("Out of range; try again."); continue; }
        if (count == capacity) {
            if (capacity > INT_MAX / 2 || (size_t)(capacity * 2) > SIZE_MAX / sizeof(int)) {
                puts("Capacity overflow; stopping safely."); break;
            }
            int new_capacity = capacity * 2;
            printf("Before grow: count=%d capacity=%d address=%p\n", count, capacity, (void*)scores);
            int* tmp = realloc(scores, (size_t)new_capacity * sizeof * scores);
            if (tmp == NULL) { puts("Growth failed; original data preserved."); break; }
            scores = tmp;
            capacity = new_capacity;
            printf("After grow:  count=%d capacity=%d address=%p\n", count, capacity, (void*)scores);
        }
        scores[count++] = value;
    }
    printf("Final count=%d capacity=%d\n", count, capacity);
    if (count == 0) puts("No valid scores; average/max omitted.");
    else {
        long long sum = 0;
        int maximum = scores[0];
        printf("Scores:");
        for (int i = 0; i < count; i++) {
            printf(" %d", scores[i]);
            sum += scores[i];
            if (scores[i] > maximum) maximum = scores[i];
        }
        printf("\nAverage=%.2f Maximum=%d\n", (double)sum / count, maximum);
    }
    free(scores);
    scores = NULL;
    puts("Memory freed; pointer set to NULL.");
    return 0;
}