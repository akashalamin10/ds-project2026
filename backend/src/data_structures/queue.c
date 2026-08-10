#include <stdlib.h>
#include <string.h>
#include "queue.h"

AdmissionQueue* queue_create(void) {
    AdmissionQueue* q = (AdmissionQueue*)malloc(sizeof(AdmissionQueue));
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

void queue_enqueue(AdmissionQueue* q, int applicant_id, const char* name, const char* department, double gpa) {
    QNode* node = (QNode*)malloc(sizeof(QNode));
    node->applicant_id = applicant_id;
    strncpy(node->name, name, APPLICANT_NAME_LEN - 1);
    node->name[APPLICANT_NAME_LEN - 1] = '\0';
    strncpy(node->department, department, 31);
    node->department[31] = '\0';
    node->gpa = gpa;
    node->next = NULL;
    if (q->rear) q->rear->next = node;
    else q->front = node;
    q->rear = node;
    q->size++;
}

QNode* queue_dequeue(AdmissionQueue* q) {
    if (!q->front) return NULL;
    QNode* node = q->front;
    q->front = node->next;
    if (!q->front) q->rear = NULL;
    q->size--;
    return node;
}

void queue_free(AdmissionQueue* q) {
    QNode* cur = q->front;
    while (cur) {
        QNode* next = cur->next;
        free(cur);
        cur = next;
    }
    free(q);
}
