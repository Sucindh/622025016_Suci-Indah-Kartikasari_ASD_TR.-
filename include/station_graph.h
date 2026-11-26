#ifndef STATION_GRAPH_H
#define STATION_GRAPH_H

#include "common.h"

typedef struct {
    int num_stations;
    char labels[MAX_STATIONS][MAX_NAME];
    int adj[MAX_STATIONS][MAX_STATIONS];
} StationGraph;

void graph_init_default(StationGraph *g);
int graph_load_from_file(StationGraph *g, const char *filename);
int graph_save_to_file(const StationGraph *g, const char *filename);
void graph_display(const StationGraph *g);
void graph_bfs(const StationGraph *g, int start_idx);
void graph_dfs(const StationGraph *g, int start_idx);

#endif
