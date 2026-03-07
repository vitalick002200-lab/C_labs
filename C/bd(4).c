#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void file_ext(char *input, char *output);
void process_file(FILE *fin, FILE *fout);
int open_file(char *in_name, char *out_name, FILE **fin, FILE **fout);

int main(int argc, char *argv[]) {
  char in_name[256], out_name[256];
  FILE *fin = NULL;
  FILE *fout = NULL;

  // Пункт 3: Перевірка аргументів командного рядка
  if (argc > 1) {
    strcpy(in_name, argv[1]);
  } else {
    printf("Введіть ім'я вхідного файлу: ");
    fflush(stdout);
    scanf("%s", in_name);
  }

  // Пункт 5: Формуємо ім'я результату
  file_ext(in_name, out_name);

  if (!open_file(in_name, out_name, &fin, &fout)) {
    return 1; // Помилка вже виведена всередині функції
  }

  printf("Файли готові до роботи.\n");
  process_file(fin, fout);

  fclose(fin);
  fclose(fout);
  return 0;
}

// 1. Функція для створення імені вихідного файлу (заміна розширення)
void file_ext(char *input, char *output) {
  strcpy(output, input);
  char *dot = strrchr(output, '.');
  if (dot != NULL) {
    strcpy(dot, ".cnm");
  } else {
    strcat(output, ".cnm");
  }
}

// 2. Головна функція обробки вмісту
void process_file(FILE *fin, FILE *fout) {
  int ch;
  int balance = 0;
  int inside_main = 0;
  int main_step = 0;

  while ((ch = fgetc(fin)) != EOF) {
    // Детектор слова main
    if (!inside_main && balance == 0) {
      if (ch == 'm' && main_step == 0)
        main_step = 1;
      else if (ch == 'a' && main_step == 1)
        main_step = 2;
      else if (ch == 'i' && main_step == 2)
        main_step = 3;
      else if (ch == 'n' && main_step == 3)
        main_step = 4;
      else if (ch != ' ' && ch != '\n' && ch != '\t')
        main_step = 0;
    }

    // Пошук початку тіла функції {
    if (main_step == 4 && ch == '{') {
      inside_main = 1;
      balance = 1;
      main_step = 0;
      continue; // Не записуємо першу дужку
    }

    // Логіка вилучення
    if (inside_main) {
      if (ch == '{')
        balance++;
      else if (ch == '}')
        balance--;

      if (balance == 0) {
        inside_main = 0;
      }
    } else {
      fputc(ch, fout); // Копіюємо все, що не в main
    }
  }
}

// Повертає 1, якщо обидва файли відкриті успішно, і 0, якщо сталася помилка
int open_file(char *in_name, char *out_name, FILE **fin, FILE **fout) {
  *fin = fopen(in_name, "r");
  if (*fin == NULL) {
    printf("Помилка: Не вдалося відкрити файл %s\n", in_name);
    return 0;
  }

  *fout = fopen(out_name, "w");
  if (*fout == NULL) {
    printf("Помилка: Не вдалося створити файл %s\n", out_name);
    fclose(*fin); // Закриваємо вже відкритий перший файл
    return 0;
  }

  return 1; // Все добре
}