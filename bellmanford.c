// ============================================================
// ALGORITHM 5: BELLMAN-FORD
// ============================================================
// WHAT IT DOES:
//   Finds shortest paths like Dijkstra BUT also handles
//   NEGATIVE weight edges AND detects negative cycles.
//
// WHY WE USE IT vs DIJKSTRA:
//   Some roads have "penalties" (negative weights).
//   Example: route through contaminated zone = risky.
//   Dijkstra BREAKS with negatives. Bellman-Ford handles them.
//
// HOW IT WORKS:
//   Repeat "relax every edge" exactly (V-1) times.
//   After V-1 rounds, all shortest paths are guaranteed found.
//
// TIME COMPLEXITY: O(V x E)  -- slower but more powerful
// ============================================================

#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAX_NODES 20
#define MAX_EDGES 50
#define MAX_NAME  30
#define INF       99999

// ── Edge structure ────────────────────────────────────────────
typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Edge edges[MAX_EDGES];
int  totalEdges = 0;
char names[MAX_NODES][MAX_NAME];
int  totalNodes = 0;

// ── Add location ──────────────────────────────────────────────
int addNode(char *name) {
    strcpy(names[totalNodes], name);
    return totalNodes++;
}

// ── Add a directed road (one way) ────────────────────────────
void addEdge(int from, int to, int weight) {
    edges[totalEdges].from   = from;
    edges[totalEdges].to     = to;
    edges[totalEdges].weight = weight;
    totalEdges++;
}

// ── Add a bidirectional road ──────────────────────────────────
void addBiEdge(int u, int v, int weight) {
    addEdge(u, v, weight);
    addEdge(v, u, weight);
}

// ── Bellman-Ford Algorithm ───────────────────────────────────
void bellmanFord(int source) {
    int dist[MAX_NODES];
    int prev[MAX_NODES];

    // Step 1: Initialize distances
    for (int i = 0; i < totalNodes; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[source] = 0;

    // Step 2: Relax ALL edges (totalNodes - 1) times
    for (int round = 0; round < totalNodes - 1; round++) {
        int updated = 0;

        for (int e = 0; e < totalEdges; e++) {
            int u = edges[e].from;
            int v = edges[e].to;
            int w = edges[e].weight;

            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v]   = dist[u] + w;
                prev[v]   = u;
                updated   = 1;
            }
        }

        // If nothing updated, we can stop early
        if (!updated) break;
    }

    // Step 3: Detect negative cycles
    int hasNegCycle = 0;
    for (int e = 0; e < totalEdges; e++) {
        int u = edges[e].from;
        int v = edges[e].to;
        int w = edges[e].weight;

        if (dist[u] != INF && dist[u] + w < dist[v]) {
            hasNegCycle = 1;
            break;
        }
    }

    // ── Print results ──────────────────────────────────────
    printf("Shortest distances from %s:\n\n", names[source]);

    for (int i = 0; i < totalNodes; i++) {
        if (i == source) continue;

        printf("  To %-15s: ", names[i]);

        if (dist[i] == INF) {
            printf("UNREACHABLE\n");
            continue;
        }

        printf("%4d  | Path: ", dist[i]);

        // Trace back path
        int path[MAX_NODES];
        int len = 0;
        int cur = i;
        int seen[MAX_NODES] = {0};  // Avoid infinite loop

        while (cur != -1 && !seen[cur]) {
            path[len++] = cur;
            seen[cur]   = 1;
            cur         = prev[cur];
        }

        for (int j = len - 1; j >= 0; j--) {
            printf("%s", names[path[j]]);
            if (j > 0) printf(" -> ");
        }
        printf("\n");
    }

    if (hasNegCycle) {
        printf("\n⚠ WARNING: Negative cycle detected! Some paths unreliable.\n");
    } else {
        printf("\n✓ No negative cycles. All paths are valid.\n");
    }
}

// ============================================================
// MAIN - TEST
// Compile: gcc 5_bellmanFord.c -o bf
// Run:     ./bf
// ============================================================
int main() {
    printf("=== BELLMAN-FORD TEST ===\n\n");

    // Add locations
    int base  = addNode("Base");
    int zA    = addNode("Zone_A");
    int zB    = addNode("Zone_B");
    int zC    = addNode("Zone_C");
    int zD    = addNode("Zone_D");

    // Add roads (some with negative weights = penalty routes)
    addEdge(base, zA,  6);
    addEdge(base, zB,  7);
    addEdge(zA,   zB,  8);
    addEdge(zA,   zC,  5);
    addEdge(zA,   zD, -4);   // Negative weight route
    addEdge(zB,   zC, -3);   // Negative weight route
    addEdge(zB,   zD,  9);
    addEdge(zC,   base, 2);
    addEdge(zD,   zC,  7);

    printf("Note: Some routes have negative weights (penalty/risk roads)\n\n");

    bellmanFord(base);

    printf("\n✓ Bellman-Ford handles negative weights safely.\n");
    return 0;
}
