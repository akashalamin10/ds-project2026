#include "searching.h"

int binary_search_roll(Student** sorted_arr, int n, int roll_no) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (sorted_arr[mid]->roll_no == roll_no) return mid;
        if (sorted_arr[mid]->roll_no < roll_no) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int linear_search_id(Student** arr, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (arr[i]->id == id) return i;
    }
    return -1;
}
