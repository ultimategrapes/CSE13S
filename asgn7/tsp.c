#include "graph.h"
#include "path.h"
#include "stack.h"
#include "vertices.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
void dfs(Graph *g, uint32_t vertex, Path *p);
void dfs_graph(Graph *g);
void argumentpoint(bool d);
void noargumentpoint(void);

char *param;
uint32_t vertices = 0;
bool d = false;
bool o = false;
char *outputfilenn;
FILE *fout;
int main(int argc, char **argv) {

    param = argv[argc - 1];
    /*printf("ARGC: %d\n", argc);
	printf("ARGV: %s     %s\n", argv[0], argv[argc - 1]);
	
		
	char *filename1 = argv[argc - 1];
	FILE *f1 = fopen(filename1, "r");	
   	if (f1 == NULL){
	       return 0;
      	}
	unsigned n1 = 0;
	printf("%d\n", (fscanf(f1, "%u\n", &n1)));
	*/

    int opt;
    bool i = false;
    bool h = false;
    int optinputs = 0;
    while ((opt = getopt(argc, argv, "o:dhi:")) != -1) {
        if (opt == 'i') {
            i = true;
            //printf("OPTARG IS %s\n", optarg);
            param = optarg;
            optinputs++;
        }
        if (opt == 'o') {
            o = true;
            //printf("OPTARG IS %s\n", optarg);
            outputfilenn = optarg;
            fout = fopen(outputfilenn, "w");
            optinputs++;
        }
        if (opt == 'd') {
            d = true;
            optinputs++;
        }
        if (opt == 'h') {
            h = true;
            optinputs++;
            printf("Usage: tsp [options]\n\n-i infile    Specify the input file path containing "
                   "the cities and edges\n             of a graph. If not specified, the default "
                   "input should be\n             set as stdin.\n\n-o outfile   Specify the output "
                   "file path to print to. If not specified,\n             the default output "
                   "should be set as stdout.\n\n-d           Specifies the graph to be "
                   "directed.\n\n-h           Prints out a help message describing the purpose of "
                   "the\n             graph and the command-line options it accepts, exiting the\n "
                   "            program afterwards.\n");
            exit(1);
        }
    }
    //n holds the amount of vertices
    if (h) {
        printf("help\n");
    }
    if (i) {
        argumentpoint(d);
    } else {
        noargumentpoint();
    }

    return 0;
}

void argumentpoint(bool d) {
    char *filename = param;
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        exit(1);
    }
    uint32_t n = 0;
    if ((fscanf(f, "%u\n", &n)) == 1) {
        vertices = n;
    }
    Graph *g = graph_create(vertices, d);
    if (graph_vertices(g) == 0) {
        if (true) {
            fprintf(stderr, "tsp:  error reading number of vertices\n");
        } else {
            //printf("tsp:  error reading number of vertices\n");
        }
        return;
    }

    for (uint32_t i = 0; i < vertices; i++) {
        char name[1024];
        fgets(name, sizeof(name), f);
        graph_add_vertex(g, name, i);
    }

    uint32_t start;
    uint32_t end;
    uint32_t weight;

    uint32_t edges;
    uint32_t added_edges = 0;
    fscanf(f, "%d\n", &edges);
    if (edges == 0) {
        if (true) {
            fprintf(stderr, "tsp:  must provide number of edges\n");
        } else {
            printf("tsp:  must provide number of edges\n");
        }
        return;
    }
    for (uint32_t i = 0; i < edges; i++) {
        fscanf(f, "%d %d %d\n", &start, &end, &weight);
        graph_add_edge(g, start, end, weight);
        added_edges++;
    }
    if (added_edges < graph_vertices(g)) {
        if (d) {
            if (o) {
                fprintf(fout, "No path found! Alissa is lost!\n");
                return;
            } else {
                printf("No path found! Alissa is lost!\n");
                return;
            }
        }
    }
    //Stack *numpaths = stack_create(vertices);
    dfs_graph(g);

    //graph_print(g);
    graph_free(&g);
    fclose(f);
    if (o) {
        fclose(fout);
    }
}

void noargumentpoint(void) {
    uint32_t n = 0;
    if (1 == (scanf("%u\n", &n))) {
        vertices = n;
    }
    Graph *g = graph_create(vertices, d);
    if (graph_vertices(g) == 0) {
        if (true) {
            fprintf(stderr, "tsp:  error reading number of vertices\n");
        } else {
            printf("tsp:  error reading number of vertices\n");
        }
        return;
    }
    for (uint32_t i = 0; i < vertices; i++) {
        char name[1024];
        fgets(name, sizeof(name), stdin);
        graph_add_vertex(g, name, i);
    }
    uint32_t start;
    uint32_t end;
    uint32_t weight;

    uint32_t edges;
    uint32_t added_edges = 0;
    scanf("%d\n", &edges);
    if (edges == 0) {
        if (true) {
            fprintf(stderr, "tsp:  must provide number of edges\n");
        } else {
            printf("tsp:  must provide number of edges\n");
        }
        return;
    }
    for (uint32_t i = 0; i < edges; i++) {
        scanf("%d %d %d\n", &start, &end, &weight);
        graph_add_edge(g, start, end, weight);
        added_edges++;
    }
    if (added_edges < graph_vertices(g)) {
        if (o) {
            fprintf(fout, "No path found! Alissa is lost!\n");
            return;
        } else {
            printf("No path found! Alissa is lost!\n");
            return;
        }
    }
    //Stack *numpaths = stack_create(vertices);
    dfs_graph(g);
    //graph_print(g);
    graph_free(&g);

    if (o) {
        fclose(fout);
    }
}
void dfs_graph(Graph *g) {
    if (graph_get_weight(g, graph_vertices(g) - 1, 0) == 0) {
        if (o) {
            fprintf(fout, "No path found! Alissa is lost!\n");
            return;
        } else {
            printf("No path found! Alissa is lost!\n");
            return;
        }
    }
    Path *p = path_create(graph_vertices(g));
    if (o) {
        fprintf(fout, "Alissa starts at:\n");
    } else {
        printf("Alissa starts at:\n");
    }

    for (uint32_t i = 0; i < graph_vertices(g); i++) {
        if (!graph_visited(g, i)) {
            //printf("\n---DFS AT %d---\n", i);
            dfs(g, i, p);
        }
    }
    path_add(p, 0, g);
    char **names = graph_get_names(g);
    if (o) {
        fprintf(fout, "%s", names[0]);
        fprintf(fout, "Total Distance: %d\n", path_distance(p));
    } else {
        printf("%s", names[0]);
        printf("Total Distance: %d\n", path_distance(p));
    }

    //path_print(p, stdout, g);
    path_free(&p);
}

void dfs(Graph *g, uint32_t vertex, Path *p) {
    graph_visit_vertex(g, vertex);
    char **names = graph_get_names(g);
    if (o) {
        fprintf(fout, "%s", names[vertex]);
    } else {
        printf("%s", names[vertex]);
    }

    path_add(p, vertex, g);
    /*
	printf("ADDING %d TO PATH\n", vertex);
	printf("PATH NOW CONTAINS:");
	path_print(p, stdout, g);
	printf("\n");
	*/
    for (uint32_t i = 0; i < graph_vertices(g); i++) {
        if (graph_get_weight(g, vertex, i) != 0 && !graph_visited(g, i)) {

            dfs(g, i, p);
        }
    }
}
