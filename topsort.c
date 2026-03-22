// ============================================================
// ALGORITHM 8: TOPOLOGICAL SORT (Kahn's Algorithm)
// ============================================================
// WHAT IT DOES:
//   Orders tasks so every task comes AFTER its prerequisites.
//
// WHY WE USE IT:
//   Rescue operations have a required order. Example:
//   "Get oxygen" MUST happen BEFORE "treat patient"
//   "Secure perimeter" MUST happen BEFORE "enter building"
//
// HOW IT WORKS (Kahn's BFS-based):
//   1. Count prerequisites for each task (in-degree)
//   2. Start with tasks that have ZERO prerequisites
//   3. Complete a task -> reduce count for its dependents
//   4. When dependent reaches 0 prereqs -> add it to queue
//
// If a cycle exists (A needs B, B needs A) -> impossible!
//
// TIME COMPLEXITY: O(V + E)
// ============================================================

#include <stdio.h>
#include <string.h>

#define MAX_TASKS 20
#define MAX_NAME  40
#define MAX_EDGES 50

char names[MAX_TASKS][MAX_NAME];   // Task names
int  adj[MAX_TASKS][MAX_TASKS];    // adj[i][j] = 1 means i must come before j
int  adjCount[MAX_TASKS];          // How many tasks depend on task i
int  inDegree[MAX_TASKS];          // How many prerequisites does task i have
int  totalTasks = 0;

// ── Add a task ────────────────────────────────────────────────
int addTask(char *name) {
    strcpy(names[totalTasks], name);
    inDegree[totalTasks]  = 0;
    adjCount[totalTasks]  = 0;
    return totalTasks++;
}

// ── Add dependency: task 'before' must happen before 'after' ─
void addDependency(int before, int after) {
    adj[before][adjCount[before]++] = after;
    inDegree[after]++;
}

// ── Simple Queue ──────────────────────────────────────────────
int queue[MAX_TASKS];
int qFront = 0, qBack = 0;

void  enqueue(int v)   { queue[qBack++]  = v; }
int   dequeue()        { return queue[qFront++]; }
int   queueEmpty()     { return qFront == qBack; }
void  resetQueue()     { qFront = 0; qBack = 0; }

// ── Topological Sort ─────────────────────────────────────────
int topoSort(int *result) {
    int tempInDegree[MAX_TASKS];

    // Copy in-degrees (we'll modify these during the algorithm)
    for (int i = 0; i < totalTasks; i++)
        tempInDegree[i] = inDegree[i];

    resetQueue();

    // Add all tasks with NO prerequisites to queue first
    for (int i = 0; i < totalTasks; i++) {
        if (tempInDegree[i] == 0)
            enqueue(i);
    }

    int count = 0;  // How many tasks we've ordered

    while (!queueEmpty()) {
        int task = dequeue();
        result[count++] = task;

        // "Complete" this task -> unlock its dependents
        for (int i = 0; i < adjCount[task]; i++) {
            int dependent = adj[task][i];
            tempInDegree[dependent]--;

            if (tempInDegree[dependent] == 0) {
                enqueue(dependent);  // This task is now ready!
            }
        }
    }

    // If we couldn't order all tasks -> cycle exists
    return (count == totalTasks) ? 1 : 0;
}

// ============================================================
// MAIN - TEST
// Compile: gcc 8_topoSort.c -o topo
// Run:     ./topo
// ============================================================
int main() {
    printf("=== TOPOLOGICAL SORT TEST ===\n\n");

    // ── Scenario 1: Valid rescue operation steps ──────────
    int t1 = addTask("receive_alert");
    int t2 = addTask("assess_severity");
    int t3 = addTask("dispatch_team");
    int t4 = addTask("secure_perimeter");
    int t5 = addTask("administer_first_aid");
    int t6 = addTask("transport_to_hospital");
    int t7 = addTask("notify_family");
    int t8 = addTask("close_case");

    // Define order: [before] must happen before [after]
    addDependency(t1, t2);   // receive_alert       -> assess_severity
    addDependency(t2, t3);   // assess_severity     -> dispatch_team
    addDependency(t3, t4);   // dispatch_team       -> secure_perimeter
    addDependency(t4, t5);   // secure_perimeter    -> administer_first_aid
    addDependency(t5, t6);   // administer_first_aid-> transport_to_hospital
    addDependency(t6, t7);   // transport_to_hospital-> notify_family
    addDependency(t7, t8);   // notify_family       -> close_case
    addDependency(t2, t7);   // assess_severity also needed before notify_family

    int result[MAX_TASKS];
    int success = topoSort(result);

    if (success) {
        printf("Valid rescue operation order:\n\n");
        for (int i = 0; i < totalTasks; i++) {
            printf("  Step %d: %s\n", i + 1, names[result[i]]);
        }
    } else {
        printf("⚠ Circular dependency detected! Cannot determine order.\n");
    }

    // ── Scenario 2: Circular dependency (impossible) ──────
    printf("\n--- Scenario 2: Circular dependency ---\n\n");

    // Reset everything for new test
    totalTasks = 0;
    memset(adj,      0, sizeof(adj));
    memset(adjCount, 0, sizeof(adjCount));
    memset(inDegree, 0, sizeof(inDegree));

    int a = addTask("Task_A");
    int b = addTask("Task_B");
    int c = addTask("Task_C");

    addDependency(a, b);  // A before B
    addDependency(b, c);  // B before C
    addDependency(c, a);  // C before A  <-- CYCLE! Impossible!

    int result2[MAX_TASKS];
    int success2 = topoSort(result2);

    if (!success2) {
        printf("⚠ Cycle detected! Tasks A->B->C->A are stuck.\n");
        printf("  Cannot create a valid execution order.\n");
    }

    printf("\n✓ Topological sort ensures correct task sequencing.\n");
    return 0;
}
