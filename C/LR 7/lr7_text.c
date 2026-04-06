#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_valid_15(char *buffer);
int char_to_int(char c);
char int_to_char(int n);
char *add_15(char *n1, char *n2);

int main() {
  char *codes[40] = {NULL}, buffer[100], *total_sum;
  int amount, count = 0;

  while (printf("How many strings: ") && scanf("%d", &amount)) {
    if (amount > 1 && amount <= 40)
      break;
    printf("Invalid amount (2-40)!\n");
  }

  for (int i = 0; i < amount; i++) {
    printf("#%d: ", i + 1);
    scanf("%99s", buffer);
    if (is_valid_15(buffer)) {
      codes[count] = calloc(strlen(buffer) + 1, 1);
      if (codes[count])
        strcpy(codes[count++], buffer);
    } else
      printf("Invalid (skipped)\n");
  }

  if (count > 0) {
    total_sum = calloc(2, 1);
    total_sum[0] = '0';
    for (int i = 0; i < count; i++) {
      char *temp = add_15(total_sum, codes[i]);
      free(total_sum);
      total_sum = temp;
    }
    printf("\nResult: %s\n", total_sum);
    free(total_sum);
  }

  for (int i = 0; i < count; i++)
    free(codes[i]);
  return 0;
}

int char_to_int(char c) {
  c = toupper(c);

  if (c >= '0' && c <= '9')
    return c - '0';

  if (c >= 'A' && c <= 'E')
    return c - 'A' + 10;

  return -1;
}

char int_to_char(int n) {
  if (n >= 0 && n <= 9)
    return n + '0';

  if (n >= 10 && n <= 14)
    return (n - 10) + 'A';

  return '?';
}

int is_valid_15(char *s) {
  int len = strlen(s);
  if (len < 8 || len > 24)
    return 0;

  for (int i = 0; i < len; i++) {
    if (char_to_int(s[i]) == -1)
      return 0;
  }
  return 1;
}

char *add_15(char *n1, char *n2) {
  int i = strlen(n1) - 1;
  int j = strlen(n2) - 1;
  int max_l;
  int carry = 0;
  int k = 0;

  if (i > j)
    max_l = i + 2;
  else
    max_l = j + 2;

  char *res = calloc((max_l + 1), sizeof(char));
  if (!res)
    return NULL;

  while (i >= 0 || j >= 0 || carry > 0) {
    int sum = carry;
    if (i >= 0)
      sum += char_to_int(n1[i--]);
    if (j >= 0)
      sum += char_to_int(n2[j--]);
    res[k++] = int_to_char(sum % 15);
    carry = sum / 15;
  }

  for (int low = 0, high = k - 1; low < high; low++, high--) {
    char temp = res[low];
    res[low] = res[high];
    res[high] = temp;
  }

  return res;
}