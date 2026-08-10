#include <stdlib.h>
#include <string.h>
#include "graph.h"

CourseGraph* graph_create(void) {
    CourseGraph* g = (CourseGraph*)malloc(sizeof(CourseGraph));
    for (int i = 0; i < GRAPH_MAX_COURSES; i++) {
        g->used[i] = 0;
        g->adjacency[i] = NULL;
    }
    g->course_count = 0;
    return g;
}

int graph_add_course(CourseGraph* g, int course_id, const char* name) {
    if (course_id < 0 || course_id >= GRAPH_MAX_COURSES) return 0;
    strncpy(g->names[course_id], name, COURSE_NAME_LEN - 1);
    g->names[course_id][COURSE_NAME_LEN - 1] = '\0';
    if (!g->used[course_id]) {
        g->used[course_id] = 1;
        g->course_count++;
    }
    return 1;
}

void graph_add_prereq(CourseGraph* g, int course_id, int prereq_id) {
    if (course_id < 0 || course_id >= GRAPH_MAX_COURSES) return;
    if (prereq_id < 0 || prereq_id >= GRAPH_MAX_COURSES) return;
    GraphEdge* edge = (GraphEdge*)malloc(sizeof(GraphEdge));
    edge->to = prereq_id;
    edge->next = g->adjacency[course_id];
    g->adjacency[course_id] = edge;
}

int graph_bfs_chain(CourseGraph* g, int course_id, int* out_ids, int max_results) {
    int visited[GRAPH_MAX_COURSES] = {0};
    int queue[GRAPH_MAX_COURSES];
    int front = 0, rear = 0, count = 0;
    queue[rear++] = course_id;
    visited[course_id] = 1;
    while (front < rear && count < max_results) {
        int cur = queue[front++];
        if (cur != course_id) out_ids[count++] = cur;
        GraphEdge* edge = g->adjacency[cur];
        while (edge) {
            if (!visited[edge->to]) {
                visited[edge->to] = 1;
                queue[rear++] = edge->to;
            }
            edge = edge->next;
        }
    }
    return count;
}

void graph_free(CourseGraph* g) {
    for (int i = 0; i < GRAPH_MAX_COURSES; i++) {
        GraphEdge* cur = g->adjacency[i];
        while (cur) {
            GraphEdge* next = cur->next;
            free(cur);
            cur = next;
        }
    }
    free(g);
}
