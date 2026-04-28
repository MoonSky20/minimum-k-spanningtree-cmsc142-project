// gcc CMSC_142_Project-BruteForce.c && ./a.out < 15test.in

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define INF 99999

typedef struct graph_tag
{
    int **matrix;     // holder of the adjacency matrix
    int num_vertices; // holds the vertex count
} GRAPH;

int **allSubsets = NULL; // Global pointer to store all subsets
int subsetCount = 0;     // Counter to track how many subsets were added

// Returns a newly created Graph
GRAPH *createGraph(int vertices)
{
    GRAPH *newGraph = (GRAPH *)malloc(sizeof(GRAPH));
    newGraph->num_vertices = vertices;

    // Create row
    newGraph->matrix = (int **)malloc(sizeof(int *) * vertices);
    // Create column
    for (int i = 0; i < vertices; i++)
    {
        newGraph->matrix[i] = (int *)malloc(sizeof(int) * vertices);
    }
    // Make all cells 0
    for (int i = 0; i < vertices; i++)
    {
        for (int j = 0; j < vertices; j++)
        {
            newGraph->matrix[i][j] = 0;
            // printf("%d \t", newGraph->matrix[i][j]);
        }
        // printf("\n");
    }

    return newGraph;
}

// Insert weight to graph
// u is the source
// v is the adjacent
// w is the weight
void insertEdge(GRAPH *G, int u, int v, int w)
{
    G->matrix[u][v] = w;
    G->matrix[v][u] = w;
}

// Returns visited array
int *createVisited(GRAPH *G)
{
    int *visited = (int *)malloc(sizeof(int) * G->num_vertices);
    // Initialize all to zero
    for (int i = 0; i < (G->num_vertices); i++)
    {
        visited[i] = 0;
    }
    return visited;
}

// Returns distance array
int *createDistance(GRAPH *G)
{
    int *distance = (int *)malloc(sizeof(int) * G->num_vertices);
    // Initialize all to zero
    for (int i = 0; i < (G->num_vertices); i++)
    {
        distance[i] = INF;
    }
    return distance;
}

// Returns parent array
int *createParent(GRAPH *G)
{
    int *parent = (int *)malloc(sizeof(int) * G->num_vertices);
    // Initialize all to zero
    for (int i = 0; i < (G->num_vertices); i++)
    {
        parent[i] = -1;
    }
    return parent;
}

// Returns minimum unvisited vertices based on minimum edge weight
int minimum(int *visited, int *distance, int num_vertices)
{
    int min_value = INF;
    int min_vertex = -1;

    // Iterate through all vertices
    for (int i = 0; i < num_vertices; i++)
    {
        // If vertex is unvisited and its distance is less than the current minimum
        if (!visited[i] && distance[i] < min_value)
        {
            min_value = distance[i]; // Update minimum distance value
            min_vertex = i;          // Update index of the vertex with min distance
        }
    }

    return min_vertex;
}

