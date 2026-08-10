#ifndef GRAPH_H
#define GRAPH_H

#define GRAPH_MAX_COURSES 128
#define COURSE_NAME_LEN 48

typedef struct GraphEdge {
    int to;
    struct GraphEdge* next;
} GraphEdge;

typedef struct {
    char names[GRAPH_MAX_COURSES][COURSE_NAME_LEN];
    int used[GRAPH_MAX_COURSES];
    GraphEdge* adjacency[GRAPH_MAX_COURSES];
    int course_count;
} CourseGraph;

CourseGraph* graph_create(void);
int graph_add_course(CourseGraph* g, int course_id, const char* name);
void graph_add_prereq(CourseGraph* g, int course_id, int prereq_id);
int graph_bfs_chain(CourseGraph* g, int course_id, int* out_ids, int max_results);
void graph_free(CourseGraph* g);

#endif
