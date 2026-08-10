#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "store.h"
#include "services/firestore_client.h"

static Store* g_store_instance = NULL;

Store* store_get_instance(void) {
    return g_store_instance;
}

void store_set_instance(Store* store) {
    g_store_instance = store;
}

Store* store_create(void) {
    Store* store = (Store*)malloc(sizeof(Store));
    store->by_id = ht_create();
    store->by_roll = NULL;
    store->enrollment = ll_create();
    store->attendance = dl_create();
    store->undo = stack_create();
    store->admissions = queue_create();
    store->duty = cq_create();
    store->names = trie_create();
    store->courses = graph_create();
    store->next_student_id = 1;
    store->next_applicant_id = 1;
    return store;
}

static void insert_existing_student(Store* store, Student* s) {
    ht_insert(store->by_id, s);
    store->by_roll = bst_insert(store->by_roll, s);
    ll_push_back(store->enrollment, s);
    trie_insert(store->names, s->name, s->id);
    if (s->id >= store->next_student_id) {
        store->next_student_id = s->id + 1;
    }
}

Student* store_add_student(Store* store, int roll_no, const char* name, const char* department, double gpa, int push_undo) {
    int id = store->next_student_id++;
    Student* s = student_create(id, roll_no, name, department, gpa);
    ht_insert(store->by_id, s);
    store->by_roll = bst_insert(store->by_roll, s);
    ll_push_back(store->enrollment, s);
    trie_insert(store->names, name, id);
    if (push_undo) {
        stack_push(store->undo, ACTION_ADD, student_clone(s));
    }
    if (firestore_is_enabled()) {
        firestore_upsert_student(s);
    }
    return s;
}

int store_delete_student(Store* store, int id, int push_undo) {
    Student* s = ht_get(store->by_id, id);
    if (!s) return 0;
    Student* snapshot = push_undo ? student_clone(s) : NULL;
    store->by_roll = bst_delete(store->by_roll, s->roll_no);
    ll_remove_by_id(store->enrollment, id);
    ht_remove(store->by_id, id);
    if (push_undo) {
        stack_push(store->undo, ACTION_DELETE, snapshot);
    }
    if (firestore_is_enabled()) {
        firestore_delete_student(id);
    }
    return 1;
}

int store_undo(Store* store, char* message, int message_len) {
    StackNode* node = stack_pop(store->undo);
    if (!node) {
        snprintf(message, message_len, "nothing to undo");
        return 0;
    }
    if (node->action_type == ACTION_ADD) {
        store_delete_student(store, node->snapshot->id, 0);
        snprintf(message, message_len, "undid add of %s", node->snapshot->name);
    } else if (node->action_type == ACTION_DELETE) {
        Student* s = node->snapshot;
        Student* restored = student_create(s->id, s->roll_no, s->name, s->department, s->gpa);
        restored->attendance_present = s->attendance_present;
        restored->attendance_total = s->attendance_total;
        ht_insert(store->by_id, restored);
        store->by_roll = bst_insert(store->by_roll, restored);
        ll_push_back(store->enrollment, restored);
        trie_insert(store->names, restored->name, restored->id);
        if (firestore_is_enabled()) {
            firestore_upsert_student(restored);
        }
        snprintf(message, message_len, "restored %s", restored->name);
    }
    student_free(node->snapshot);
    free(node);
    return 1;
}

static void seed_courses_and_duty(Store* store) {
    graph_add_course(store->courses, 1, "Data Structures");
    graph_add_course(store->courses, 2, "Algorithms");
    graph_add_course(store->courses, 3, "Discrete Math");
    graph_add_course(store->courses, 4, "Operating Systems");
    graph_add_course(store->courses, 5, "Computer Architecture");
    graph_add_prereq(store->courses, 2, 1);
    graph_add_prereq(store->courses, 1, 3);
    graph_add_prereq(store->courses, 4, 5);
    graph_add_prereq(store->courses, 4, 1);
    cq_add(store->duty, "Dr. Rahman");
    cq_add(store->duty, "Dr. Chowdhury");
    cq_add(store->duty, "Dr. Islam");
}

static void seed_default_students(Store* store) {
    store_add_student(store, 101, "Ayesha Karim", "CSE", 3.85, 0);
    store_add_student(store, 102, "Tanvir Ahmed", "EEE", 3.42, 0);
    store_add_student(store, 103, "Nusrat Jahan", "CSE", 3.91, 0);
    store_add_student(store, 104, "Rakib Hasan", "BBA", 3.10, 0);
    dl_append(store->attendance, 1, "2026-01-05", 1);
    dl_append(store->attendance, 1, "2026-01-06", 1);
    dl_append(store->attendance, 1, "2026-01-07", 0);
}

void store_seed(Store* store) {
    seed_courses_and_duty(store);
    seed_default_students(store);
}

void store_load(Store* store) {
    seed_courses_and_duty(store);

    if (!firestore_is_enabled()) {
        printf("PERSISTENCE :: disabled, using in-memory seed data only\n");
        seed_default_students(store);
        return;
    }

    Student** loaded = NULL;
    int count = 0;
    int ok = firestore_list_students(&loaded, &count);

    if (!ok) {
        printf("PERSISTENCE :: Firestore unreachable, falling back to seed data\n");
        seed_default_students(store);
        return;
    }

    if (count == 0) {
        printf("PERSISTENCE :: Firestore empty, seeding default students\n");
        seed_default_students(store);
        free(loaded);
        return;
    }

    printf("PERSISTENCE :: loaded %d student(s) from Firestore\n", count);
    for (int i = 0; i < count; i++) {
        insert_existing_student(store, loaded[i]);
    }
    free(loaded);
}
