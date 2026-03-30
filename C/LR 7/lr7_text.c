#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_valid_15(char *buffer);
int char_to_int(char c);
char int_to_char(int n);
char *add_15(char *n1, char *n2);

int main() {
  while (1) {

    char *codes[40];
    char buffer[100];
    int amount;
    int count = 0;

    for (int i = 0; i < 40; i++)
      codes[i] = NULL;

    while (1) {
      printf("How many strings do you want to enter: ");
      if (scanf("%d", &amount) != 1)
        return 1;
      if (amount > 40)
        printf("Amount cannot exceed 40!\n");
      else if (amount < 2)
        printf("Amount must be greater than 1!\n");
      else
        break;
    }

    for (int i = 0; i < amount; i++) {
      printf("Number #%d: ", i + 1);
      scanf("%s", buffer);

      if (is_valid_15(buffer)) {
        codes[count] = calloc((strlen(buffer) + 1), sizeof(char));
        if (codes[count] != NULL) {
          strcpy(codes[count], buffer);
          count++;
        }
      } else {
        printf("Invalid number! (skipped)\n");
      }
    }

    if (count > 0) {
      char *total_sum = calloc(2, sizeof(char));
      total_sum[0] = '0';

      for (int i = 0; i < count; i++) {
        char *temp_sum = add_15(total_sum, codes[i]);
        free(total_sum);
        total_sum = temp_sum;
      }

      printf("\nAddition result: %s\n", total_sum);
      free(total_sum);
    }

    for (int i = 0; i < count; i++) {
      free(codes[i]);
    }
  }
  return 0;
}

int char_to_int(char c) {
  switch (toupper(c)) {
  case '0':
    return 0;
  case '1':
    return 1;
  case '2':
    return 2;
  case '3':
    return 3;
  case '4':
    return 4;
  case '5':
    return 5;
  case '6':
    return 6;
  case '7':
    return 7;
  case '8':
    return 8;
  case '9':
    return 9;
  case 'A':
    return 10;
  case 'B':
    return 11;
  case 'C':
    return 12;
  case 'D':
    return 13;
  case 'E':
    return 14;
  default:
    return -1;
  }
}

char int_to_char(int n) {
  switch (n) {
  case 0:
    return '0';
  case 1:
    return '1';
  case 2:
    return '2';
  case 3:
    return '3';
  case 4:
    return '4';
  case 5:
    return '5';
  case 6:
    return '6';
  case 7:
    return '7';
  case 8:
    return '8';
  case 9:
    return '9';
  case 10:
    return 'A';
  case 11:
    return 'B';
  case 12:
    return 'C';
  case 13:
    return 'D';
  case 14:
    return 'E';
  default:
    return '?';
  }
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