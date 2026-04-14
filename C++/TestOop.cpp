#include <iostream>
#include <string>

using namespace std;

class Task {
private:
  string name;
  int test_amount;
  double completed;

public:
  Task(string name = "unknown", int test_amount = 1, double completed = 1) {
    this->name = name;
    this->test_amount = test_amount;
    this->completed = completed;
  }

  string get_name() { return name; }

  int get_test_amount() { return test_amount; }

  double get_completed() { return completed; }

  void set_name(string temp_name) { name = temp_name; }

  void set_test_amount(int temp_amount) { test_amount = temp_amount; }

  void set_completed(int temp_completed) { completed = temp_completed; }
};

class Score : public Task {
private:
  int max_score;
  int final_result;

public:
  Score(string name = "unknown", int test_amount = 1, double completed = 1,
        int max_score = 1, int final_result = 1)
      : Task(name, test_amount, completed) {
    this->max_score = max_score;
    this->final_result = final_result;
  }

  double calc_result() {
    return (double)get_completed() / get_test_amount() * get_max_score();
  }

  int get_final_result() { return final_result; }
  int get_max_score() { return max_score; }

  void set_max_score(int temp_max_score) { max_score = temp_max_score; }
  void set_final_result(int temp_result) { final_result = temp_result; }
  void info() {
    cout << "Ім'я: " << get_name() << " || Бали: " << calc_result() << endl;
  }
};

istream &operator>>(istream &in, Task &task) {
  string temp_name;
  int temp;

  cout << "Введіть ім'я: ";
  in >> temp_name;
  task.set_name(temp_name);

  cout << "Введіть кількість тестів: ";
  in >> temp;
  task.set_test_amount(temp);

  cout << "Введіть кількість пройдених тестів: ";
  in >> temp;
  task.set_completed(temp);

  return in;
}

istream &operator>>(istream &in, Score &score) {
  int temp;
  in >> (Task &)score;

  cout << "Введіть максимальні бали: ";
  in >> temp;
  score.set_max_score(temp);

  return in;
}

int main() {
  int num = 0;
  cout << "Скільки студентів ви хочете мати: ";
  cin >> num;

  Score *arr = new Score[num];
  for (int i = 0; i < num; i++) {
    cin >> arr[i];
  }

  cout << "Фінальні результати тестів для кожного студента до сортування\n";
  for (int i = 0; i < num; i++) {
    arr[i].info();
  }

  cout << "\nРезультати після сортування\n";
  for (int i = 0; i < num - 1; i++) {
    for (int j = 0; j < num - 1 - i; j++) {
      if (arr[j].calc_result() > arr[j + 1].calc_result()) {
        Score temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }

  for (int i = 0; i < num; i++) {
    arr[i].info();
  }
  delete[] arr;
}