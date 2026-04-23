#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

typedef struct inform {
  int translated;
  char base_20[MAX];
} inform;

typedef struct list_elem {
  inform inform;
  struct list_elem *next;
} LEL;

typedef struct DLEL {
  long decimal_val;
  char base_20[MAX];
  struct DLEL *next;
  struct DLEL *prev;
} DLEL;

void FormList();
LEL *AddElem(LEL *last);
void PrintList();
void FreeAll();
long char_to_int20(char c[]);
void FilterList();
void MoveAndSort();
void PrintCircular();

DLEL *circular_list = NULL;
LEL *list = NULL;
static int num = 1;

int main() {
  FormList();
  FilterList();
  PrintList();
  MoveAndSort();
  PrintCircular();
  FreeAll();
  return 0;
}

LEL *AddElem(LEL *last) {
  LEL *pel;

  pel = malloc(sizeof(LEL));
  if (pel == 0) {
    printf("Недостатньо пам'яті для виділення!");
    return NULL;
  }

  printf("#%d елемент\nЧисло в 20-ій системі числення (до 7 символів): ", num);
  scanf("%s", pel->inform.base_20);

  if (strcmp(pel->inform.base_20, "0") == 0) {
    free(pel);
    return NULL;
  }

  pel->next = NULL;
  if (list == NULL) {
    list = pel;
  } else {
    last->next = pel;
  }

  num++;
  return pel;
}

void FormList() {
  LEL *list_end = NULL;
  printf("Вхідні дані\n");

  do {
    list_end = AddElem(list_end);
  } while (list_end != NULL);
}

void FilterList() {
  LEL *current = list;
  LEL *prev = NULL;

  while (current != NULL) {
    if (char_to_int20(current->inform.base_20) == -1) {
      LEL *toDelete = current;

      if (prev == NULL) {
        list = current->next;
        current = list;
      } else {
        prev->next = current->next;
        current = current->next;
      }
      free(toDelete);
    } else {
      prev = current;
      current = current->next;
    }
  }
}

void PrintList() {
  LEL *pel = list;
  int while_num = 1;
  printf("Вихідні дані\n");

  while (pel != NULL) {
    printf("#%d: %s\n", while_num, pel->inform.base_20);
    while_num++;
    pel = pel->next;
  }
}

long char_to_int20(char c[]) {
  long result = 0;
  int len = 0;

  for (int i = 0; c[i] != '\0'; i++) {
    c[i] = toupper(c[i]);
    len++;
  }

  if (len > 7 || len == 0)
    return -1;

  for (int i = 0; i < len; i++) {
    int value;

    if (c[i] >= '0' && c[i] <= '9') {
      value = c[i] - '0';
    } else if (c[i] >= 'A' && c[i] <= 'J') {
      value = c[i] - 'A' + 10;
    } else {
      return -1;
    }

    result = result * 20 + value;
  }

  return result;
}

void MoveAndSort() {
  LEL *current = list;
  while (current != NULL) {
    long val = char_to_int20(current->inform.base_20);

    // Створюємо новий вузол для двозв'язного списку
    DLEL *new_node = malloc(sizeof(DLEL));
    new_node->decimal_val = val;
    strcpy(new_node->base_20, current->inform.base_20);

    if (circular_list == NULL) {
      // Перший елемент у кільці
      circular_list = new_node;
      new_node->next = new_node;
      new_node->prev = new_node;
    } else {
      DLEL *temp = circular_list;
      // Шукаємо місце: якщо значення менше за голову, воно стане новою
      // головою або якщо ми пройшли коло і знайшли більше значення
      if (val < circular_list->decimal_val) {
        // Вставка перед головою
        new_node->next = circular_list;
        new_node->prev = circular_list->prev;
        circular_list->prev->next = new_node;
        circular_list->prev = new_node;
        circular_list = new_node; // Оновлюємо вказівник на початок
      } else {
        // Пошук місця всередині або в кінці
        while (temp->next != circular_list && temp->next->decimal_val < val) {
          temp = temp->next;
        }
        new_node->next = temp->next;
        new_node->prev = temp;
        temp->next->prev = new_node;
        temp->next = new_node;
      }
    }

    // Очищуємо вузол старого списку (черги)
    LEL *toFree = current;
    current = current->next;
    free(toFree);
  }
  list = NULL;
}

void PrintCircular() {
  if (circular_list == NULL)
    return;

  DLEL *temp = circular_list;
  int i = 1;

  printf("\nВідсортований двозв'язний (з меншого в більший):\n");
  do {
    printf("#%d: %s (В десятковій - %ld)\n", i, temp->base_20,
           temp->decimal_val);
    temp = temp->next;
    i++;
  } while (temp != circular_list);

  printf("\nВідсортований двозв'язний (з більшого в менший):\n");
  temp = circular_list->prev;
  do {
    printf("#%d: %s (В десятковій - %ld)\n", i, temp->base_20,
           temp->decimal_val);
    temp = temp->prev;
    i++;
  } while (temp != circular_list->prev);
  printf("\n");
}

void FreeAll() {
  if (circular_list == NULL)
    return;
  DLEL *current = circular_list;
  do {
    DLEL *temp = current;
    current = current->next;
    free(temp);
  } while (current != circular_list);
  circular_list = NULL;
}