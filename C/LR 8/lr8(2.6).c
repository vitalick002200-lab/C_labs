#include <math.h>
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
  int temp_gaps[50];
  int count = 0;
  int p = 1;

  while (1) {
    // Формула Кнута: (3^p - 1) / 2
    int h = (pow(3, p) - 1) / 2;

    if (h >= num)
      break;

    temp_gaps[count++] = h;
    p++;
  }

  // Записуємо у зворотному порядку (від найбільшого до найменшого)
  int i = 0;
  for (int j = count - 1; j >= 0; j--) {
    gaps[i++] = temp_gaps[j];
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