// Prim's Algorithm to find MST
int prims(GRAPH *G, int *subset, int subTreeIndex)
{
    int *visited = createVisited(G); // Initialize array for visited
    int *dist = createDistance(G);   // Initialize array for distances
    int *parent = createParent(G);   // Initialize array for parents

    int total_weight = 0; // Total weight of MST
    int edge_count = 0;   // Count number of valid edges

    // Start with the first vertex (vertex 0)
    dist[0] = 0; // Start with 0 as the starting vertex

    if (subTreeIndex < 0)
        printf("Original Tree:\n");
    else
        printf("Sub-Tree: %d\n", subTreeIndex);

    for (int i = 0; i < G->num_vertices - 1; i++)
    {
        // Find the unvisited vertex with the minimum distance
        int u = minimum(visited, dist, G->num_vertices);

        // If no minimum vertex was found, the graph is not fully connected
        if (u == -1)
        {
            printf("Graph is not connected. MST is not possible.\n");
            free(visited);
            free(dist);
            free(parent);
            return -1;
        }

        visited[u] = 1; // Mark the found vertex as visited

        // Update distances and parents of vertices adjacent to u
        for (int v = 0; v < G->num_vertices; v++)
        {
            if (!visited[v] && G->matrix[u][v] != 0 && G->matrix[u][v] < dist[v])
            {
                dist[v] = G->matrix[u][v];
                parent[v] = u;
            }
        }
    }

    // Count valid edges first
    for (int i = 1; i < G->num_vertices; i++)
    {
        if (G->matrix[i][parent[i]] != 0)
        {
            edge_count++;
        }
    }

    // Check if we have exactly k-1 edges
    if (edge_count != G->num_vertices - 1)
    {
        printf("Invalid MST: Need exactly %d edges, but found %d\n", G->num_vertices - 1, edge_count);
        free(visited);
        free(dist);
        free(parent);
        return -1;
    }

    // Print the MST
    printf("Minimum Spanning Tree (MST):\n");
    for (int i = 1; i < G->num_vertices; i++)
    {
        if (G->matrix[i][parent[i]] != 0)
        { // Only print and count edges that exist
            int u_original = subset[parent[i]] + 1;
            int v_original = subset[i] + 1;
            printf("Edge: %d - %d, Weight: %d\n", u_original, v_original, G->matrix[i][parent[i]]);
            total_weight += G->matrix[i][parent[i]];
        }
    }

    printf("Total weight of MST: %d\n", total_weight);

    free(visited);
    free(dist);
    free(parent);

    return total_weight;
}

// Function that copies a subset to array that holds all subsets
int storeSubset(int *subset, int k)
{
    // Allocate memory for the k-element subset
    allSubsets[subsetCount] = (int *)malloc(sizeof(int) * k);
    if (!allSubsets[subsetCount])
        return 0;

    // Copy each element from the input subset into the newly allocated memory
    for (int i = 0; i < k; i++)
    {
        allSubsets[subsetCount][i] = subset[i];
    }
    subsetCount++; // Increment the counter for number of subsets
    return 1;
}

// Function that generates all possible subsets of size k from a set of n elements.
void generateKSubsets(int *subset, int start, int index, int n, int k)
{
    // Base case: if the subset is complete (size k), store and print it
    if (index == k)
    {
        if (storeSubset(subset, k))
        { // Store subset only if successful
            // Print current subset
            printf("Subset of k=%d vertices: ", k);
            for (int i = 0; i < k; i++)
            {
                printf("%d ", subset[i] + 1); // +1 for 1-based output
            }
            printf("\n");
        }
        return;
    }

    // Recursive case: try including each possible element from 'start' to the valid range
    for (int i = start; i <= n - (k - index); i++)
    {
        subset[index] = i;                                // Place current element at current index
        generateKSubsets(subset, i + 1, index + 1, n, k); // Recur to fill the next position
    }
}

// Function to create a subgraph from the original graph using a subset of vertices
GRAPH *createSubgraph(GRAPH *original, int *subset, int k)
{
    GRAPH *subgraph = createGraph(k);

    // Copy the adjacency matrix values for the selected subset of vertices
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            int u = subset[i]; // Get the actual index in the original graph
            int v = subset[j]; // for both source (u) and destination (v)

            // Copy edge weight from the original graph to the subgraph
            subgraph->matrix[i][j] = original->matrix[u][v];
        }
    }
    return subgraph;
}

