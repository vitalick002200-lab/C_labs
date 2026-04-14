#include <iostream>
#include <string>

using namespace std;

class Father {
private:
  string name;
  int age;
  int money;

public:
  Father(string name = "test", int age = 1, int money = 1) {
    this->name = name;
    this->age = age;
    this->money = money;
  }

  string get_name() { return name; }

  int get_age() { return age; }

  int get_money() { return money; }

  void set_name(string temp_name) { name = temp_name; }

  void set_age(int temp_age) { age = temp_age; }

  void set_money(int temp_money) { money = temp_money; }
};

class Son : public Father {
private:
  int friends;
  int youth;

public:
  Son(string name = "test", int age = 1, int money = 1, int friends = 1,
      int youth = 1)
      : Father(name, age, money) {
    this->friends = friends;
    this->youth = youth;
  }

  int get_friends() { return friends; }

  int get_youth() { return youth; }

  void set_friends(int temp_friends) { friends = temp_friends; }

  void set_youth(int temp_youth) { youth = temp_youth; }
};

ostream &operator<<(ostream &res, Son &yonger) {
  res << "info about son: " << yonger.get_name() << " ";
  return res;
}

int main() {
  int num;
  cin >> num;
  Son *arr = new Son[num];
  arr[0].set_name("pimpy son opp");
  cout << "name: " << arr[0].get_name() << endl;
}