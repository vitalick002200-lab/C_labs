#include <iostream>
#include <string>

using namespace std;

class Student {
private:
  string name;
  double *score;
  int amount;

public:
  Student(string name = ("test"), int amount = 3) {
    this->name = name;
    this->amount = amount;
    score = new double[amount];

    for (int i = 0; amount > i; i++) {
      score[i] = 0;
    }
  }

  ~Student() { delete[] score; }

  Student(Student &person) {
    name = person.name;
    score = person.score;
    score = new double[amount];

    for (int i = 0; amount > i; i++) {
      score[i] = person.score[i];
    }
  }

  friend istream &operator>>(istream &res, Student &person);
  friend ostream &operator<<(ostream &res, Student &person);
  friend void operator++(Student &person, int);
};

void operator++(Student &person, int) {
  for (int i = 0; person.amount > i; i++) {
    person.score[i]++;
  }
}

ostream &operator<<(ostream &res, Student &person) {
  res << person.name << "\n" << person.amount << endl;
  for (int i = 0; person.amount > i; i++) {
    res << person.score[i] << "\n";
  }
  return res;
}

istream &operator>>(istream &res, Student &person) {
  cout << "Введіть ім'я: ";
  res >> person.name;

  cout << "Введіть кількість оцінок: ";
  res >> person.amount;

  delete[] person.score;

  cout << "Введіть оцінки (" << person.amount << "): ";
  person.score = new double[person.amount];

  for (int i = 0; person.amount > i; i++) {
    res >> person.score[i];
  }

  return res;
}

int main() {
  while (1) {
    Student person("name", 3);
    int amount;
    cout << person;
    cin >> person;
    cout << person;
    person++;
    cout << person;
  }
  return 0;
}