#include "database.h"

static int internal_op_count = 0;

void search_db() {
  FILE *f = fopen(db_name, "rb");
  if (f == NULL) {
    printf("Read error!\n");
    return;
  }

  student_group g;
  char search_name[20];
  int found = 0;

  printf("Enter group name to search: ");
  scanf("%s", search_name);

  while (fread(&g, sizeof(student_group), 1, f) == 1) {
    if (strcmp(g.group_name, search_name) == 0) {
      printf("Group: %s, Students count: %d, Rating: %.2lf\n", g.group_name,
             g.students_count, g.avg_rating);
      found = 1;
    }
  }

  if (found == 0) {
    printf("Group not found!\n");
  }

  fclose(f);
}

void sort_db() {
  FILE *f = fopen(db_name, "rb");
  if (f == NULL) {
    printf("Failed to read!\n");
    return;
  }

  student_group groups[100];
  int count = 0;

  while (fread(&groups[count], sizeof(student_group), 1, f) == 1) {
    count++;
  }
  fclose(f);

  if (count == 0) {
    printf("Database is empty!\n");
    return;
  }

  for (int i = 0; i < count - 1; i++) {
    for (int j = 0; j < count - i - 1; j++) {
      if (strcmp(groups[j].group_name, groups[j + 1].group_name) > 0) {
        student_group temp = groups[j];
        groups[j] = groups[j + 1];
        groups[j + 1] = temp;
      }
    }
  }

  f = fopen(db_name, "wb");
  for (int i = 0; i < count; i++) {
    fwrite(&groups[i], sizeof(student_group), 1, f);
  }

  fclose(f);
  printf("Database sorted by name\n");
}

void check_insert() {
  student_group groups[100];
  int count = 0;
  char new_name[20];
  int exists = 0;

  FILE *f = fopen(db_name, "rb");
  if (f) {
    while (fread(&groups[count], sizeof(student_group), 1, f) == 1) {
      count++;
    }
    fclose(f);
  }
  printf("Enter group name to insert: ");
  scanf("%s", new_name);

  for (int i = 0; i < count; i++) {
    if (strcmp(groups[i].group_name, new_name) == 0) {
      exists = 1;
      break;
    }
  }

  if (exists) {
    printf("Group '%s' already exists in the database!\n", new_name);
  } else {
    strcpy(groups[count].group_name, new_name);

    printf("Number of students: ");
    scanf("%d", &groups[count].students_count);
    printf("Average rating: ");
    scanf("%lf", &groups[count].avg_rating);
    count++;

    for (int i = 0; i < count - 1; i++) {
      for (int j = 0; j < count - i - 1; j++) {
        if (strcmp(groups[j].group_name, groups[j + 1].group_name) > 0) {
          student_group temp = groups[j];
          groups[j] = groups[j + 1];
          groups[j + 1] = temp;
        }
      }
    }
    f = fopen(db_name, "wb");
    for (int i = 0; i < count; i++) {
      fwrite(&groups[i], sizeof(student_group), 1, f);
    }
    fclose(f);
    printf("Group added and database resorted!\n");
  }
}

void calc_course() {
  FILE *f = fopen(db_name, "rb");
  if (f == NULL) {
    printf("Failed to open file!\n");
    return;
  }

  student_group g;
  double sum = 0;
  int count = 0;

  while (fread(&g, sizeof(student_group), 1, f) == 1) {
    if (strncmp(g.group_name, "oi-", 3) == 0 ||
        (strncmp(g.group_name, "OI-", 3) == 0)) {
      if (g.group_name[3] == '2') {
        sum += g.avg_rating;
        count++;
      }
    }
  }
  fclose(f);

  if (count <= 0) {
    printf("No groups for second course found!\n");
  } else {
    printf("Average rating of oi-2X groups: %.2lf (Found %d groups)\n",
           sum / count, count);
  }
}

void print_group_row(student_group *ptr) {
  printf("| %-30s | %-28d | %-21.2f |\n", ptr->group_name, ptr->students_count,
         ptr->avg_rating);
}