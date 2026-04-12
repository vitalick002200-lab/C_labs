#include "lr8.h"

int main() {
  srand(time(NULL));
  int sizes[] = {100, 1000, 10000, 50000};
  int gaps[500];
  char *filename = "lr8.bin";

  create_binary_file(filename, 50000);

  for (int i = 0; i < 4; i++) {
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

    free(data);
    printf("-------------------------------------------------------------------"
           "--------------"
           "\n");
  }
  system("pause > nul");
  return 0;
}