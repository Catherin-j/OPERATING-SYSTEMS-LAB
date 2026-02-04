#include <stdio.h>

int ishit(int page, int memory[], int size) {
    for (int i = 0; i < size; i++) {
        if (memory[i] == page) {
            return 1;
        }
    }
    return 0;
}

void fcfs(int pages[], int n, int frames) {
    int memory[frames], faults = 0, front = 0;

    for (int i = 0; i < frames; i++) memory[i] = -1;

    for (int i = 0; i < n; i++) {
        if (!ishit(pages[i], memory, frames)) {
            memory[front] = pages[i];
            front = (front + 1) % frames;
            faults++;
        }

        printf("pages => %d :", pages[i]);
        for (int j = 0; j < frames; j++) {
            if (memory[j] != -1)
                printf(" %d", memory[j]);
            else
                printf(" -");
        }
        printf("\n");
    }

    int hit = n - faults;
    float hit_ratio = (float)hit / n;

    printf("\nTotal Page Faults (Misses): %d\n", faults);
    printf("HIT RATIO : %d/%d = %.2f\n", hit, n, hit_ratio);
}

int main() {
    int n, frames;

    // Input number of pages
    printf("Enter number of pages: ");
    scanf("%d", &n);

    int pages[n];

    // Input page reference string
    printf("Enter the page reference string (space-separated):\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    // Input number of frames
    printf("Enter number of frames: ");
    scanf("%d", &frames);

    // Call FCFS function
    fcfs(pages, n, frames);

    return 0;
}
