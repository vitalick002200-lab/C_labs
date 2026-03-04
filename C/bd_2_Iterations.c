#include <stdio.h>

int Decomposition(int n, int k);
void NumInput(int *num, int LimitLow, int LimitHigh, char *prompt, char *NK);

int main() {
  int NaturalNum, AmountDecomp, Loops;
  do {
    printf(
        "Enter the amount of iteration this program will do (N >= 1): "); // пункт
                                                                          // 5
    fflush(stdout);
    if (scanf("%d", &Loops) != 1) {
      printf("Please enter a number!\n");
      while (getchar() != '\n')
        ;
      continue;
    } else if (Loops <= 0) {
      printf("Number of iteration must be bigger than 0!\n");
      continue;
    }
    break;
  } while (1);

  for (int i = 0; i < Loops; i++) {
    NumInput(&NaturalNum, 10, 100, "Enter the natural number", "N");
    NumInput(&AmountDecomp, 2, 5, "Enter the amount of decompilations", "K");

    int result = Decomposition(NaturalNum, AmountDecomp);
    printf("Amount of unique decomposition: %d\n", result);
  }
  return 0;
}

void NumInput(int *num, int LimitLow, int LimitHigh, char *prompt, char *NK) {
  do {

    printf("%s (%d <= %s <= %d): ", prompt, LimitLow, NK, LimitHigh);
    fflush(stdout);

    if (scanf("%d", num) != 1) {
      printf("Enter a number!\n");
      while (getchar() != '\n')
        ;
      continue;
    }

    if (*num < LimitLow || *num > LimitHigh) {
      printf("Incorrect value!\n");
    }

  } while (*num < LimitLow || *num > LimitHigh);
}

int Decomposition(int n, int k) {
  int count = 0;

  if (k == 2) {
    for (int i = 1; i <= n / 2; i++) {
      count++; 
    }
  }
  else if (k == 3) {
    int count = 0;
    for (int i = 1; i <= n; i++) {
      for (int j = 1; j <= n; j++) {
        for (int l = 1; l <= n; l++) {
          if (i + j + l == n && i <= j && j <= l) {
            count++;
          }
        }
      }
    }
  }

  else if (k == 4) {
    for (int i = 1; i <= n / 4; i++) {
      for (int j = i; j <= (n - i) / 3; j++) {
        for (int l = j; l <= (n - i - j) / 2; l++) {
          count++; 
        }
      }
    }
  }

  else if (k == 5) {
    for (int i = 1; i <= n / 2; i++) {
      for (int j = i; j <= (n - i) / 3; j++) {
        for (int l = j; l <= (n - i - j) / 4; l++) {
          for (int m = l; m <= (n - i - j - l) / 5; m++) {
            count++; 
          }
        }
      }
    }
  }

  return count;
}