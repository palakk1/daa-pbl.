// ============================================================
// ALGORITHM 1: PRIORITY QUEUE (MAX-HEAP)
// ============================================================
// WHAT IT DOES:
//   Always gives you the MOST CRITICAL victim first.
//   Severity 10 = most critical, Severity 1 = minor
//
// WHY WE USE IT:
//   During a disaster, victim with severity=10 must be
//   rescued before severity=3.
//
// TIME COMPLEXITY:
//   Insert  -> O(log n)
//   GetMax  -> O(1)
//   Remove  -> O(log n)
// ============================================================

#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100

// ── Victim structure ─────────────────────────────────────────
typedef struct {
    int  id;
    char name[50];
    int  severity;   // 1 to 10 (10 = most critical)
} Victim;

// ── Heap (Priority Queue) ────────────────────────────────────
typedef struct {
    Victim heap[MAX_SIZE];
    int    size;
} PriorityQueue;

// ── Initialize empty queue ───────────────────────────────────
void initQueue(PriorityQueue *pq) {
    pq->size = 0;
}

// ── Helper: get parent/child index ───────────────────────────
int parent(int i) { return (i - 1) / 2; }
int left(int i)   { return 2 * i + 1; }
int right(int i)  { return 2 * i + 2; }

// ── Helper: swap two victims ─────────────────────────────────
void swap(Victim *a, Victim *b) {
    Victim temp = *a;
    *a = *b;
    *b = temp;
}

// ── Bubble UP after insert ───────────────────────────────────
void bubbleUp(PriorityQueue *pq, int i) {
    while (i > 0) {
        int p = parent(i);
        if (pq->heap[p].severity < pq->heap[i].severity) {
            swap(&pq->heap[p], &pq->heap[i]);
            i = p;
        } else {
            break;
        }
    }
}

// ── Bubble DOWN after remove ─────────────────────────────────
void bubbleDown(PriorityQueue *pq, int i) {
    int size = pq->size;
    while (1) {
        int largest = i;
        int l = left(i);
        int r = right(i);

        if (l < size && pq->heap[l].severity > pq->heap[largest].severity)
            largest = l;
        if (r < size && pq->heap[r].severity > pq->heap[largest].severity)
            largest = r;

        if (largest != i) {
            swap(&pq->heap[i], &pq->heap[largest]);
            i = largest;
        } else {
            break;
        }
    }
}

// ── INSERT a victim ──────────────────────────────────────────
void insert(PriorityQueue *pq, Victim v) {
    if (pq->size >= MAX_SIZE) {
        printf("Queue is full!\n");
        return;
    }
    pq->heap[pq->size] = v;
    bubbleUp(pq, pq->size);
    pq->size++;
}

// ── EXTRACT the most critical victim ────────────────────────
Victim extractMax(PriorityQueue *pq) {
    Victim max = pq->heap[0];
    pq->size--;
    pq->heap[0] = pq->heap[pq->size];
    bubbleDown(pq, 0);
    return max;
}

// ── Check if empty ───────────────────────────────────────────
int isEmpty(PriorityQueue *pq) {
    return pq->size == 0;
}

// ============================================================
// MAIN - TEST
// Compile: gcc 1_priorityQueue.c -o pq
// Run:     ./pq
// ============================================================
int main() {
    printf("=== PRIORITY QUEUE TEST ===\n\n");

    PriorityQueue pq;
    initQueue(&pq);

    // Add victims with different severities
    Victim victims[] = {
        {1, "Ravi",   3},
        {2, "Priya",  9},
        {3, "Arjun",  7},
        {4, "Sneha",  10},   // Most critical
        {5, "Mohan",  5}
    };

    int n = 5;
    for (int i = 0; i < n; i++) {
        insert(&pq, victims[i]);
        printf("Added: %s (Severity: %d)\n", victims[i].name, victims[i].severity);
    }

    printf("\nRescuing in priority order:\n\n");
    int order = 1;
    while (!isEmpty(&pq)) {
        Victim v = extractMax(&pq);
        printf("%d. Rescue: %-10s | Severity: %d\n", order++, v.name, v.severity);
    }

    printf("\n✓ Most critical victim rescued first every time.\n");
    return 0;
}
