/*                Задача індивідуального завдання №27
Описати і реалізувати клас – календарна дата з полями у закритій частині:
день (1-31), місяць (1-12), рік (додатне або від’ємне ціле число). Визначити
методи: конструктор, деструктор, функції задання окремо дня, місяця і року (з
перевіркою коректності отриманої дати) отримання значень дня, місяця і року,
виведення за зразками: “15/01/2026 р.” і “2026-01-15”, збільшення(зменшення)
значення дати на 1 день.*/
#include <cstdlib>
#include <iostream>

using namespace std;

class CalendarDate {
private:
  int day;
  int month;
  signed year;

public:
  CalendarDate(int d = 1, int m = 1, signed int y = 2026) {
    day = d;
    month = m;
    year = y;
  }

  ~CalendarDate() {}

  int GetMaxDays() {
    switch (month) {
    case 2:
      if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        return 29;
      else
        return 28;
    case 4:
    case 6:
    case 9:
    case 11:
      return 30;
    default:
      return 31;
    }
  }

  void InputDay() {
    int max = GetMaxDays();
    do {
      cout << "Введіть день (1-" << max << "): ";
      cin >> day;
    } while (day < 1 || day > max);
  }

  void InputMonth() {
    do {
      cout << "Введіть місяць (1-12): ";
      cin >> month;
    } while (month < 1 || month > 12);
    int max = GetMaxDays();
    if (day > max)
      day = max;
  }

  void InputYear() {
    cout << "Введіть рік: ";
    cin >> year;
    int max = GetMaxDays();
    if (day > max)
      day = max;
  }

  void IncreaseDay() {
    if (day < GetMaxDays()) {
      day++;
    } else {
      day = 1;
      if (month < 12) {
        month++;
      } else {
        month = 1;
        year++;
      }
    }
  }

  void DecreaseDay() {
    if (day > 1) {
      day--;
    } else {
      if (month > 1) {
        month--;
      } else {
        month = 12;
        year--;
      }
      day = GetMaxDays();
    }
  }

  void DateSlash() {
    cout << "Дата: ";
    if (day < 10)
      cout << "0";
    cout << day << "/";
    if (month < 10)
      cout << "0";
    cout << month << "/" << year << " р." << endl;
    system("pause > nul");
  }

  void DateDash() {
    cout << "Дата: " << year << "-";
    if (month < 10)
      cout << "0";
    cout << month << "-";
    if (day < 10)
      cout << "0";
    cout << day << endl;

    system("pause > nul");
  }

  int getday() const { return day; }
};

bool operator>=(const CalendarDate &date, const CalendarDate &date2) {
  if (date.getday() >= date2.getday()) {
    return 1;
  } else
    return 0;
};

int main() {
  system("chcp 65001 > nul");
  CalendarDate date(30, 3, 2026);
  CalendarDate date1(1, 10, 2025);
  CalendarDate date2;
  char choice;

  do {
    cout << "1: Ввести день" << endl;
    cout << "2: Ввести місяць" << endl;
    cout << "3: Ввести рік" << endl;
    cout << "4: Показати (/) " << endl;
    cout << "5: Показати (-) " << endl;
    cout << "6: Наступний день (+1)" << endl;
    cout << "7: Попередній день (-1)" << endl;
    cout << "8: зрівняти" << endl;
    cout << "0: Вийти" << endl;
    cout << "Ваш вибір: ";

    cin >> choice;

    switch (choice) {
    case '1':
      date.InputDay();
      break;
    case '2':
      date.InputMonth();
      break;
    case '3':
      date.InputYear();
      break;
    case '4':
      date.DateSlash();
      break;
    case '5':
      date.DateDash();
      break;
    case '6':
      date.IncreaseDay();
      date.DateSlash();
      break;
    case '7':
      date.DecreaseDay();
      date.DateSlash();
      break;
    case '8':
      if (date >= date1) {
        cout << "Перша дата більша за другу" << endl;
      } else
        cout << "Друга дата більша за першу" << endl;
    case '0':
      cout << "Вихід..." << endl;
      break;
    default:
      cout << "Невірний пункт!" << endl;
      break;
    }
  } while (choice != '0');

  return 0;
}