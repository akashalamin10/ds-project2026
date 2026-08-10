#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#define DUTY_CAPACITY 64
#define DUTY_NAME_LEN 64

typedef struct {
    char names[DUTY_CAPACITY][DUTY_NAME_LEN];
    int count;
    int pointer;
} DutyRotation;

DutyRotation* cq_create(void);
int cq_add(DutyRotation* cq, const char* name);
const char* cq_next(DutyRotation* cq);
void cq_free(DutyRotation* cq);

#endif
