#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>

double calculate_expression(int count, ...);

int main() {
  printf("Result 1 (4 params): %lf\n",
         calculate_expression(4, 2.0, 2.0, 1.5, 2.3));

  double err = calculate_expression(3, 1.0, 2.0, 3.0);
  if (err == DBL_MIN) {
    printf("Function returned DBL_MIN.\n");
  }

  return 0;
}

double calculate_expression(int count, ...) {
  if (count % 2 != 0) {
    printf("\nError: Number of parameters must be even!\n");
    return DBL_MIN;
  }

  va_list args;
  va_start(args, count);

  double result = 0;

  for (int i = 0; i < count; i++) {
    double x = va_arg(args, double);

    if (i == 0) {
      result = sin(x);
    } else if (i % 2) {
      result -= cos(x);
    } else {
      result += sin(x);
    }
  }

  va_end(args);
  return result;
}