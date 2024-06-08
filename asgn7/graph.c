#include "graph.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct graph {
    uint32_t vertices;
    bool directed;
    bool *visited;
    char **names;
    uint32_t **weights;
} Graph;

Graph *graph_create(uint32_t vertices, bool directed) {
    //calloc initializes everything with zeros
    Graph *g = calloc(1, sizeof(Graph));
    g->vertices = vertices;
    g->directed = directed;
    g->visited = (bool *) calloc(vertices, sizeof(bool));
    g->names = (char **) calloc(vertices, sizeof(char *));
    g->weights = (uint32_t **) calloc(vertices, sizeof(g->weights[0]));
    //allocating each row in the adjacency matrix
    for (uint32_t i = 0; i < vertices; ++i) {
        g->weights[i] = (uint32_t *) calloc(vertices, sizeof(g->weights[0][0]));
    }
    return g;
}

void graph_free(Graph **gp) {
    free((*gp)->visited);
    for (uint32_t i = 0; i < (*gp)->vertices; ++i) {
        free((*gp)->names[i]);
        free((*gp)->weights[i]);
    }
    free((*gp)->weights);
    free((*gp)->names);

    free(*gp);
    *gp = NULL;
}

uint32_t graph_vertices(const Graph *g) {
    return g->vertices;
}

void graph_add_edge(Graph *g, uint32_t start, uint32_t end, uint32_t weight) {
    g->weights[start][end] = weight;
    if (!g->directed) {
        g->weights[end][start] = weight;
    }
}

uint32_t graph_get_weight(const Graph *g, uint32_t start, uint32_t end) {
    return g->weights[start][end];
}

void graph_visit_vertex(Graph *g, uint32_t v) {
    g->visited[v] = true;
}

void graph_unvisit_vertex(Graph *g, uint32_t v) {
    g->visited[v] = false;
}

bool graph_visited(const Graph *g, uint32_t v) {
    return g->visited[v];
}

char **graph_get_names(const Graph *g) {
    return g->names;
}

void graph_add_vertex(Graph *g, const char *name, uint32_t v) {
    g->names[v] = malloc(strlen(name) + 1);
    strcpy(g->names[v], name);
}

const char *graph_get_vertex_name(const Graph *g, uint32_t v) {
    return g->names[v];
}

void graph_print(const Graph *g) {
    printf("\n----GRAPH STATS----\n");

    if (g->directed) {
        printf("DIRECTED: true\n");
    } else {
        printf("DIRECTED: false\n");
    }
    printf("VERTICES: %d\n", graph_vertices(g));
    for (uint32_t i = 0; i < g->vertices; i++) {
        if (graph_visited(g, i)) {
            printf("%s VISITED: true\n", g->names[i]);
        } else {
            printf("%s VISITED: false\n", g->names[i]);
        }
    }

    for (uint32_t i = 0; i < g->vertices; i++) {
        printf("ROW %d:\n", i);
        for (uint32_t k = 0; k < g->vertices; k++) {
            printf("	[%d][%d]: %d\n", i, k, graph_get_weight(g, i, k));
        }
    }
}
