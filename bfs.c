// ============================================================
// ALGORITHM 2: BFS - BREADTH FIRST SEARCH
// ============================================================
// WHAT IT DOES:
//   Visits all nodes level by level (nearest first).
//   Uses a QUEUE (First In First Out).
//
// WHY WE USE IT:
//   Find the nearest hospital from a victim's location.
//   Explores closest areas first, then farther ones.
//
// TIME COMPLEXITY: O(V + E)
//   V = number of locations
//   E = number of roads between them
// ============================================================

#include <stdio.h>
#include <string.h>

#define MAX_NODES 20
#define MAX_NAME  30

// ── Graph using Adjacency Matrix ─────────────────────────────
// graph[i][j] = 1 means location i and j are directly connected
// graph[i][j] = 0 means no direct road

int   graph[MAX_NODES][MAX_NODES];
char  names[MAX_NODES][MAX_NAME];   // Name of each location
int   totalNodes = 0;

// ── Add a location (node) ────────────────────────────────────
int addNode(char *name) {
    strcpy(names[totalNodes], name);
    return totalNodes++;
}

// ── Add a road (edge) between two locations ──────────────────
void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;  // Roads go both ways
}

// ── Simple Queue for BFS ─────────────────────────────────────
int queue[MAX_NODES];
int front = 0, back = 0;

void enqueue(int val)  { queue[back++] = val; }
int  dequeue()         { return queue[front++]; }
int  isQueueEmpty()    { return front == back; }
void resetQueue()      { front = 0; back = 0; }

// ── BFS from a starting node ─────────────────────────────────
void bfs(int start) {
    int visited[MAX_NODES] = {0};
    int parent[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) parent[i] = -1;

    resetQueue();
    visited[start] = 1;
    enqueue(start);

    printf("Visit order (nearest to farthest):\n");
    int step = 1;

    while (!isQueueEmpty()) {
        int current = dequeue();
        printf("  Step %d: %s\n", step++, names[current]);

        // Visit all neighbors of current node
        for (int i = 0; i < totalNodes; i++) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i]  = 1;
                parent[i]   = current;
                enqueue(i);
            }
        }
    }

    // Print shortest path to each node
    printf("\nShortest paths from %s:\n", names[start]);
    for (int i = 0; i < totalNodes; i++) {
        if (i == start) continue;

        // Trace back using parent array
        int path[MAX_NODES];
        int pathLen = 0;
        int cur = i;

        while (cur != -1) {
            path[pathLen++] = cur;
            cur = parent[cur];
        }

        printf("  To %-20s: ", names[i]);
        for (int j = pathLen - 1; j >= 0; j--) {
            printf("%s", names[path[j]]);
            if (j > 0) printf(" -> ");
        }
        printf("\n");
    }
}

// ============================================================
// MAIN - TEST
// Compile: gcc 2_bfs.c -o bfs
// Run:     ./bfs
// ============================================================
int main() {
    printf("=== BFS TEST ===\n\n");

    // Initialize graph with zeros
    memset(graph, 0, sizeof(graph));

    // Add locations
    int victim   = addNode("Victim_Location");
    int zoneA    = addNode("Zone_A");
    int zoneB    = addNode("Zone_B");
    int zoneC    = addNode("Zone_C");
    int hospital1 = addNode("Hospital_1");
    int hospital2 = addNode("Hospital_2");

    // Add roads between locations
    addEdge(victim,    zoneA);
    addEdge(victim,    zoneB);
    addEdge(zoneA,     hospital1);
    addEdge(zoneA,     zoneC);
    addEdge(zoneB,     zoneC);
    addEdge(zoneC,     hospital2);

    printf("Starting BFS from: Victim_Location\n\n");
    bfs(victim);

    printf("\n✓ BFS always finds shortest path (fewest hops).\n");
    return 0;
}
