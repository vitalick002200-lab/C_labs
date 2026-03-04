#include <iostream>
#include <string>

using namespace std;

class Car {
private:
  string brand;
  int release;

public:
  // Конструктор за замовчуванням (обов'язковий для масивів)
  Car() {
    brand = "Unknown";
    release = 0;
  }

  Car(string brand, int release) {
    this->brand = brand;
    this->release = release;
  }

  string getBrand() const { return brand; }
  int getRelease() const { return release; }

  void setBrand(string brand) { this->brand = brand; }
  void setRelease(int release) { this->release = release; }

  void info() {
    cout << "Бренд: " << getBrand() << "\n"
         << "Дата випуску: " << getRelease() << endl;
  }
};

int main() {
  Car vehicle[3];
  vehicle[0].info();

  vehicle[1].setBrand("zxc");
  vehicle[2].setRelease(2024);

  vehicle[1].info();

  return 0;
}