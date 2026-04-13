#ifndef LR8_H
#define LR8_H

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void create_binary_file(char *filename, int size);
void load_from_file(char *filename, double *data, int n);
double random_double(double min, double max);
int is_sorted(double *data, int n);

int shell_gaps1(int num, int gaps[]);
int shell_gaps3(int num, int gaps[]);
int shell_gaps6(int num, int gaps[]);

void shell_sort(double arr[], int n, int gaps[], int gap_count);
void bubble_sort(double arr[], int n);

#endif