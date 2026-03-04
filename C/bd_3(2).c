#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

double calculate_expression(char *format, ...);

int main() {
  printf("Result (4 params): %lf\n",
         calculate_expression("dsdi", 1.2, "32.2", 21.3, 2));

  printf("\nResult (2 params): %lf\n", calculate_expression("sd", "2.3", 6.3));

  return 0;
}

double calculate_expression(char *format, ...) {
  int count = strlen(format);

  if (count % 2 != 0) {
    printf("Error: Number of parameters must be even!\n");
    return DBL_MIN;
  }

  va_list args;
  va_start(args, format);

  double result = 0.0;

  for (int i = 0; i < count; i++) {
    double current_val = 0;

    switch (format[i]) {
    case 'd':
      current_val = va_arg(args, double);
      break;

    case 'i':
      current_val = (double)va_arg(args, int);
      break;

    case 's': {
      char *str = va_arg(args, char *);
      current_val = atof(str);
    } break;

    default:
      printf("\nUnknown format specifier: %c\n", format[i]);
      continue;
    }

    if (i == 0) {
      result = sin(current_val);
    } else if (i % 2) {
      result -= cos(current_val);
    } else {
      result += sin(current_val);
    }
  }

  va_end(args);
  return result;
}