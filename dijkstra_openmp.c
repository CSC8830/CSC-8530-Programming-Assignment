#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <omp.h>

#define INF LLONG_MAX

// Flat adjacency list representation for scalability on large graphs
typedef struct {
    int num_nodes;
    int num_edges;
    int *head;      // Size: num_nodes
    int *to;        // Size: 2 * num_edges (undirected)
    int *weight;    // Size: 2 * num_edges
    int *next;      // Size: 2 * num_edges
    int edge_idx;
} Graph;

Graph *create_graph(int num_nodes, int num_edges) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->num_nodes = num_nodes;
    g->num_edges = num_edges;
    g->edge_idx = 0;

    g->head = (int *)malloc(num_nodes * sizeof(int));
    for (int i = 0; i < num_nodes; i++) {
        g->head[i] = -1;
    }

    int capacity = 2 * num_edges;
    g->to = (int *)malloc(capacity * sizeof(int));
    g->weight = (int *)malloc(capacity * sizeof(int));
    g->next = (int *)malloc(capacity * sizeof(int));
    return g;
}

void add_undirected_edge(Graph *g, int u, int v, int w) {
    // u -> v
    g->to[g->edge_idx] = v;
    g->weight[g->edge_idx] = w;
    g->next[g->edge_idx] = g->head[u];
    g->head[u] = g->edge_idx++;

    // v -> u
    g->to[g->edge_idx] = u;
    g->weight[g->edge_idx] = w;
    g->next[g->edge_idx] = g->head[v];
    g->head[v] = g->edge_idx++;
}

void free_graph(Graph *g) {
    free(g->head);
    free(g->to);
    free(g->weight);
    free(g->next);
    free(g);
}

// Sequential Dijkstra's Algorithm (Baseline)
void dijkstra_sequential(const Graph *g, int src, long long *dist) {
    int n = g->num_nodes;
    int *visited = (int *)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[src] = 0;

    for (int count = 0; count < n; count++) {
        long long min_dist = INF;
        int u = -1;

        // 1. Find unvisited vertex with minimum distance
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }

        if (u == -1 || min_dist == INF) {
            break; // Remaining nodes are unreachable
        }

        visited[u] = 1;

        // 2. Relax neighboring edges
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            long long new_dist = dist[u] + g->weight[e];
            if (!visited[v] && new_dist < dist[v]) {
                dist[v] = new_dist;
            }
        }
    }

    free(visited);
}

