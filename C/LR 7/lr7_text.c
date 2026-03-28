#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_valid_15(char *buffer);
int char_to_int(char c);
char int_to_char(int n);

int main() {

  char *codes[40];
  char buffer[100];
  int amount;
  int count = 0;

  for (int i = 0; i < 40; i++)
    codes[i] = NULL;

  while (1) {
    printf("Скільки рядків хочете ввести: ");
    scanf("%d", &amount);
    if (amount > 40) {
      printf("Рядків не може бути більше 40!\n");
    } else if (amount < 0) {
      printf("Кількість рядків має бути додатня!\n");
    } else {
      break;
    }
  }

  for (int i = 0; i < amount; i++) {
    printf("Число #%d\n", i + 1);
    printf("Введіть число у 15-овій системі (від 8 до 24 цифр): ");
    scanf("%s", buffer);

    if (is_valid_15(buffer)) {
      codes[count] = calloc((strlen(buffer) + 1), sizeof(char));

      if (codes[count] != NULL) {
        strcpy(codes[count], buffer);
        count++;
      } else {
        printf("Помилка виділення пам'яті!\n");
        return 0;
      }
    } else {
      printf("Неправильно задане число!\n");
      continue;
    }

    for (int i = 0; count > i; i++)
      free(codes[i]);
  }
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

  for (int i = 0; len > i; i++) {
    if (char_to_int(s[i]) == -1)
      return 0;
  }
  return 1;
}