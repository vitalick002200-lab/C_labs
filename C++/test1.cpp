// клас фрукти
// назва і кількість
// перевантажити вивід і віднімання або додавання
// динамічний масив обєктів
/*
ЧЕРЕЗ FRIEND ПЕРЕВАНТАЖЕННЯ
#include <iostream>
#include <string>

using namespace std;

class Fruits {
private:
  string name;
  int amount;

public:
  Fruits(string name = "apple",
         int amount = 0) { // добавлено ініціалізацію для масиву обєктів
    this->name = name;
    this->amount = amount;
  }

  Fruits(Fruits &fruit) {
    name = fruit.name;
    amount = fruit.amount;
  }

  friend ostream &operator<<(
      ostream &res,
      Fruits &fruit); // тепер тут лише прототипи самі функції поза класом

  friend istream &operator>>(
      istream &res,
      Fruits &fruit); // перевантаження вводу для простоти подальшого коду

  friend int operator-(Fruits &fruit1, Fruits &fruit2);
};

int operator-(Fruits &fruit1, Fruits &fruit2) {
  return fruit1.amount - fruit2.amount;
}

ostream &operator<<(ostream &res, Fruits &fruit) {
  res << "Кількість фруктів: " << fruit.amount << endl;
  res << "Імя фрукту: " << fruit.name << endl;
  return res;
}

istream &operator>>(istream &res, Fruits &fruits) {
  cout << "Введіть ім'я для вашого фрукту: ";
  res >> fruits.name;

  cout << "Введіть кількість вашого фрукту: ";
  do {
    res >> fruits.amount;
    if (fruits.amount < 0) {
      cout << "Кількість фруктів має бути невідємною!" << endl;
    }
  } while (fruits.amount < 0);
  return res;
}

int main() {
  int num;

  cout << "Скільки ви хочете мати фруктів: ";
  cin >> num;
    if (num < 1)
    return 0;

  Fruits *arr = new Fruits[num];

  for (int i = 0; num > i; i++) {
    cout << "Фрукт #" << i + 1 << endl;
    cin >> arr[i];
  }

  cout << "Різниця між кількістю першого і другого фрукта: " << arr[0] - arr[1]
       << endl;

  delete[] arr;
}
*/
// ЧЕРЕЗ СЕТЕРИ/ГЕТЕРИ
#include <iostream>
#include <string>

using namespace std;

class Fruits {
private:
  string name;
  int amount;

public:
  Fruits(string name = "apple", int amount = 0) {
    this->name = name;
    this->amount = amount;
  }

  // Геттери для читання
  string get_name() { return name; }
  int get_amount() { return amount; }

  void set_name(string new_name) { name = new_name; }
  void set_amount(int new_amount) { amount = new_amount; }
};

int operator-(Fruits &fruit1, Fruits &fruit2) {
  return fruit1.get_amount() - fruit2.get_amount();
}

ostream &operator<<(ostream &res, Fruits &fruit) {
  res << "Кількість фруктів: " << fruit.get_amount() << endl;
  res << "Імя фрукту: " << fruit.get_name() << endl;
  return res;
}

istream &operator>>(istream &res, Fruits &fruit) {
  string temp_name;
  int temp_amount;

  cout << "Введіть ім'я для вашого фрукту: ";
  res >> temp_name;
  fruit.set_name(temp_name);

  cout << "Введіть кількість вашого фрукту: ";
  do {
    res >> temp_amount;
    if (temp_amount < 0) {
      cout << "Кількість фруктів має бути невідємною!" << endl;
    }
  } while (temp_amount < 0);

  fruit.set_amount(temp_amount);
  return res;
}

int main() {
  int num;
  cout << "Скільки ви хочете мати фруктів: ";
  cin >> num;

  if (num < 1)
    return 0;

  Fruits *arr = new Fruits[num];

  for (int i = 0; i < num; i++) {
    cout << "Фрукт #" << i + 1 << endl;
    cin >> arr[i];
  }

  if (num >= 2) {
    cout << "Різниця між кількістю першого і другого фрукта: "
         << arr[0] - arr[1] << endl;
  }

  delete[] arr;
  return 0;
}