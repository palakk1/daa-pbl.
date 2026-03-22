// ============================================================
// ALGORITHM 4: DIJKSTRA'S SHORTEST PATH
// ============================================================
// WHAT IT DOES:
//   Finds the SHORTEST (minimum distance) path from one
//   source node to ALL other nodes in a weighted graph.
//
// WHY WE USE IT:
//   Assign the NEAREST rescue team to a victim.
//   "Nearest" = shortest distance in km (weighted roads).
//
// RULE: Only works with NON-NEGATIVE weights (distances >= 0)
//
// TIME COMPLEXITY: O(V^2) with simple array
// ============================================================

#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAX_NODES 20
#define MAX_NAME  30
#define INF       INT_MAX

// ── Weighted graph using adjacency matrix ─────────────────────
// dist[i][j] = distance in km between i and j
// 0 means no direct road

int  wgraph[MAX_NODES][MAX_NODES];
char names[MAX_NODES][MAX_NAME];
int  totalNodes = 0;

// ── Add location and weighted road ───────────────────────────
int addNode(char *name) {
    strcpy(names[totalNodes], name);
    return totalNodes++;
}

void addWeightedEdge(int u, int v, int weight) {
    wgraph[u][v] = weight;
    wgraph[v][u] = weight;  // Road goes both ways
}

// ── Dijkstra Algorithm ───────────────────────────────────────
void dijkstra(int source) {
    int dist[MAX_NODES];    // Shortest distance from source
    int prev[MAX_NODES];    // Previous node in shortest path
    int visited[MAX_NODES]; // Already processed?

    // Step 1: Initialize everything
    for (int i = 0; i < totalNodes; i++) {
        dist[i]    = INF;
        prev[i]    = -1;
        visited[i] = 0;
    }
    dist[source] = 0;

    // Step 2: Process all nodes
    for (int count = 0; count < totalNodes; count++) {

        // Pick the unvisited node with smallest distance
        int u = -1;
        for (int i = 0; i < totalNodes; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        if (dist[u] == INF) break; // Remaining nodes are unreachable
        visited[u] = 1;

        // Relax all neighbors of u
        for (int v = 0; v < totalNodes; v++) {
            if (wgraph[u][v] > 0 && !visited[v]) {
                int newDist = dist[u] + wgraph[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    prev[v] = u;
                }
            }
        }
    }

    // ── Print results ──────────────────────────────────────
    printf("Shortest distances from %s:\n\n", names[source]);

    for (int i = 0; i < totalNodes; i++) {
        if (i == source) continue;

        printf("  To %-20s: ", names[i]);

        if (dist[i] == INF) {
            printf("UNREACHABLE\n");
            continue;
        }

        printf("%d km  | Path: ", dist[i]);

        // Trace path backwards using prev[]
        int path[MAX_NODES];
        int len = 0;
        int cur = i;
        while (cur != -1) {
            path[len++] = cur;
            cur = prev[cur];
        }

        // Print path forward
        for (int j = len - 1; j >= 0; j--) {
            printf("%s", names[path[j]]);
            if (j > 0) printf(" -> ");
        }
        printf("\n");
    }

    // ── Find nearest rescue team ───────────────────────────
    printf("\nFinding nearest rescue team...\n");
    int nearest = -1;
    int minDist = INF;

    // Teams are nodes with "Team" in their name
    for (int i = 0; i < totalNodes; i++) {
        if (strstr(names[i], "Team") && dist[i] < minDist) {
            minDist = dist[i];
            nearest = i;
        }
    }

    if (nearest != -1) {
        printf("Nearest team: %s (%d km away)\n", names[nearest], minDist);
    }
}

// ============================================================
// MAIN - TEST
// Compile: gcc 4_dijkstra.c -o dijkstra
// Run:     ./dijkstra
// ============================================================
int main() {
    printf("=== DIJKSTRA TEST ===\n\n");

    memset(wgraph, 0, sizeof(wgraph));

    // Add locations
    int victim  = addNode("Victim");
    int zoneA   = addNode("Zone_A");
    int zoneB   = addNode("Zone_B");
    int team1   = addNode("Team_1");
    int team2   = addNode("Team_2");

    // Add roads with distances (km)
    addWeightedEdge(victim, zoneA,  4);
    addWeightedEdge(victim, zoneB,  7);
    addWeightedEdge(zoneA,  team1,  3);
    addWeightedEdge(zoneA,  zoneB,  2);
    addWeightedEdge(zoneB,  team2,  1);

    dijkstra(victim);

    printf("\n✓ Dijkstra finds optimal rescue team assignment.\n");
    return 0;
}
