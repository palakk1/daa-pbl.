// ============================================================
// ALGORITHM 7: DISJOINT SET UNION (Union-Find)
// ============================================================
// WHAT IT DOES:
//   Tracks which zones/areas belong to the SAME group.
//   Can MERGE two groups when a new road/connection opens.
//
// WHY WE USE IT:
//   During a disaster, roads break. We need to know:
//   - Which hospitals can reach each other?
//   - Which zones are completely isolated?
//   - When a road reopens, which two groups merge?
//
// KEY OPERATIONS:
//   find(x)    -> Which group does x belong to?
//   union(x,y) -> Merge the groups of x and y
//
// TIME COMPLEXITY: Nearly O(1) per operation
// ============================================================

#include <stdio.h>
#include <string.h>

#define MAX_NODES 20
#define MAX_NAME  30

int  parent[MAX_NODES];  // parent[i] = parent of node i
int  rank[MAX_NODES];    // rank[i]   = tree height estimate
char names[MAX_NODES][MAX_NAME];
int  totalNodes = 0;

// ── Add a new location ────────────────────────────────────────
int addNode(char *name) {
    int i = totalNodes++;
    strcpy(names[i], name);
    parent[i] = i;   // Each node is its own group initially
    rank[i]   = 0;
    return i;
}

// ── FIND: which group does x belong to? ─────────────────────
// Uses PATH COMPRESSION for speed
int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);  // Compress path to root
    }
    return parent[x];
}

// ── UNION: merge groups of x and y ──────────────────────────
// Uses UNION BY RANK to keep tree flat
int unionNodes(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY) return 0;  // Already in same group

    // Attach smaller tree under bigger tree
    if (rank[rootX] < rank[rootY]) {
        parent[rootX] = rootY;
    } else if (rank[rootX] > rank[rootY]) {
        parent[rootY] = rootX;
    } else {
        parent[rootY] = rootX;
        rank[rootX]++;
    }

    return 1;  // Merged successfully
}

// ── Check if two nodes are in same group ─────────────────────
int isConnected(int x, int y) {
    return find(x) == find(y);
}

// ── Print all current groups ─────────────────────────────────
void printGroups() {
    // Find which nodes belong to which root
    int printed[MAX_NODES] = {0};

    printf("Current zones:\n");
    int zoneNum = 1;

    for (int i = 0; i < totalNodes; i++) {
        int root = find(i);

        if (!printed[root]) {
            printed[root] = 1;
            printf("  Zone %d: ", zoneNum++);

            int first = 1;
            for (int j = 0; j < totalNodes; j++) {
                if (find(j) == root) {
                    if (!first) printf(", ");
                    printf("%s", names[j]);
                    first = 0;
                }
            }
            printf("\n");
        }
    }
}

// ============================================================
// MAIN - TEST
// Compile: gcc 7_disjointSet.c -o dsu
// Run:     ./dsu
// ============================================================
int main() {
    printf("=== DISJOINT SET (UNION-FIND) TEST ===\n\n");

    // Add locations
    int h1     = addNode("H1");
    int h2     = addNode("H2");
    int h3     = addNode("H3");
    int h4     = addNode("H4");
    int h5     = addNode("H5");
    int campA  = addNode("Camp_A");
    int campB  = addNode("Camp_B");

    printf("Initial state: every location is its own isolated zone.\n");
    printGroups();

    // Simulate roads opening up
    printf("\nRoad opened: H1 <-> H2\n");
    unionNodes(h1, h2);

    printf("Road opened: H2 <-> H3\n");
    unionNodes(h2, h3);

    printf("Road opened: H4 <-> H5\n");
    unionNodes(h4, h5);

    printf("Road opened: Camp_A <-> Camp_B\n");
    unionNodes(campA, campB);

    printf("\nAfter roads opened:\n");
    printGroups();

    printf("\nIs H1 connected to H3?  %s\n", isConnected(h1, h3) ? "YES" : "NO");
    printf("Is H1 connected to H4?  %s\n", isConnected(h1, h4) ? "YES" : "NO");

    printf("\nEmergency bridge: H3 <-> H4 now open!\n");
    unionNodes(h3, h4);

    printf("Is H1 now connected to H5?  %s\n", isConnected(h1, h5) ? "YES" : "NO");

    printf("\nFinal groups:\n");
    printGroups();

    printf("\n✓ Disjoint Set efficiently tracks zone connectivity.\n");
    return 0;
}
