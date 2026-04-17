#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

class PrintedProducts {
private:
  string title;
  int pages;

public:
  PrintedProducts(string title = "N/A", int pages = 0)
      : title(title), pages(pages) {}

  virtual ~PrintedProducts() {}

  string get_title() { return title; }

  int get_pages() { return pages; }

  virtual void info() {
    cout << "Назва: " << title << "| Сторінок: " << pages << endl;
  }

  virtual double get_pages_size() = 0;
};

class Book : public PrintedProducts {
private:
  string author;
  double page_size;
  int copies;

public:
  Book(string title = "N/A", int pages = 0, string author = "N/A",
       double page_size = 0, int copies = 0)
      : PrintedProducts(title, pages), author(author), page_size(page_size),
        copies(copies) {}

  double get_pages_size() { return page_size; }

  void info() {
    PrintedProducts::info();
    cout << "Автор: " << author << " | Розмір: " << page_size
         << " | Тираж: " << copies << " (КНИГА)" << endl;
  }
};

class Magazine : public PrintedProducts {
private:
  double page_size;
  int copies;
  int frequency;

public:
  Magazine(string title = "N/A", int pages = 0, double page_size = 0,
           int copies = 0, int frequency = 0)
      : PrintedProducts(title, pages), page_size(page_size), copies(copies),
        frequency(frequency) {}

  double get_pages_size() { return page_size; }

  void info() {
    PrintedProducts::info();
    cout << "Розмір: " << page_size << " | Тираж: " << copies
         << " | Частота: " << frequency << " р/рік (ЖУРНАЛ)" << endl;
  }
};

int main() {
  vector<PrintedProducts *> storage;
  string choice;

  do {
    cout << "1: Додати книгу\n2: Додати журнал\n3: Показати все\n0: Вихід\nВаш "
            "вибір: ";
    cin >> choice;

    if (choice == "0") {
      cout << "Вихід..." << endl;
      break;
    }

    else if (choice == "1" || choice == "2") {
      string t, a;
      int p, c, f;
      double s;

      cout << "Назва: ";
      cin >> t;

      cout << "Сторінок: ";
      cin >> p;

      cout << "Розмір сторінок: ";
      cin >> s;

      cout << "Тираж: ";
      cin >> c;

      if (choice == "1") {
        cout << "Автор: ";
        cin >> a;
        storage.push_back(new Book(t, p, a, s, c));
      } else {
        cout << "Періодичність: ";
        cin >> f;
        storage.push_back(new Magazine(t, p, s, c, f));
      }
    } else if (choice == "3") {
      if (storage.empty()) {
        cout << "Вектор порожній!\n";
        continue;
      }

      cout << "Склад вектора\n";
      for (auto ptr : storage) {
        ptr->info();
      }

      map<double, long> stats;
      for (auto ptr : storage) {
        stats[ptr->get_pages_size()] += ptr->get_pages();
      }

      cout << "Статистика по розмірах (map)\n";
      for (auto [size, total] : stats) {
        cout << "Розмір: " << size << "\nВсього: " << total << endl;
      }
    }

    else
      cout << "Неправильний вибір!" << endl;
  } while (choice != "0");

  for (auto ptr : storage) {
    delete (ptr);
  }

  return 0;
}
