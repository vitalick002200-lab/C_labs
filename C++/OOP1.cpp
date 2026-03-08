#include <cinttypes>
#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

class CalendarDate {
private:
  int day;
  int month;
  signed year;

public:
  CalendarDate(int day = 1, int month = 1,
               signed int year = 2026) { // конструктор
    this->day = day;
    this->month = month;
    this->year = year;
    cout << "Викликано конструктор!" << endl;
  }

  CalendarDate(
      const CalendarDate &); // конструктор копіювання (оголошений поза класом)

  ~CalendarDate() {}

  int getday() { return day; }
  int getmonth() { return month; }
  int getyear() { return year; }

  friend ostream &operator<<(ostream &out, CalendarDate &d);
  friend istream &operator>>(istream &in, CalendarDate &d);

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

  int LeapYears() { return (year / 4) - (year / 100) + (year / 400); }

  int TotalDays() {
    long days = (year - 1) * 365 + LeapYears();

    CalendarDate copy(1, 1, year);

    for (int m = 1; m < month; m++) {
      copy.month = m;
      days += copy.GetMaxDays();
    }

    days += day;
    return days;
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
};

CalendarDate::CalendarDate(const CalendarDate &date) {
  this->day = date.day;
  this->month = date.month;
  this->year = date.year;
  cout << "Викликано конструктор копіювання!" << endl;
}

ostream &operator<<(ostream &out, CalendarDate &d) {
  if (d.day < 10) {
    out << "0";
  }
  out << d.day << "/";
  if (d.month < 10) {
    out << "0";
  }
  out << d.month << "/" << d.year;
  return out;
}

istream &operator>>(istream &in, CalendarDate &d) {
  cout << "Введіть день, місяць і рік: ";
  in >> d.day >> d.month >> d.year;

  if (d.day > d.GetMaxDays()) {
    d.day = d.GetMaxDays();
  }
  if (d.day < 1) {
    d.day = 1;
  }
  if (d.month > 12) {
    d.month = 12;
  }
  if (d.month < 1) {
    d.month = 1;
  }

  return in;
}

bool operator>=(CalendarDate &date, CalendarDate &date1) {
  long today_total =
      time(0) / 86400 + 719163; // реальним календарем від 0 року до 1 січня
                                // 1970 року пройшло стільки днів.

  long dist1 = abs(date.TotalDays() - today_total);
  long dist2 = abs(date1.TotalDays() - today_total);

  return dist1 >= dist2;
}

bool operator==(CalendarDate &date, CalendarDate &date1) {
  return date.TotalDays() == date1.TotalDays();
};

void operator-=(CalendarDate &date, int day) {
  date.DecreaseDay();
  cout << "Поточна дата: " << date << endl;
  ;
}

void sortDates(CalendarDate *arr, int n) {
  for (int i = 0; i < n - 1; i++) {
    int max_ind = i;
    for (int j = i + 1; j < n; j++) {
      if (arr[j] >= arr[max_ind]) {
        max_ind = j;
      }
    }
    CalendarDate temp = arr[i];
    arr[i] = arr[max_ind];
    arr[max_ind] = temp;
  }
}

int main() {
  system("chcp 65001 > nul");
  int num = 0;

  cout << "Скільки ви хочете мати календарів: ";
  cin >> num;
  CalendarDate *arr = new CalendarDate[num];

  for (int i = 0; i < num; i++) {
    cout << "Введіть значення для " << i + 1 << " календарної дати: " << endl;
    cin >> arr[i];
  }

  sortDates(arr, num);

  cout << "Відсортовані дати" << endl;
  for (int i = 0; i < num; i++) {
    cout << i + 1 << ": ";
    cout << arr[i];
  }

  cout << "\nМЕНЮ" << endl;

  CalendarDate date(5, 3, 2026);
  CalendarDate date1(12, 1, 2026);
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
      cout << "Дата через '/' : ";
      system("pause > nul");
      break;
    case '5':
      date.DateDash();
      system("pause > nul");
      break;
    case '6':
      date.IncreaseDay();
      date.DateSlash();
      break;
    case '7':
      date -= 1;
      break;
    case '8':
      int date_arr1, date_arr2;

      cout << "Введіть номер першої дати для порівняння (1 - " << num << "): ";
      cin >> date_arr1;
      cout << "Введіть номер другої дати для порівняння (1 - " << num << "): ";
      cin >> date_arr2;

      date_arr1--, date_arr2--; // номер дати починається з 1, масив з 0

      if ((date_arr1 >= 0 && date_arr1 < num) &&
          (date_arr2 >= 0 && date_arr2 < num)) {
        if (arr[date_arr1] == arr[date_arr2]) {
          cout << "Дати є рівними між собою" << endl;
        } else if (arr[date_arr1] >= arr[date_arr2]) {
          cout << "Дата " << arr[date_arr1] << " далі від сьогодні, ніж "
               << arr[date_arr2];
        } else {
          cout << "Дата " << arr[date_arr2] << " далі від сьогодні, ніж "
               << arr[date_arr1];
        }
      } else {
        cout << "Номер дати був заданий неправильно!" << endl;
      }
      system("pause > nul");
      break;
    case '0':
      cout << "Вихід..." << endl;
      break;
    default:
      cout << "Невірний пункт!" << endl;
      break;
    }
  } while (choice != '0');
  delete[] arr;
  return 0;
}