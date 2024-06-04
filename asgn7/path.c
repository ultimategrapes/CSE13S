#include <stdio.h>
#include "path.h"
#include <stdlib.h>
#include <stdbool.h>

typedef struct path {
	uint32_t total_weight;
	Stack *vertices;
} Path;

Path *path_create(uint32_t capacity){
	Path *p = calloc(1, sizeof(Path));
	p->total_weight = 0;
	p->vertices = stack_create(capacity);
	return p;
}

void path_free(Path **pp){
	(void)pp;
}

uint32_t path_vertices(const Path *p){
	return stack_size(p->vertices);
}

uint32_t path_distance(const Path *p){
	return p->total_weight;
}


