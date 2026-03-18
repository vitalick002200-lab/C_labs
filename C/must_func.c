#include "database.h"

void create_db() {
  FILE *f = fopen(db_name, "wb");
  if (f == 0) {
    printf("Error opening file\n");
    return;
  }

  int n;
  student_group g;

  printf("How many groups do you want to enter: ");
  scanf("%d", &n);
  getchar();

  for (int i = 0; i < n; i++) {
    printf("Group #%d\n", i + 1);

    printf("Group name: ");
    scanf("%s", g.group_name);

    printf("Number of students: ");
    scanf("%d", &g.students_count);

    printf("Average rating: ");
    scanf("%lf", &g.avg_rating);
    getchar();

    fwrite(&g, sizeof(student_group), 1, f);
  }
  fclose(f);
}

void add_record() {
  FILE *f = fopen(db_name, "ab");
  if (f == NULL) {
    printf("Error opening file!\n");
    return;
  }

  student_group g;

  printf("Adding new group\n");

  printf("Group name: ");
  scanf("%s", g.group_name);

  printf("Number of students: ");
  scanf("%d", &g.students_count);

  printf("Average rating: ");
  scanf("%lf", &g.avg_rating);
  getchar();

  fwrite(&g, sizeof(student_group), 1, f);

  fclose(f);
  printf("Record added successfully!\n");
}

void print_db() {
  FILE *f = fopen(db_name, "rb");
  if (!f) {
    printf("Database not found! Create it first (Option 1).\n");
    return;
  }

  student_group g;

  printf("| %-30s | %-28s | %-21s |\n", "Group", "Students Count",
         "Avg. Rating");

  while (fread(&g, sizeof(student_group), 1, f) == 1) {
    print_group_row(&g);
  }
  fclose(f);
}

void delete_record() {
  FILE *f = fopen(db_name, "rb");
  if (f == NULL) {
    printf("File not found\n");
    return;
  }

  FILE *f_temp = fopen("temp.bin", "wb");
  if (f_temp == NULL) {
    fclose(f);
    return;
  }

  student_group g;
  char name_delete[20];
  int found = 0;

  printf("Enter group name to delete: ");
  scanf("%s", name_delete);

  while (fread(&g, sizeof(student_group), 1, f) == 1) {
    if (strcmp(g.group_name, name_delete) != 0) {
      fwrite(&g, sizeof(student_group), 1, f_temp);
    } else {
      found = 1;
    }
  }

  fclose(f);
  fclose(f_temp);

  if (found == 1) {
    remove(db_name);
    rename("temp.bin", db_name);
    printf("Group '%s' deleted\n", name_delete);
  } else {
    remove("temp.bin");
    printf("Group not found!\n");
  }
}