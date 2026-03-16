#include <stdio.h>
#include <string.h>

#define DB_FILE "groups.bin"

typedef struct {
  char group_name[20];
  int students_count;
  double avg_rating;
} student_group;

void create_db();
void print_db();
void add_record();
void search_db();
void delete_record();
void sort_db();
void calc_course();
void check_insert();
void print_group_row(student_group *ptr);

int main() {
  char choice = 0;
  do {
    printf("Menu\n");

    printf("1: Create new database (overwrite)\n");
    printf("2: Add new record\n");
    printf("3: Print all data\n");
    printf("4: Search data\n");
    printf("5: Delete record\n");
    printf("6: Sort database\n");
    printf("7: Check and insert\n");
    printf("8: Calculate average rating for 2nd course\n");
    printf("0: Exit\n");

    printf("Your choice: ");
    scanf(" %c", &choice);

    switch (choice) {
    case '1':
      create_db();
      break;
    case '2':
      add_record();
      break;
    case '3':
      print_db();
      break;
    case '4':
      search_db();
      break;
    case '5':
      delete_record();
      break;
    case '6':
      sort_db();
      break;
    case '7':
      check_insert();
      break;
    case '8':
      calc_course();
      break;
    case '0':
      printf("Exiting...\n");
      break;
    default:
      printf("Invalid choice\n");
      break;
    }
    printf("\n");
  } while (choice != '0');
  return 0;
}

void create_db() {
  FILE *f = fopen(DB_FILE, "wb");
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
  FILE *f = fopen(DB_FILE, "ab");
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
  FILE *f = fopen(DB_FILE, "rb");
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

void search_db() {
  FILE *f = fopen(DB_FILE, "rb");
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

void delete_record() {
  FILE *f = fopen(DB_FILE, "rb");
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
    remove(DB_FILE);
    rename("temp.bin", DB_FILE);
    printf("Group '%s' deleted\n", name_delete);
  } else {
    remove("temp.bin");
    printf("Group not found!\n");
  }
}

void sort_db() {
  FILE *f = fopen(DB_FILE, "rb");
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

  f = fopen(DB_FILE, "wb");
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

  FILE *f = fopen(DB_FILE, "rb");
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
        // Виправлено: замість groups[i] має бути groups[j]
        if (strcmp(groups[j].group_name, groups[j + 1].group_name) > 0) {
          student_group temp = groups[j];
          groups[j] = groups[j + 1];
          groups[j + 1] = temp;
        }
      }
    }
    f = fopen(DB_FILE, "wb");
    for (int i = 0; i < count; i++) {
      fwrite(&groups[i], sizeof(student_group), 1, f);
    }
    fclose(f);
    printf("Group added and database resorted!\n");
  }
}

void calc_course() {
  FILE *f = fopen(DB_FILE, "rb");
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