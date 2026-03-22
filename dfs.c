// ============================================================
// ALGORITHM 3: DFS - DEPTH FIRST SEARCH
// ============================================================
// WHAT IT DOES:
//   Goes as DEEP as possible in one direction, then backtracks.
//   Uses RECURSION (function calls itself).
//
// WHY WE USE IT:
//   1. Map ALL areas reachable from a point
//   2. Find isolated zones cut off by disaster
//   3. Check if two locations can reach each other at all
//
// TIME COMPLEXITY: O(V + E)
// ============================================================

#include <stdio.h>
#include <string.h>

#define MAX_NODES 20
#define MAX_NAME  30

int  graph[MAX_NODES][MAX_NODES];
char names[MAX_NODES][MAX_NAME];
int  totalNodes = 0;
int  visited[MAX_NODES];

// ── Add location and road ────────────────────────────────────
int addNode(char *name) {
    strcpy(names[totalNodes], name);
    return totalNodes++;
}

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

// ── DFS (recursive) ──────────────────────────────────────────
void dfs(int node) {
    visited[node] = 1;
    printf("  Visited: %s\n", names[node]);

    for (int i = 0; i < totalNodes; i++) {
        if (graph[node][i] == 1 && !visited[i]) {
            dfs(i);   // Go DEEP into this neighbor
        }
    }
    // When all neighbors done -> automatically backtracks
}

// ── Find ALL connected components (isolated zones) ───────────
void findComponents() {
    int componentVisited[MAX_NODES] = {0};
    int componentNum = 1;

    printf("All zones (connected components):\n\n");

    for (int i = 0; i < totalNodes; i++) {
        if (!componentVisited[i]) {
            printf("Zone %d: ", componentNum++);

            // DFS from this node, track which nodes are in this group
            int stack[MAX_NODES];
            int stackTop = -1;
            int tempVisited[MAX_NODES] = {0};

            stack[++stackTop] = i;
            tempVisited[i]    = 1;
            componentVisited[i] = 1;
            int first = 1;

            while (stackTop >= 0) {
                int node = stack[stackTop--];
                if (!first) printf(", ");
                printf("%s", names[node]);
                first = 0;

                for (int j = 0; j < totalNodes; j++) {
                    if (graph[node][j] == 1 && !tempVisited[j]) {
                        tempVisited[j]      = 1;
                        componentVisited[j] = 1;
                        stack[++stackTop]   = j;
                    }
                }
            }
            printf("\n");
        }
    }
}

// ── Check if two locations are connected ─────────────────────
int isConnected(int start, int target) {
    int seen[MAX_NODES] = {0};
    int stack[MAX_NODES];
    int top = -1;

    stack[++top] = start;
    seen[start]  = 1;

    while (top >= 0) {
        int node = stack[top--];
        if (node == target) return 1;  // Found it!

        for (int i = 0; i < totalNodes; i++) {
            if (graph[node][i] == 1 && !seen[i]) {
                seen[i]       = 1;
                stack[++top]  = i;
            }
        }
    }
    return 0;  // Not reachable
}

// ============================================================
// MAIN - TEST
// Compile: gcc 3_dfs.c -o dfs
// Run:     ./dfs
// ============================================================
int main() {
    printf("=== DFS TEST ===\n\n");

    memset(graph,   0, sizeof(graph));
    memset(visited, 0, sizeof(visited));

    // Zone 1 - main city (connected)
    int hA    = addNode("Hospital_A");
    int hB    = addNode("Hospital_B");
    int base1 = addNode("RescueBase_1");
    int zNorth = addNode("Zone_North");

    // Zone 2 - isolated suburb
    int hC     = addNode("Hospital_C");
    int zSouth = addNode("Zone_South");

    // Completely isolated
    int remote = addNode("Remote_Camp");

    // Roads in zone 1
    addEdge(hA, hB);
    addEdge(hA, base1);
    addEdge(hB, zNorth);

    // Roads in zone 2
    addEdge(hC, zSouth);

    // Remote_Camp has NO roads (isolated)

    // ── Test 1: DFS from Hospital_A ──
    printf("DFS from Hospital_A:\n");
    memset(visited, 0, sizeof(visited));
    dfs(hA);

    // ── Test 2: Find all isolated zones ──
    printf("\n");
    findComponents();

    // ── Test 3: Connectivity check ──
    printf("\nIs Hospital_A connected to Hospital_B?  %s\n",
           isConnected(hA, hB)     ? "YES" : "NO");
    printf("Is Hospital_A connected to Hospital_C?  %s\n",
           isConnected(hA, hC)     ? "YES" : "NO");
    printf("Is Hospital_A connected to Remote_Camp? %s\n",
           isConnected(hA, remote) ? "YES" : "NO");

    printf("\n✓ DFS reveals which zones are completely isolated.\n");
    return 0;
}
