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

int main() {
  srand(time(NULL));
  int sizes[] = {100, 1000, 10000, 50000, 100000};
  int gaps[500];
  char *filename = "lr8.bin";

  create_binary_file(filename, 100000);

  for (int i = 0; i < 5; i++) {
    int n = sizes[i];
    double *data = malloc(n * sizeof(double));
    if (!data)
      continue;

    printf("Amount of numbers to sort: %d\n", sizes[i]);

    load_from_file(filename, data, n);
    int count = shell_gaps1(n, gaps);
    printf("Shell formula 1: ");
    shell_sort(data, n, gaps, count);

    load_from_file(filename, data, n);
    count = shell_gaps3(n, gaps);
    printf("Shell formula 3: ");
    shell_sort(data, n, gaps, count);

    load_from_file(filename, data, n);
    count = shell_gaps6(n, gaps);
    printf("Shell formula 6: ");
    shell_sort(data, n, gaps, count);

    load_from_file(filename, data, n);
    printf("Bubble sort: ");
    bubble_sort(data, n);

    printf("-------------------------------------------------------------------"
           "--------------"
           "\n");

    free(data);
  }
  return 0;
}

int shell_gaps3(int num, int gaps[]) {
  int count = 0;
  for (long long p2 = 1; p2 < num; p2 *= 2) {
    for (long long p23 = p2; p23 < num; p23 *= 3) {
      gaps[count++] = (int)p23;
    }
  }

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

int shell_gaps6(int num, int gaps[]) {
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

int is_sorted(double *data, int n) {
  for (int i = 0; i < n - 1; i++) {
    if (data[i] > data[i + 1])
      return 0;
  }
  return 1;
}

void shell_sort(double arr[], int n, int gaps[], int gap_count) {
  long long appropriations = 0, comparisons = 0;
  clock_t start = clock();

  for (int k = 0; k < gap_count; k++) {
    int d = gaps[k];
    for (int i = d; i < n; i++) {
      double temp = arr[i];
      appropriations++;
      int j = i;
      while (j >= d && arr[j - d] > temp) {
        comparisons++;
        arr[j] = arr[j - d];
        appropriations++;
        j -= d;
      }
      if (j >= d)
        comparisons++;
      arr[j] = temp;
      appropriations++;
    }
  }

  clock_t end = clock();
  double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

  printf("Time: %5.4fs | Comp: %10lld | Appr: %10lld | Sorted: %s\n",
         time_spent, comparisons, appropriations,
         is_sorted(arr, n) ? "Yes" : "No");
}

void bubble_sort(double arr[], int n) {
  long long appropriations = 0;
  long long comparisons = 0;
  long long increments = 0;
  long long other = 0;
  double temp;

  clock_t start = clock();

  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      comparisons++;
      if (arr[j] > arr[j + 1]) {
        temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
        appropriations += 3;
      }
    }
  }
  appropriations += 2;

  clock_t end = clock();
  double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

  printf("    Time: %.4fs | Comp: %10lld | Appr: %10lld | Sorted: %s\n",
         time_spent, comparisons, appropriations,
         is_sorted(arr, n) ? "Yes" : "No");
}

int shell_gaps1(int num, int gaps[]) {
  int i = 0;
  for (int d = num / 2; d > 0; d /= 2) {
    gaps[i++] = d;
  }
  return i;
}

void create_binary_file(char *filename, int size) {
  FILE *f = fopen(filename, "wb");
  if (!f)
    return;
  for (int i = 0; i < size; i++) {
    double val = random_double(-140.0, 140.0);
    fwrite(&val, sizeof(double), 1, f);
  }
  fclose(f);
}

void load_from_file(char *filename, double *data, int n) {
  FILE *f = fopen(filename, "rb");
  if (!f)
    return;
  fread(data, sizeof(double), n, f);
  fclose(f);
}

double random_double(double min, double max) {
  double scale = (double)rand() / RAND_MAX;
  return min + scale * (max - min);
}