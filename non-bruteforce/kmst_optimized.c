#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define INF 99999

typedef struct graph_tag {
    int **matrix;     // holder of the adjacency matrix
    int num_vertices; // holds the vertex count
} GRAPH;

// Returns a newly created Graph
GRAPH *createGraph(int vertices) {
    GRAPH *newGraph = (GRAPH *)malloc(sizeof(GRAPH));
    newGraph->num_vertices = vertices;

    // Create row
    newGraph->matrix = (int **)malloc(sizeof(int *) * vertices);
    // Create column and set all cells to 0
    for (int i = 0; i < vertices; i++) {
        newGraph->matrix[i] = (int *)malloc(sizeof(int) * vertices);
        for (int j = 0; j < vertices; j++) {
            newGraph->matrix[i][j] = 0;
        }
    }
    return newGraph;
}

// Insert weight to graph
void insertEdge(GRAPH *G, int u, int v, int w) {
    G->matrix[u][v] = w;
    G->matrix[v][u] = w;
}

// Print the Adjacency Matrix
void printMatrix(GRAPH *G) {
    for (int i = 0; i < (G->num_vertices); i++) {
        for (int j = 0; j < (G->num_vertices); j++) {
            printf("%d \t", G->matrix[i][j]);
        }
        printf("\n");
    }
}

// Free the Graph memory
void freeMatrix(GRAPH *G) {
    for (int i = 0; i < G->num_vertices; i++) free(G->matrix[i]);
    free(G->matrix);
}

// Counts how many 1s are in the binary representation of a number
int countBits(int n) {
    int count = 0;
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

int main() {
    clock_t begin, end;
    double elapsed;
    char command;
    int vertices, u, v, w;
    int k;

    // Hardcoded sizes for testing
    vertices = 7;
    // scanf("%d", &vertices);
    // scanf("%d", &k);
    k = 4;

    GRAPH *G = createGraph(vertices); 

    // Hardcoded graph for testing
    int test_matrix[7][7] = {
        // A, B, C, D, E, F, G
        {0, 0, 3, 5, 0, 0, 0}, // A (0)
        {0, 0, 2, 0, 7, 0, 0}, // B (1)
        {3, 2, 0, 1, 5, 0, 0}, // C (2)
        {5, 0, 1, 0, 2, 3, 6}, // D (3)
        {0, 7, 5, 2, 0, 0, 8}, // E (4)
        {0, 0, 0, 3, 0, 0, 5}, // F (5)
        {0, 0, 0, 6, 8, 5, 0}  // G (6)
    };

    // Copy test_matrix into your Graph struct
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            G->matrix[i][j] = test_matrix[i][j];
        }
    }

    printf("\nGraph loaded. Awaiting command (+ to add edge, d for DP, p to print, Q to quit):\n");

    while (1) {
        scanf(" %c", &command);

        switch (command) {
        case '+':
            scanf(" %d %d %d", &u, &v, &w);
            insertEdge(G, u - 1, v - 1, w); 
            printf("Successfully inserted edge %d %d\n", u, v);
            break;
            
        case 'd': { // DYNAMIC PROGRAMMING (NON-BRUTE FORCE)
            printf("\n\n--- RUNNING DYNAMIC PROGRAMMING ---\n");
            begin = clock();

            // Setup the DP Table and Parent Tracker
            int num_masks = 1 << vertices; // 2^vertices
            
            // dp[mask][u] = cost
            int **dp = (int **)malloc(sizeof(int *) * num_masks);
            // parent[mask][u] = previous node v (for reconstruction)
            int **parent = (int **)malloc(sizeof(int *) * num_masks);

            for (int i = 0; i < num_masks; i++) {
                dp[i] = (int *)malloc(sizeof(int) * vertices);
                parent[i] = (int *)malloc(sizeof(int) * vertices);
                for (int j = 0; j < vertices; j++) {
                    dp[i][j] = INF;
                    parent[i][j] = -1;
                }
            }

            // BASE CASE: A tree of 1 vertex costs 0
            for (int i = 0; i < vertices; i++) {
                dp[1 << i][i] = 0;
            }

            // State Transitions
            for (int mask = 1; mask < num_masks; mask++) {

                if (countBits(mask) >= k) continue; //If k already reached skip

                for (int u = 0; u < vertices; u++) {
                    if (!(mask & (1 << u)) || dp[mask][u] == INF) continue;

                    for (int v = 0; v < vertices; v++) {
                        if (mask & (1 << v)) continue;        // v is already in our tree
                        if (G->matrix[u][v] == 0) continue;   // no physical edge exists

                        int new_mask = mask | (1 << v);
                        int new_cost = dp[mask][u] + G->matrix[u][v];

                        if (new_cost < dp[new_mask][v]) {
                            dp[new_mask][v] = new_cost;
                            parent[new_mask][v] = u; 
                        }
                    }
                }
            }

            // Print DP table
            // printf("\n--- FINAL DP TABLE (Size k=%d) ---\n", k);
            // printf("Mask(Int)\tA\tB\tC\tD\tE\tF\tG\n");
            // printf("----------------------------------------------------------\n");
            // for (int mask = 1; mask < num_masks; mask++) {
            //     if (countBits(mask) == k) {
            //         printf("%d \t\t", mask);
            //         for (int u = 0; u < vertices; u++) {
            //             if (dp[mask][u] == INF) {
            //                 printf("INF\t");
            //             } else {
            //                 printf("%d\t", dp[mask][u]);
            //             }
            //         }
            //         printf("\n");
            //     }
            // }
            // printf("----------------------------------------------------------\n");

            // Find the Global Minimum among all exact k-sized sets
            int min_cost = INF;
            int best_mask = -1;
            int best_last_node = -1;

            for (int mask = 1; mask < num_masks; mask++) {
                if (countBits(mask) == k) {
                    for (int u = 0; u < vertices; u++) {
                        if (dp[mask][u] < min_cost) {
                            min_cost = dp[mask][u];
                            best_mask = mask;
                            best_last_node = u;
                        }
                    }
                }
            }

            end = clock();
            elapsed = (double)(end - begin) / CLOCKS_PER_SEC;

            // Output and Reconstruct Path
            if (best_mask != -1) {
                printf("\nMinimum K-Spanning Tree (DP Approach)\n");
                printf("Total weight: %d\n", min_cost);
                printf("Edges in the tree (Reverse order of construction):\n");

                int curr_mask = best_mask;
                int curr_node = best_last_node;

                while (countBits(curr_mask) > 1) {
                    int prev_node = parent[curr_mask][curr_node];
                    // Output with +1 to match your 1-based console output
                    printf("Edge: %d - %d, Weight: %d\n", 
                           prev_node + 1, curr_node + 1, G->matrix[prev_node][curr_node]);
                    
                    curr_mask ^= (1 << curr_node); // Remove curr_node from mask
                    curr_node = prev_node;         // Step backward
                }
            } else {
                printf("\nNo valid k-spanning tree found!\n");
            }

            printf("Elapsed time: %f seconds\n", elapsed);

            // Memory Cleanup
            for (int i = 0; i < num_masks; i++) {
                free(dp[i]);
                free(parent[i]);
            }
            free(dp);
            free(parent);
            break;
        }

        case 'p':
            printf("\nADJACENCY MATRIX: \n");
            printMatrix(G);
            break;
            
        case 'Q':
            freeMatrix(G);
            free(G);
            return 0;
            
        default:
            printf("Unknown command: %c\n", command);
        }
    }
}