#include <stdio.h>
#include "graph.h"
#include <stdbool.h>
typedef struct graph{
	uint32_t verticies;
	bool directed;
	bool *visted;
	char **names;
	uint32_t **weights;
} Graph;


/*
Graph *graph_create(uint32_t verticies, bool directed){
	//calloc initializes everything with zeros
	Graph *g = calloc(l, sizeof(Graph));
	g->verticies = verticies;
	g->directed = directed;
	g->visited = calloc(vertices, sizeof(bool));
	g->names = calloc(vertices, sizeof(char *));
	g->weights = calloc(vertices, sozeof(g->weights[0]));
	//allocating each row in the adjacency matrix
	for(uint32_t i = 0; i < vertices; ++1){
		g->weights[i] = calloc(vertices, sizeof(g->weights[0][0]));
	}
	return g;
}
*/
