#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char buffer[100];

  FILE *f = fopen("test_file.txt", "r");

  if (!f) {
    printf("Незмогли створити файл!");
    return 1;
  }

  while (fgets(buffer, sizeof(buffer), f)) {
    printf("%s", buffer);
  }

  putc('\n', stdout);
  fclose(f);
  return 0;
}