#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

class Hero {
private:
  string name;
  int health;

public:
  Hero(string name = "N/A", int health = 1) : name(name), health(health) {}

  virtual ~Hero() {}

  string getName() { return name; }

  int getHealth() { return health; }

  virtual void useAbility() = 0;
  
  virtual void info() = 0;
};

class Warrior : public Hero {
public:
  Warrior(string name = "N/A", int health = 1) : Hero(name, health) {}

  void useAbility() override { cout << getName() << " розмахує мечем!\n"; }

  void info() override {
    cout << "Ім'я: " << getName() << " | Здоров'я: " << getHealth()
         << " | Клас Воїн" << endl;
  }
};

class Mage : public Hero {
public:
  Mage(string name = "N/A", int health = 1) : Hero(name, health) {}

  void useAbility() { cout << getName() << " чаклує грім!" << endl; }

  void info() {
    cout << "Ім'я: " << getName() << " | Здоров'я: " << getHealth()
         << " | Клас Маг" << endl;
  }
};

int main() {
  vector<Hero *> hero_list;

  hero_list.push_back(new Warrior("Lapp", 70));
  hero_list.push_back(new Mage("Cornyx", 30));

  map<string, Hero *> hero_map;
  for (auto member : hero_list) {
    hero_map[member->getName()] = member;
  }

  cout << "Вивід персонажей" << endl;

  for (auto member : hero_list) {
    member->info();
  }

  cout << "Вивід здібностей" << endl;

  for (auto member : hero_list) {
    member->useAbility();
  }

  string search_name = "Ashen One";
  cout << "Пошук героя під ім'ям " << search_name << endl;

  auto it = hero_map.find(search_name);
  if (it != hero_map.end()) {
    cout << "Знайдено ";
    it->second->info();
  } else {
    cout << "Не знайдено" << endl;
  }

  for (auto member : hero_list)
    delete member;

  return 0;
}