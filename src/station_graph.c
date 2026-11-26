#include "station_graph.h"

void graph_init_default(StationGraph *g) {
    g->num_stations = 6;
    snprintf(g->labels[0], MAX_NAME, "Area Penerimaan");
    snprintf(g->labels[1], MAX_NAME, "Meja Cuci Basah");
    snprintf(g->labels[2], MAX_NAME, "Ruang Pengeringan");
    snprintf(g->labels[3], MAX_NAME, "Stasiun Sisir & Bulu");
    snprintf(g->labels[4], MAX_NAME, "Perawatan Kuku & Telinga");
    snprintf(g->labels[5], MAX_NAME, "Area Penyerahan & Kasir");

    for (int i = 0; i < MAX_STATIONS; i++) {
        for (int j = 0; j < MAX_STATIONS; j++) {
            g->adj[i][j] = 0;
        }
    }

    /* Alur stasiun grooming (undirected weighted adjacency matrix) */
    g->adj[0][1] = g->adj[1][0] = 5;
    g->adj[0][4] = g->adj[4][0] = 7;
    g->adj[1][2] = g->adj[2][1] = 15;
    g->adj[2][3] = g->adj[3][2] = 12;
    g->adj[3][5] = g->adj[5][3] = 8;
    g->adj[4][5] = g->adj[5][4] = 10;
}

int graph_load_from_file(StationGraph *g, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return 0;
    }

    int n = 0;
    if (fscanf(fp, "%d\n", &n) != 1 || n <= 0 || n > MAX_STATIONS) {
        fclose(fp);
        return 0;
    }

    g->num_stations = n;
    for (int i = 0; i < n; i++) {
        char line[128];
        if (!fgets(line, sizeof(line), fp)) {
            fclose(fp);
            return 0;
        }
        trim_newline(line);
        snprintf(g->labels[i], MAX_NAME, "%s", line);
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (fscanf(fp, "%d", &g->adj[i][j]) != 1) {
                fclose(fp);
                return 0;
            }
        }
    }

    fclose(fp);
    return 1;
}

int graph_save_to_file(const StationGraph *g, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        return 0;
    }

    fprintf(fp, "%d\n", g->num_stations);
    for (int i = 0; i < g->num_stations; i++) {
        fprintf(fp, "%s\n", g->labels[i]);
    }
    for (int i = 0; i < g->num_stations; i++) {
        for (int j = 0; j < g->num_stations; j++) {
            fprintf(fp, "%d%s", g->adj[i][j], (j == g->num_stations - 1) ? "\n" : " ");
        }
    }

    fclose(fp);
    return 1;
}

void graph_display(const StationGraph *g) {
    printf("\n--- PETA JALUR STASIUN GROOMING (GRAPH) ---\n");
    for (int i = 0; i < g->num_stations; i++) {
        printf("[%d] %s -> terhubung ke: ", i, g->labels[i]);
        int has_edge = 0;
        for (int j = 0; j < g->num_stations; j++) {
            if (g->adj[i][j] > 0) {
                printf("%s (%d mnt), ", g->labels[j], g->adj[i][j]);
                has_edge = 1;
            }
        }
        if (!has_edge) printf("tidak ada");
        printf("\n");
    }
}

void graph_bfs(const StationGraph *g, int start_idx) {
    int visited[MAX_STATIONS] = {0};
    int bfs_queue[MAX_STATIONS];
    int head = 0, tail = 0;

    visited[start_idx] = 1;
    bfs_queue[tail++] = start_idx;

    printf("\n[BFS - Jelajah Level/Jangkauan dari '%s']:\n", g->labels[start_idx]);
    int step = 1;
    while (head < tail) {
        int curr = bfs_queue[head++];
        printf("  %d. [%d] %s\n", step++, curr, g->labels[curr]);
        for (int next = 0; next < g->num_stations; next++) {
            if (g->adj[curr][next] > 0 && !visited[next]) {
                visited[next] = 1;
                bfs_queue[tail++] = next;
            }
        }
    }
}

static void dfs_util(const StationGraph *g, int curr, int visited[], int *step) {
    visited[curr] = 1;
    printf("  %d. [%d] %s\n", (*step)++, curr, g->labels[curr]);
    for (int next = 0; next < g->num_stations; next++) {
        if (g->adj[curr][next] > 0 && !visited[next]) {
            dfs_util(g, next, visited, step);
        }
    }
}

void graph_dfs(const StationGraph *g, int start_idx) {
    int visited[MAX_STATIONS] = {0};
    int step = 1;
    printf("\n[DFS - Penelusuran Alur Mendalam dari '%s']:\n", g->labels[start_idx]);
    dfs_util(g, start_idx, visited, &step);
}
