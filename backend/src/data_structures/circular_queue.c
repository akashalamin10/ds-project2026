#include <stdlib.h>
#include <string.h>
#include "circular_queue.h"

DutyRotation* cq_create(void) {
    DutyRotation* cq = (DutyRotation*)malloc(sizeof(DutyRotation));
    cq->count = 0;
    cq->pointer = 0;
    return cq;
}

int cq_add(DutyRotation* cq, const char* name) {
    if (cq->count >= DUTY_CAPACITY) return 0;
    strncpy(cq->names[cq->count], name, DUTY_NAME_LEN - 1);
    cq->names[cq->count][DUTY_NAME_LEN - 1] = '\0';
    cq->count++;
    return 1;
}

const char* cq_next(DutyRotation* cq) {
    if (cq->count == 0) return NULL;
    const char* name = cq->names[cq->pointer];
    cq->pointer = (cq->pointer + 1) % cq->count;
    return name;
}

void cq_free(DutyRotation* cq) {
    free(cq);
}
