#ifndef SEARCHING_H
#define SEARCHING_H

#include "../models/student.h"

int binary_search_roll(Student** sorted_arr, int n, int roll_no);
int linear_search_id(Student** arr, int n, int id);

#endif
