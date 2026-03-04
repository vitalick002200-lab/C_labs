#include <stdio.h>

int main() {
  char a[100];
  fgets(a, sizeof(a), stdin);
  return 0;
}