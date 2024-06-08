#include "path.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct path {
    uint32_t total_weight;
    Stack *vertices;
} Path;

Path *path_create(uint32_t capacity) {
    Path *p = calloc(1, sizeof(Path));
    p->total_weight = 0;
    p->vertices = stack_create(capacity);
    return p;
}

void path_free(Path **pp) {
    stack_free(&(*pp)->vertices);
    (*pp)->vertices = NULL;
    free(*pp);
    *pp = NULL;
}

uint32_t path_vertices(const Path *p) {
    return stack_size(p->vertices);
}

uint32_t path_distance(const Path *p) {
    return p->total_weight;
}

void path_add(Path *p, uint32_t val, const Graph *g) {

    if (stack_size(p->vertices) >= 1) {

        uint32_t previous;
        stack_peek(p->vertices, &previous);
        stack_push(p->vertices, val);
        p->total_weight += graph_get_weight(g, previous, val);
        //printf("ADDED WEIGHT OF [%d][%d]\n", previous,val);
    } else if (!stack_full(p->vertices)) {
        stack_push(p->vertices, val);
    }
}

uint32_t path_remove(Path *p, const Graph *g) {
    uint32_t removed;
    /*
	printf("stack pre remove:\n");
	char **vertex_names1 = graph_get_names(g);
        stack_print(p->vertices, stdout, vertex_names1);
        printf("\n");
	*/

    if (stack_pop(p->vertices, &removed)) {

        /*	
		printf("stack prost remove:\n");
        	stack_print(p->vertices, stdout, vertex_names1);
        	printf("\n");
		*/

        if (stack_size(p->vertices) > 1) {
            uint32_t previous;
            stack_peek(p->vertices, &previous);
            p->total_weight -= graph_get_weight(g, previous, removed);

            //printf("\n---remove---\nremoved vertex: %d weight: %d\n", removed, graph_get_weight(g, previous, removed));
        } else {
            p->total_weight = 0;
        }
        return removed;
    }
    return 0;
}

void path_copy(Path *dst, const Path *src) {
    dst->total_weight = src->total_weight;
    while (!stack_empty(dst->vertices)) {
        uint32_t dummy;
        stack_pop(dst->vertices, &dummy);
    }

    Stack *s = stack_create(stack_size(src->vertices));
    while (!stack_empty(src->vertices)) {
        uint32_t vertex;
        stack_pop(src->vertices, &vertex);
        stack_push(s, vertex);
    }
    while (!stack_empty(s)) {
        uint32_t vertex;
        stack_pop(s, &vertex);
        stack_push(dst->vertices, vertex);
        stack_push(src->vertices, vertex);
    }

    stack_free(&s);
}

void path_print(const Path *p, FILE *f, const Graph *g) {
    fprintf(f, "\n----PATH STATS----\n");
    fprintf(f, "TOTAL WEIGHT: %d\n", p->total_weight);
    fprintf(f, "# OF VERTICES: %d\n", stack_size(p->vertices));
    fprintf(f, "VERTICES: ");
    char **vertex_names = graph_get_names(g);
    stack_print(p->vertices, f, vertex_names);
    fprintf(f, "\n");
}
