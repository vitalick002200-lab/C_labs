#include <stdio.h>

int decomposition(int target, int k, int min_val, int depth); // point 6
void num_input(int *num, int limit_low, int limit_high, char *prompt, char *NK);

int main() {
  int natural_num, amount_decomp, loops;

  num_input(&loops, 1, 1000, "Enter the amount of iterations", "L");

  for (int i = 0; i < loops; i++) {
    num_input(&natural_num, 10, 100, "Enter the natural number", "N");
    num_input(&amount_decomp, 2, 5, "Enter the amount of decompilations", "K");

    int result = decomposition(natural_num, amount_decomp, 1, 0);
    printf("Amount of unique decomposition: %d\n", result);
  }
  return 0;
}

void num_input(int *num, int limit_low, int limit_high, char *prompt, char *NK) {
  while (1) {
    printf("%s (%d <= %s <= %d): ", prompt, limit_low, NK, limit_high);
    fflush(stdout);

    if (scanf("%d", num) != 1) {
      printf("Error: Input must be a number!\n");
      while (getchar() != '\n');
      continue;
    }

    if (*num >= limit_low && *num <= limit_high) {
      break;
    }
    printf("Error: %d is out of range [%d, %d]!\n", *num, limit_low, limit_high);
  }
}

int decomposition(int target, int k, int min_val, int depth) { // point 6
  printf("Depth %d: target = %d, k = %d, min = %d\n", depth, target, k,
        min_val); // point 9

  if (k == 1) {
    return ((target >= min_val) ? 1 : 0);
  }

  int count = 0;
  for (int i = min_val; i <= target; i++) {
    count += decomposition(target - i, k - 1, i, depth + 1);
  }
  return count;
}