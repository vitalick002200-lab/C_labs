#include <stdio.h>
#include <string.h>

#define COUNTRIES_NUM 45

void bubble_sort(char list[][30], int num);

static char countries[COUNTRIES_NUM][30] = {
    "Slovenia",   "Netherlands",     "Romania",        "Ukraine",
    "Belgium",    "San Marino",      "Portugal",       "Greece",
    "Belarus",    "Switzerland",     "United Kingdom", "Czech Republic",
    "France",     "Slovakia",        "Monaco",         "Bulgaria",
    "Lithuania",  "North Macedonia", "Montenegro",     "Italy",
    "Poland",     "Iceland",         "Austria",        "Cyprus",
    "Luxembourg", "Malta",           "Croatia",        "Andorra",
    "Estonia",    "Spain",           "Vatican City",   "Hungary",
    "Ireland",    "Norway",          "Latvia",         "Bosnia and Herzegovina",
    "Germany",    "Moldova",         "Serbia",         "Finland",
    "Albania",    "Kosovo",          "Liechtenstein",  "Denmark",
    "Sweden"};

int main() {
  bubble_sort(countries, COUNTRIES_NUM);
  printf("Sorted countries\n");
  for (int i = 0; i < COUNTRIES_NUM; i++) {
    printf("Country #%d: %s\n", i + 1, countries[i]);
  }
  return 0;
}

void bubble_sort(char list[][30], int num) {
  int appropriations = 0;
  int comparisons = 0;
  int increments = 0;
  int other = 0;
  char temp[30];

  for (int i = 0; i < num - 1; i++) {
    comparisons++;
    increments++;
    for (int j = 0; j < num - i - 1; j++) {
      comparisons += 2;
      increments++;
      other += 2;
      if (strcmp(list[j], list[j + 1]) > 0) {
        strcpy(temp, list[j]);
        strcpy(list[j], list[j + 1]);
        strcpy(list[j + 1], temp);
        appropriations += 3;
      }
    }
  }
  appropriations += 2;

  printf("Appropriations: %d\nComparisons: %d\nIncrements: %d\nOther: %d\n",
         appropriations, comparisons, increments, other);
}

/*char countries[COUNTRIES_NUM][30] = { best case
    "Albania", "Andorra", "Austria", "Belarus", "Belgium",
    "Bosnia and Herzegovina", "Bulgaria", "Croatia", "Cyprus", "Czech Republic",
    "Denmark", "Estonia", "Finland", "France", "Germany",
    "Greece", "Hungary", "Iceland", "Ireland", "Italy",
    "Kosovo", "Latvia", "Liechtenstein", "Lithuania", "Luxembourg",
    "Malta", "Moldova", "Monaco", "Montenegro", "Netherlands",
    "North Macedonia", "Norway", "Poland", "Portugal", "Romania",
    "San Marino", "Serbia", "Slovakia", "Slovenia", "Spain",
    "Sweden", "Switzerland", "Ukraine", "United Kingdom", "Vatican City"
};*/

/*char countries[COUNTRIES_NUM][30] = { worst case
    "Vatican City", "United Kingdom", "Ukraine", "Switzerland", "Sweden",
    "Spain", "Slovenia", "Slovakia", "Serbia", "San Marino",
    "Romania", "Portugal", "Poland", "Norway", "North Macedonia",
    "Netherlands", "Montenegro", "Monaco", "Moldova", "Malta",
    "Luxembourg", "Lithuania", "Liechtenstein", "Latvia", "Kosovo",
    "Italy", "Ireland", "Iceland", "Hungary", "Greece",
    "Germany", "France", "Czech Republic", "Cyprus", "Croatia",
    "Bulgaria", "Bosnia and Herzegovina", "Belgium", "Belarus", "Austria",
    "Andorra", "Albania", "Slovakia", "Slovenia", "Spain"
};*/

/*char countries[COUNTRIES_NUM][30] = { avg case
    "France", "Germany", "Italy", "Spain", "Ukraine",
    "Poland", "Romania", "Netherlands", "Belgium", "Greece",
    "Czech Republic", "Portugal", "Sweden", "Hungary", "Austria",
    "Belarus", "Switzerland", "Bulgaria", "Serbia", "Denmark",
    "Finland", "Slovakia", "Norway", "Ireland", "Croatia",
    "Moldova", "Bosnia and Herzegovina", "Albania", "Lithuania", "North
Macedonia", "Slovenia", "Latvia", "Kosovo", "Estonia", "Montenegro",
    "Luxembourg", "Malta", "Iceland", "Andorra", "Monaco",
    "Liechtenstein", "San Marino", "Vatican City", "Cyprus", "United Kingdom"
};*/