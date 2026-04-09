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
  int count = 0;

  // Перебираємо всі 2^c < num
  for (long long p2 = 1; p2 < num; p2 *= 2) {
    // Для кожного 2^c перебираємо 3^d, поки їх добуток < num
    for (long long p23 = p2; p23 < num; p23 *= 3) {
      gaps[count++] = (int)p23;
    }
  }

  // Тепер масив gaps треба відсортувати за спаданням!
  // Можна використати твою ж функцію bubble_sort (тільки для int)
  // або просто простенький цикл, бо кроків буде небагато.
  for (int i = 0; i < count - 1; i++) {
    for (int j = 0; j < count - i - 1; j++) {
      if (gaps[j] < gaps[j + 1]) {
        int temp = gaps[j];
        gaps[j] = gaps[j + 1];
        gaps[j + 1] = temp;
      }
    }
  }
  return count;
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