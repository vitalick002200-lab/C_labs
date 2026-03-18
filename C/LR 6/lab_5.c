#include "database.h"
// gcc lab_5.c unique_func.c must_func.c -o database_app.exe
// ./database_app.exe groups.bin
char db_name[50];

int main(int argc, char *argv[]) {

  system("chcp 65001 > nul");

  if (argc < 2) {
    printf("Usage: %s <database_filename\n>", argv[0]);
    printf("Example: %s groups.bin\n", argv[0]);
    return 1;
  }

  strncpy(db_name, argv[1], 49);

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