#ifndef QUEUE_H
#define QUEUE_H

#define APPLICANT_NAME_LEN 64

typedef struct QNode {
    int applicant_id;
    char name[APPLICANT_NAME_LEN];
    char department[32];
    double gpa;
    struct QNode* next;
} QNode;

typedef struct {
    QNode* front;
    QNode* rear;
    int size;
} AdmissionQueue;

AdmissionQueue* queue_create(void);
void queue_enqueue(AdmissionQueue* q, int applicant_id, const char* name, const char* department, double gpa);
QNode* queue_dequeue(AdmissionQueue* q);
void queue_free(AdmissionQueue* q);

#endif
