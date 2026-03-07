#include <stdio.h>

void test() { printf("main()\n"); }

int main() {
  printf("main{2}\n");
  test();
  return 0;
}

void test2() {
  printf(
      "just to test if the program will copy text outside the main's body\n");
}
