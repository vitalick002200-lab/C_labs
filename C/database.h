#ifndef DATABASE_H
#define DATABASE_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 20

typedef struct {
  char group_name[MAX_NAME];
  int students_count;
  double avg_rating;
} student_group;

extern char db_name[50];

void create_db();
void print_db();
void add_record();
void search_db();
void delete_record();
void sort_db();
void calc_course();
void check_insert();
void print_group_row();

#endif