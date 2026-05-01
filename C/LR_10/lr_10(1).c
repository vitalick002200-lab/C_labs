#include <stdio.h>
#include <stdlib.h>

typedef struct country {
  char country_name[50];
  int population;
} Country;

typedef struct country_node {
  Country Country;
  struct country_node *left;
  struct country_node *right;
} CountryNode;

void PrintSymmetric(CountryNode *node);
int CreateTree();
CountryNode *NewNode(FILE *f);
void AddNewNode(CountryNode *node);

CountryNode *root = NULL;

int main() {
  if (CreateTree() == -1)
    return -1;
  printf("Дерево побудованне. Симетричний обхід:\n");
  PrintSymmetric(root);

  return 0;
}

int CreateTree() {
  FILE *f_txt = fopen("lr_10(1).txt", "r");
  if (f_txt == NULL) {
    printf("Невдалось зчитати з файла!");
    return 0;
  }

  CountryNode *node;
  while ((node = NewNode(f_txt)) != NULL) {
    AddNewNode(node);
  }
  fclose(f_txt);
  return 0;
}

CountryNode *NewNode(FILE *f) {
  CountryNode *node = malloc(sizeof(CountryNode));
  if (!node)
    return NULL;

  if (fscanf(f, "%s %d", node->Country.country_name,
             &node->Country.population) != 2) {
    free(node);
    return NULL;
  }

  node->left = NULL;
  node->right = NULL;
  return node;
}

void AddNewNode(CountryNode *node) {
  if (root == NULL) {
    root = node;
    return;
  }

  CountryNode *current = root;
  CountryNode *parent = NULL;

  while (current != NULL) {
    parent = current;
    if (node->Country.population < current->Country.population) {
      current = current->left;

    } else {
      current = current->right;
    }
  }

  if (node->Country.population < parent->Country.population) {
    parent->left = node;

  } else {
    parent->right = node;
  }
}

void PrintSymmetric(CountryNode *node) {
  if (node == NULL)
    return;

  PrintSymmetric(node->left);
  printf("Країна: %s | Населення %d", node->Country.country_name,
         node->Country.population);
  PrintSymmetric(node->right);
}