#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

class Hero {
protected:
  string name;
  int level;

public:
  Hero(string name = "N/A", int level = 0) : name(name), level(level) {}
  virtual ~Hero() {}

  string getName() { return name; }
  int getLevel() { return level; }

  virtual void useAbility() {
    cout << name << " використав базову здібність!" << endl;
  }

  virtual void getInfo() {
    cout << "Ім'я героя: " << name << " | Рівень: " << level << " | Клас: Герой"
         << endl;
  }
};

class Warrior : public Hero {
public:
  Warrior(string name = "N/A", int level = 0) : Hero(name, level) {}

  void useAbility() override { cout << name << " розмахує мечем!" << endl; }

  void getInfo() override {
    cout << "Ім'я героя: " << name << " | Рівень: " << level << " | Клас: Воїн"
         << endl;
  }
};

class Mage : public Hero {
public:
  Mage(string name = "N/A", int level = 0) : Hero(name, level) {}

  void useAbility() override {
    cout << name << " чаклує вогняну кулю!" << endl;
  }

  void getInfo() override {
    cout << "Ім'я героя: " << name << " | Рівень: " << level << " | Клас: Маг"
         << endl;
  }
};

int main() {
  vector<Hero *> hero_list;

  hero_list.push_back(new Warrior("Barbarian", 20));
  hero_list.push_back(new Mage("Invoker", 50));
  hero_list.push_back(new Hero("Legendary Hero", 99));

  cout << "Вивід інформації через vector" << endl;

  for (Hero *member : hero_list) {
    member->getInfo();
  }

  map<string, Hero *> hero_map;
  for (Hero *member : hero_list) {
    hero_map[member->getName()] = member;
  }

  cout << "Вивід інформації через мапу:" << endl;
  for (std::map<string, Hero *>::iterator iterator_map = hero_map.begin();
       iterator_map != hero_map.end(); iterator_map++) {
    iterator_map->second->getInfo();
  }

  cout << "Введіть ім'я героя для пошуку: ";
  string search_name;
  cin >> search_name;

  if (hero_map.find(search_name) != hero_map.end()) {
    cout << "Знайдено " << search_name << endl;
  } else {
    cout << "Такого персонажа не знайдено." << endl;
  }

  for (Hero *member : hero_list) {
    delete member;
  }

  return 0;
}