// Function to print the adjacency matrix of the graph
void printMatrix(GRAPH *G)
{
    for (int i = 0; i < (G->num_vertices); i++)
    {
        for (int j = 0; j < (G->num_vertices); j++)
        {
            printf("%d \t", G->matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to free the dynamically allocated memory for the graph's adjacency matrix
void freeMatrix(GRAPH *G)
{
    // Free row
    for (int i = 0; i < G->num_vertices; i++)
    {
        free(G->matrix[i]);
    }
    // Free GRAPH
    free(G->matrix);
}

// Function to free all dynamically allocated subsets
void freeSubsets(int **allSubsets)
{
    for (int i = 0; i < subsetCount; i++)
    {
        free(allSubsets[i]);
    }
    free(allSubsets);
}

// Function to compute "n choose k" (nCk) — number of combinations of n items taken k
int combination(int n, int k)
{
    if (k > n)
        return 0;

    long long result = 1;
    for (int i = 1; i <= k; i++)
    {
        result *= n - (k - i);
        result /= i;
    }
    return (int)result;
}

int main()
{
    clock_t begin, end;
    double elapsed;
    char command;
    int vertices, lines, u, v, w, source, target;
    int k;

    scanf("%d", &vertices);           // Read the number of vertices
    GRAPH *G = createGraph(vertices); // Create a graph with the specified number of vertives
    scanf("%d", &k);                  // Read the size of subsets (k)

    int maxSubsets = combination(vertices, k);               // Calculate number of combinations of subsets
    allSubsets = (int **)malloc(sizeof(int *) * maxSubsets); // Allocate memory for all subsets

    int *subset = (int *)malloc(sizeof(int) * k); // Allocate memory for a temporary subset array
    generateKSubsets(subset, 0, 0, vertices, k);  // Generate and store all k-sized subsets from the set of vertices

    free(subset);
    printf("\n");

    while (1)
    {
        scanf(" %c", &command);

        switch (command)
        {
        case '+':
            scanf(" %d %d %d", &u, &v, &w);
            insertEdge(G, u - 1, v - 1, w); // there's a -1 since we use 0-indexing in the arrays
            printf("Successfully inserted edge %d %d\n", u, v);
            break;
        case 'M':
        { // Run Prim's Algorithm for MST
            int *orig_graph = (int *)malloc(sizeof(int) * vertices);
            if (orig_graph == NULL)
            {
                printf("Error: Memory allocation failed\n");
                break;
            }
            for (int i = 0; i < vertices; i++)
                orig_graph[i] = i;
            prims(G, orig_graph, -1);
            free(orig_graph);
            break;
        }
        case 'k':
        { // Run minimum K spanning tree
            printf("\n\n");

            begin = clock();

            int minimumWeight = INF;    // Initialize minimum weight
            int minKSpanTreeIndex = -1; // Index of the subset that gives the minimum k-spanning tree
            GRAPH *minKSpanTree = NULL; // Pointer to store the minimum k spanning

            // Loop through all previously generated k-sized subsets
            for (int i = 0; i < subsetCount; i++)
            {
                if (allSubsets[i] == NULL)
                    continue; // Skip if subset is NULL

                int *subset = allSubsets[i];                    // Current subset of vertices
                GRAPH *subgraph = createSubgraph(G, subset, k); // Create subgraph for current subset
                if (subgraph == NULL)
                    continue; // Skip if subgraph creation failed

                printf("\n");
                int weight = prims(subgraph, subset, i); // Run Prim's algorithm to get MST weight
                printf("\n");

                // If the current MST is valid and has a lower weight than the minimum found so far
                if (weight != -1 && weight < minimumWeight)
                {
                    // Update current data for minimum K spanning tree
                    minimumWeight = weight;
                    minKSpanTreeIndex = i;

                    // Free previous minKSpanTree if it exists
                    if (minKSpanTree != NULL)
                    {
                        freeMatrix(minKSpanTree);
                        free(minKSpanTree);
                    }
                    minKSpanTree = subgraph;
                }
                else
                {
                    // Free subgraph if not used
                    freeMatrix(subgraph);
                    free(subgraph);
                }
            }

            end = clock();
            elapsed = (double)(end - begin) / CLOCKS_PER_SEC;

            // Print the minimum k-spanning tree and its weight
            if (minKSpanTreeIndex != -1 && minKSpanTree != NULL)
            {
                printf("\n-------------------------------------\n");
                printf("Minimum K-Spanning Tree\n");
                prims(minKSpanTree, allSubsets[minKSpanTreeIndex], minKSpanTreeIndex);
                freeMatrix(minKSpanTree);
                free(minKSpanTree);
            }
            else
            {
                printf("\nNo valid k-spanning tree found!\n");
            }

            printf("Elapsed time: %f seconds\n", elapsed);
            break;
        }
        case 'p':
            printf("\nADJACENCY MATRIX: \n");
            printMatrix(G);
            break;
        case 'Q':
            freeMatrix(G);
            free(G);
            freeSubsets(allSubsets);
            return 0;
        default:
            printf("Unknown command: %c\n", command);
        }
    }
}