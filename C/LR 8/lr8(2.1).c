#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double arr[281];

void shell_sort(double arr[], int num, int gaps[], int count_gaps);
double random_double(double min, double max);
int shell_gaps(int num, int gaps[]);

int main() {
  srand(time(NULL));
  int gaps[50];
  int n = sizeof(arr) / sizeof(double);
  int count_gaps = shell_gaps(n, gaps);

  for (int i = 0; i < n; i++)
    arr[i] = random_double(-140, 140);

  shell_sort(arr, n, gaps, count_gaps);

  for (int i = 0; i < n; i++)
    printf("Element #%d: %.2lf\n", i + 1, arr[i]);

  return 0;
}

double random_double(double min, double max) {
  double scale = (double)rand() / RAND_MAX;
  return min + scale * (max - min);
}

int shell_gaps(int num, int gaps[]) {
  int i = 0;
  for (int d = num / 2; d > 0; d /= 2) {
    gaps[i] = d;
    i++;
  }
  return i;
}

void shell_sort(double arr[], int num, int gaps[], int count_gaps) {
  int appropriations = 0;
  int comparisons = 0;
  int increments = 0;
  int other = 0;
  double temp;

  for (int k = 0; k < count_gaps; k++) {
    int d = gaps[k];
    other++;
    comparisons++;

    for (int i = d; i < num; i++) {
      temp = arr[i];
      appropriations++;
      increments++;

      int j;
      for (j = i; j >= d && (arr[j - d] > temp); j -= d) {
        comparisons += 2;
        arr[j] = arr[j - d];
        appropriations++;
        other++;
      }
      arr[j] = temp;
      appropriations++;
    }
  }

  printf("Appropriations: %d\nComparisons: %d\nIncrements: %d\nOther: %d\n",
         appropriations, comparisons, increments, other);
}