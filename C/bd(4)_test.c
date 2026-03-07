#include <stdio.h>

void test() { printf("main()\n"); }

int main() {
  printf("main{2}\n");
  test();
  return 0;
}
