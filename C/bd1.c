//              Варіант лабораторної роботи №27
/*Розробити функцію, яка міняє у заданому символьному рядку всі слова, що
містять вказане буквосполучення (незалежно від регістра літер), на відповідну
до довжини слова кількість символів # . З клавіатури ввести декілька речень.
Використовуючи розроблену функцію, ”заховати“ всі слова з введених речень,
в яких зустрічається задана користувачем комбінація символів.*/

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define SENTENCES 3

// прототипи
int ContainsKeywords(char *word, char *key);
void GetInput(char *buffer, int size);
void CopyLower(char *original, char *copy);
void SuperCoolFunction(char *sub, char *sentence);

// головна функція
int main() {
  char sentence[SENTENCES][200];
  char keyword[20];

  printf("Max amount of sentences: %d\n", SENTENCES);
  for (int i = 0; i < SENTENCES; i++) {      // ми використовуємо бвм для
    printf("Sentence %d: ", i + 1);          // запису речень тому
    GetInput(sentence[i], sizeof(sentence)); // й цикл for для речень
  }

  printf("Enter the keyword: ");
  GetInput(keyword, sizeof(keyword));
  keyword[strlen(keyword) - 1] = '\0'; // нуль знак сам себе не поставить

  for (int i = 0; i < SENTENCES; i++) {
    printf("Result %d: ", i + 1);
    SuperCoolFunction(keyword, sentence[i]);
    printf("\n");
  }

  return 0;
}

// допоміжні функції
void SuperCoolFunction(char *keyword, char *sentence) {
  char *token = strtok(
      sentence, " ,.!?\n"); // всі роздільники що розбивають слова/речення

  while (token != NULL) { // поки не дійшли до кінця

    if (ContainsKeywords(token, keyword)) {
      for (int i = 0; i < strlen(token); i++) {
        printf("#"); // якщо слово наше то замазуємо
      }
    } else {
      printf("%s", token); // якщо слово не наше то просто виписуємо
    }

    printf(" ");
    token = strtok(NULL, " ,.!?\n"); // той самий масив але інше слово
  }
}

void GetInput(char *buffer, int size) {
  fflush(stdout); // без чистки буфера всі вводи програми злипаються воєдино
  fgets(buffer, size, stdin);
}

void CopyLower(char *original, char *copy) {
  int i = 0;
  while (original[i] != '\0') {
    copy[i] = tolower(original[i]);
    i++;
  }
  copy[i] = '\0'; // нуль знак сам себе не поставить
}

int ContainsKeywords(char *word, char *key) {
  char copy[strlen(word) + 1]; // strlen не враховує \0 а ми його потім маємо
                               // поставити тому +1 для \0
  char key_copy[strlen(key) + 1];

  CopyLower(word, copy);
  CopyLower(key, key_copy);

  if (strstr(copy, key_copy) != NULL) { // strstr повертає адрес на знахідку
    return 1; // тому якщо знахідки є (!NULL) повертаємо 1
  } else {
    return 0;
  }
}