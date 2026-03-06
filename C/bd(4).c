#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  char filename[256];

  // Перевірка: чи передали ім'я через командний рядок (Пункт 3 умов)
  if (argc > 1) {
    strcpy(filename, argv[1]);
  } else {
    printf("Введіть ім'я файлу: ");
    fflush(stdout);
    scanf("%255s", filename);
  }

  FILE *f_in = fopen(filename, "r");
  if (f_in == NULL) {
    printf("Помилка: файл %s не знайдено!\n", filename);
    return 1;
  }

  printf("Файл %s успішно відкрито. Починаю обробку...\n", filename);

  // Тут буде логіка обробки

  char out_name[256];
  strcpy(out_name, filename); // Копіюємо оригінальну назву

  char *dot = strrchr(out_name, '.'); // Шукаємо останню крапку
  if (dot != NULL) {
    strcpy(dot, ".cnm"); // Замінюємо .c на .cnm
  } else {
    strcat(out_name, ".cnm"); // Якщо крапки не було, просто додаємо в кінець
  }

  FILE *f_out = fopen(out_name, "w");
  if (f_out == NULL) {
    printf("Помилка створення файлу %s\n", out_name);
    fclose(f_in);
    return 1;
  }
  printf("Створено файл для запису: %s\n", out_name);
  fclose(f_in);
  return 0;
}