// Parallel Dijkstra's Algorithm using OpenMP
void dijkstra_parallel(const Graph *g, int src, long long *dist, int num_threads) {
    int n = g->num_nodes;
    int *visited = (int *)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[src] = 0;

    // Shared state across threads inside a single parallel region
    long long global_min = INF;
    int u = -1;
    int done = 0;

    // Buffer to hold neighbors of u for parallel relaxation
    int *neighbors = (int *)malloc(n * sizeof(int));
    int *weights = (int *)malloc(n * sizeof(int));
    int deg = 0;

    omp_set_num_threads(num_threads);

    #pragma omp parallel
    {
        for (int count = 0; count < n; count++) {
            #pragma omp single
            {
                global_min = INF;
                u = -1;
            }

            // 1. Parallel search for the node with the minimum distance
            long long local_min = INF;
            int local_u = -1;

            #pragma omp for nowait
            for (int i = 0; i < n; i++) {
                if (!visited[i] && dist[i] < local_min) {
                    local_min = dist[i];
                    local_u = i;
                }
            }

            #pragma omp critical
            {
                if (local_min < global_min || (local_min == global_min && local_u != -1 && (u == -1 || local_u < u))) {
                    global_min = local_min;
                    u = local_u;
                }
            }

            #pragma omp barrier

            #pragma omp single
            {
                if (u == -1 || global_min == INF) {
                    done = 1;
                } else {
                    visited[u] = 1;
                    // Flatten neighbors of u into contiguous arrays for parallel relaxation
                    deg = 0;
                    for (int e = g->head[u]; e != -1; e = g->next[e]) {
                        neighbors[deg] = g->to[e];
                        weights[deg] = g->weight[e];
                        deg++;
                    }
                }
            }

            if (done) {
                break;
            }

            // 2. Parallel update of neighboring node distances
            #pragma omp for schedule(static)
            for (int j = 0; j < deg; j++) {
                int v = neighbors[j];
                long long new_dist = global_min + weights[j];
                if (!visited[v] && new_dist < dist[v]) {
                    dist[v] = new_dist;
                }
            }
        }
    }

    free(neighbors);
    free(weights);
    free(visited);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 4) {
        fprintf(stderr, "Usage: %s <graph_file> [source_node] [num_threads]\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int src = (argc >= 3) ? atoi(argv[2]) : 0;
    int num_threads = (argc == 4) ? atoi(argv[3]) : omp_get_max_threads();

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening graph file");
        return EXIT_FAILURE;
    }

    int num_nodes, num_edges;
    if (fscanf(file, "%d %d", &num_nodes, &num_edges) != 2) {
        fprintf(stderr, "Error: Invalid graph header.\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    if (src < 0 || src >= num_nodes) {
        fprintf(stderr, "Error: Source node must be between 0 and %d.\n", num_nodes - 1);
        fclose(file);
        return EXIT_FAILURE;
    }

    Graph *g = create_graph(num_nodes, num_edges);
    for (int i = 0; i < num_edges; i++) {
        int u, v, w;
        if (fscanf(file, "%d %d %d", &u, &v, &w) != 3) {
            fprintf(stderr, "Error: Malformed edge at line %d.\n", i + 2);
            free_graph(g);
            fclose(file);
            return EXIT_FAILURE;
        }
        add_undirected_edge(g, u, v, w);
    }
    fclose(file);

    long long *dist_seq = (long long *)malloc(num_nodes * sizeof(long long));
    long long *dist_par = (long long *)malloc(num_nodes * sizeof(long long));

    // Measure Sequential Execution
    double t0 = omp_get_wtime();
    dijkstra_sequential(g, src, dist_seq);
    double seq_time = omp_get_wtime() - t0;

    // Measure Parallel Execution
    double t1 = omp_get_wtime();
    dijkstra_parallel(g, src, dist_par, num_threads);
    double par_time = omp_get_wtime() - t1;

    // Verify correctness
    for (int i = 0; i < num_nodes; i++) {
        if (dist_seq[i] != dist_par[i]) {
            fprintf(stderr, "Mismatch at node %d: seq=%lld, par=%lld\n", i, dist_seq[i], dist_par[i]);
            break;
        }
    }

    // Print required output format (suppress full list for huge benchmark graphs if desired)
    if (num_nodes <= 50) {
        printf("Shortest distances from node %d:\n", src);
        for (int i = 0; i < num_nodes; i++) {
            if (dist_par[i] == INF) {
                printf("Node %d: INF\n", i);
            } else {
                printf("Node %d: %lld\n", i, dist_par[i]);
            }
        }
        printf("\n");
    } else {
        printf("Shortest distances from node %d (first 10 nodes shown):\n", src);
        for (int i = 0; i < 10; i++) {
            if (dist_par[i] == INF) {
                printf("Node %d: INF\n", i);
            } else {
                printf("Node %d: %lld\n", i, dist_par[i]);
            }
        }
        printf("...\n\n");
    }

    printf("--- Performance Summary (%d nodes, %d edges, %d threads) ---\n",
           num_nodes, num_edges, num_threads);
    printf("Sequential Time : %.6f seconds\n", seq_time);
    printf("Parallel Time   : %.6f seconds\n", par_time);
    printf("Speedup         : %.2fx\n", seq_time / par_time);

    free(dist_seq);
    free(dist_par);
    free_graph(g);
    return EXIT_SUCCESS;
}
