#include <stdlib.h>
#include <string.h>
#include "sorting.h"

static void merge_gpa(Student** arr, int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    Student** left = (Student**)malloc(sizeof(Student*) * n1);
    Student** right = (Student**)malloc(sizeof(Student*) * n2);
    for (int i = 0; i < n1; i++) left[i] = arr[l + i];
    for (int j = 0; j < n2; j++) right[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (left[i]->gpa >= right[j]->gpa) arr[k++] = left[i++];
        else arr[k++] = right[j++];
    }
    while (i < n1) arr[k++] = left[i++];
    while (j < n2) arr[k++] = right[j++];
    free(left);
    free(right);
}

static void merge_sort_gpa(Student** arr, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    merge_sort_gpa(arr, l, m);
    merge_sort_gpa(arr, m + 1, r);
    merge_gpa(arr, l, m, r);
}

void sort_by_gpa_desc(Student** arr, int n) {
    if (n > 1) merge_sort_gpa(arr, 0, n - 1);
}

static int partition_name(Student** arr, int low, int high) {
    Student* pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (strcmp(arr[j]->name, pivot->name) <= 0) {
            i++;
            Student* tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
        }
    }
    Student* tmp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = tmp;
    return i + 1;
}

static void quicksort_name(Student** arr, int low, int high) {
    if (low < high) {
        int pi = partition_name(arr, low, high);
        quicksort_name(arr, low, pi - 1);
        quicksort_name(arr, pi + 1, high);
    }
}

void sort_by_name_asc(Student** arr, int n) {
    if (n > 1) quicksort_name(arr, 0, n - 1);
}
