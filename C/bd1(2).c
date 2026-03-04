// територія чата гапата
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// Пункт 7: Прототип функції обов'язково вгорі
int ContainsKeywords(char *word, char *key);

int main() {
  char sentence[200];
  char sub[20];

  // Введення ключового слова
  printf("Enter the keyword: ");
  fflush(stdout);
  fgets(sub, sizeof(sub), stdin);

  // Прибираємо \n в кінці ключового слова
  sub[strlen(sub - 1)] = '\0';

  printf("Enter sentences (press Enter on an empty line to finish):\n");
  fflush(stdout);

  while (fgets(sentence, sizeof(sentence), stdin) != NULL) {

    // Якщо рядок порожній (тільки Enter) — зупиняємо програму
    if (sentence[0] == '\n')
      break;

    // Розбиваємо поточне речення на слова
    char *token = strtok(sentence, " ,.!?\n");
    while (token != NULL) {

      if (ContainsKeywords(token, sub)) {
        // Виводимо решітки замість слова
        for (int i = 0; i < (int)strlen(token); i++) {
          printf("#");
        }
      } else {
        // Виводимо слово як воно є
        printf("%s", token);
      }

      printf(" "); // Пробіл між словами
      token = strtok(NULL, " ,.!?\n");
    }

    printf("\n"); // Новий рядок після кожного речення
    fflush(stdout);
  }

  return 0;
}

// Пункт 7: Реалізація функції під main()
int ContainsKeywords(char *word, char *key) {
  int i;

  char copy[200];
  char key_copy[20];

  // Переводимо слово в нижній регістр
  for (i = 0; word[i] != '\0'; i++) {
    copy[i] = (char)tolower(word[i]);
  }
  copy[i] = '\0';

  // Переводимо ключ в нижній регістр
  for (i = 0; key[i] != '\0'; i++) {
    key_copy[i] = (char)tolower(key[i]);
  }
  key_copy[i] = '\0';

  // Перевіряємо, чи є ключ у слові
  if (strstr(copy, key_copy) != NULL) {
    return 1;
  } else {
    return 0;
  }
}