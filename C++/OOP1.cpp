#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

class CalendarDate {
private:
  int day;
  int month;
  int year;

public:
  CalendarDate(int day = 1, int month = 1, int year = 2026) { // конструктор
    this->day = day;
    this->month = month;
    this->year = year;
    cout << "Викликано конструктор!" << endl;
  }

  CalendarDate(
      const CalendarDate &); // конструктор копіювання (оголошений поза класом)

  ~CalendarDate() { cout << "Викликано деструктор!" << endl; }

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
    cout << "Введено завеликий день, підставляю максимальне" << endl;
  }
  if (d.day < 1) {
    d.day = 1;
    cout << "Введено замалий день, підставляю мінімальне" << endl;
  }
  if (d.month > 12) {
    d.month = 12;
    cout << "Введено завеликий місяць, підставляю максимальне" << endl;
  }
  if (d.month < 1) {
    d.month = 1;
    cout << "Введено замалий місяць, підставляю мінімальне" << endl;
  }

  return in;
}

bool operator>=(CalendarDate &date, CalendarDate &date1) {
  long today_total =
      time(0) / 86400 +
      719163; //  від 0 року до 1 січня 1970 року пройшло 719163 днів.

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

void operator+=(CalendarDate &date, int day) {
  date.IncreaseDay();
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
  int num, date_arr1, date_arr2;
  char choice;

  cout << "Скільки ви хочете мати календарів: ";
  cin >> num;
  CalendarDate *arr = new CalendarDate[num];

  for (int i = 0; i < num; i++) {
    cout << "Введіть значення для " << i + 1 << " календарної дати: " << endl;
    cin >> arr[i];
  }

  do {
    cout << "1: Ввести день, місяць і рік" << endl;
    cout << "2: Наступний день (+1)" << endl;
    cout << "3: Попередній день (-1)" << endl;
    cout << "4: Показати (/) " << endl;
    cout << "5: Відсортувати дати" << endl;
    cout << "6: Зрівняти два календаря" << endl;
    cout << "7: Змінити дати та відсортувати" << endl;
    cout << "0: Вийти" << endl;
    cout << "Ваш вибір: ";

    cin >> choice;

    switch (choice) {
    case '1':
      cout << "Введіть номер календаря для зміни дати (1 - " << num << "): ";
      cin >> date_arr1;

      date_arr1--; // номер дати починається з 1, масив з 0

      if (date_arr1 >= 0 && date_arr1 < num) {
        cin >> arr[date_arr1];
        cout << "Нова дата: " << arr[date_arr1] << endl;
      } else {
        cout << "Номер дати був заданий неправильно" << endl;
      }
      date_arr1 = 0;
      break;
    case '2':
      cout << "Введіть номер календаря для інкрементації дати на 1 (1 - " << num
           << "): ";
      cin >> date_arr1;

      date_arr1--;

      if (date_arr1 >= 0 && date_arr1 < num) {
        arr[date_arr1] += 1;
        system("pause > nul");
      } else {
        cout << "Номер календаря був заданий неправильно" << endl;
      }
      date_arr1 = 0;

      break;
    case '3':
      cout << "Введіть номер календаря для декрементації дати на 1 (1 - " << num
           << "): ";
      cin >> date_arr1;

      date_arr1--;

      if (date_arr1 >= 0 && date_arr1 < num) {
        arr[date_arr1] -= 1;
      } else {
        cout << "Номер календаря був заданий неправильно" << endl;
      }
      date_arr1 = 0;

      break;
    case '4':
      cout << "Введіть номер календаря перегляду дати (1 - " << num << "): ";
      cin >> date_arr1;

      date_arr1--;

      cout << "Дата через '/' : " << arr[date_arr1] << endl;
      date_arr1 = 0;
      break;
    case '5':
      sortDates(arr, num);

      cout << "Відсортовані дати" << endl;
      for (int i = 0; i < num; i++) {
        cout << i + 1 << ": ";
        cout << arr[i] << endl;
        ;
      }
      break;
    case '6':
      cout << "Введіть номер першої дати для порівняння (1 - " << num << "): ";
      cin >> date_arr1;
      cout << "Введіть номер другої дати для порівняння (1 - " << num << "): ";
      cin >> date_arr2;

      date_arr1--, date_arr2--;

      if ((date_arr1 >= 0 && date_arr1 < num) &&
          (date_arr2 >= 0 && date_arr2 < num)) {
        if (arr[date_arr1] == arr[date_arr2]) {
          cout << "Дати є рівними між собою" << endl;
        } else if (arr[date_arr1] >= arr[date_arr2]) {
          cout << "Дата " << arr[date_arr1] << " далі від сьогодні, ніж "
               << arr[date_arr2] << endl;
          ;
        } else {
          cout << "Дата " << arr[date_arr2] << " далі від сьогодні, ніж "
               << arr[date_arr1] << endl;
          ;
        }
      } else {
        cout << "Номер дати був заданий неправильно!" << endl;
      }
      date_arr1 = 0;
      date_arr2 = 0;
      system("pause > nul"); // номер дати починається з 1, масив з 0
      break;
    case '7': {
      int subtract;
      cout << "На скільки днів зменшити всі дати? ";
      cin >> subtract;

      for (int i = 0; i < num; i++) {
        for (int j = 0; j < subtract; j++) {
          arr[i].DecreaseDay();
        }
      }
      cout << "Відсортовані дати" << endl;
      for (int i = 0; i < num; i++) {
        cout << i + 1 << ": ";
        cout << arr[i] << endl;
      }
      break;
    }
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