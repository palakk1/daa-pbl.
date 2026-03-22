// ============================================================
// ALGORITHM 6: FLOYD-WARSHALL
// ============================================================
// WHAT IT DOES:
//   Finds shortest paths between EVERY pair of nodes.
//   Not just from one source -- from ALL nodes to ALL nodes.
//
// WHY WE USE IT:
//   Precompute a full distance table between ALL hospitals.
//   After this runs once, any "hospital A to hospital B"
//   query is answered instantly in O(1).
//
// HOW IT WORKS:
//   For every pair (i, j), check:
//   "Is going through node k shorter than going directly?"
//   Try every possible middle node k.
//
// TIME COMPLEXITY: O(V^3) -- run once at startup
// ============================================================

#include <stdio.h>
#include <string.h>

#define MAX_NODES 10
#define MAX_NAME  30
#define INF       99999

int  dist[MAX_NODES][MAX_NODES];  // Shortest distance matrix
int  next[MAX_NODES][MAX_NODES];  // Next node in path (for reconstruction)
char names[MAX_NODES][MAX_NAME];
int  totalNodes = 0;

// ── Add location ──────────────────────────────────────────────
int addNode(char *name) {
    strcpy(names[totalNodes], name);
    return totalNodes++;
}

// ── Add a directed road ───────────────────────────────────────
void addEdge(int u, int v, int weight) {
    dist[u][v] = weight;
    next[u][v] = v;
}

// ── Add bidirectional road ────────────────────────────────────
void addBiEdge(int u, int v, int weight) {
    addEdge(u, v, weight);
    addEdge(v, u, weight);
}

// ── Initialize distance matrix ───────────────────────────────
void initMatrix() {
    for (int i = 0; i < MAX_NODES; i++) {
        for (int j = 0; j < MAX_NODES; j++) {
            dist[i][j] = (i == j) ? 0 : INF;
            next[i][j] = -1;
        }
    }
}

// ── Floyd-Warshall Algorithm ─────────────────────────────────
void floydWarshall() {
    int n = totalNodes;

    // Try every node k as a "middle stop"
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // Can we go i -> k -> j faster than directly i -> j ?
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];  // Path goes through k
                    }
                }
            }
        }
    }
}

// ── Print the full distance matrix ───────────────────────────
void printMatrix() {
    int n = totalNodes;

    printf("All-pairs shortest distance table:\n\n");

    // Header row
    printf("%-15s", " ");
    for (int i = 0; i < n; i++)
        printf("%-12s", names[i]);
    printf("\n");

    // Separator
    for (int i = 0; i < 15 + n * 12; i++) printf("-");
    printf("\n");

    // Data rows
    for (int i = 0; i < n; i++) {
        printf("%-15s", names[i]);
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF)
                printf("%-12s", "INF");
            else
                printf("%-12d", dist[i][j]);
        }
        printf("\n");
    }
}

// ── Get path between two nodes ───────────────────────────────
void printPath(int from, int to) {
    if (next[from][to] == -1) {
        printf("No path exists\n");
        return;
    }

    printf("%s", names[from]);
    int cur = from;

    while (cur != to) {
        cur = next[cur][to];
        printf(" -> %s", names[cur]);
        if (cur == -1) break;
    }
    printf("\n");
}

// ============================================================
// MAIN - TEST
// Compile: gcc 6_floydWarshall.c -o fw
// Run:     ./fw
// ============================================================
int main() {
    printf("=== FLOYD-WARSHALL TEST ===\n\n");

    initMatrix();

    // Add hospitals
    int h1 = addNode("H1_AIIMS");
    int h2 = addNode("H2_Fortis");
    int h3 = addNode("H3_Apollo");
    int h4 = addNode("H4_Max");

    // Add roads between hospitals (distances in km)
    addEdge(h1, h2, 10);
    addEdge(h1, h3, 5);
    addEdge(h2, h4, 1);
    addEdge(h3, h2, 3);
    addEdge(h3, h4, 9);
    addEdge(h4, h1, 2);
    addEdge(h2, h1, 10);
    addEdge(h4, h2, 1);

    // Run the algorithm
    floydWarshall();

    // Print full table
    printMatrix();

    // Show specific paths
    printf("\nSample path H1_AIIMS -> H4_Max:\n  Path: ");
    printPath(h1, h4);
    printf("  Distance: %d km\n", dist[h1][h4]);

    printf("\nSample path H4_Max -> H3_Apollo:\n  Path: ");
    printPath(h4, h3);
    printf("  Distance: %d km\n", dist[h4][h3]);

    printf("\n✓ Any hospital-to-hospital distance is now O(1) lookup.\n");
    return 0;
}
