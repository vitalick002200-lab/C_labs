/*
спадкування
сортування+-
перевантаження
динамічний масив обєктів
взагалом як у 3 лабі
*/
#include <iostream>
#include <string>

using namespace std;

class PrintedProducts {
private:
  string title;
  int pages;

public:
  PrintedProducts(string title = "test", int pages = 1) {
    this->title = title;
    this->pages = pages;

    cout << "Використанно батьківський конструктор!" << endl;
  }

  string get_title() { return title; }
  int get_pages() { return pages; }

  friend istream &operator>>(istream &res, PrintedProducts &product);
};

class Book : public PrintedProducts {
private:
  string author;
  double page_size;
  int copies;

public:
  Book(string title = "test", int pages = 1, string author = "test",
       double page_size = 1, int copies = 1)
      : PrintedProducts(title, pages) {
    this->author = author;
    this->page_size = page_size;
    this->copies = copies;

    cout << "Використано похідний конструктор!" << endl;
  }

  string get_author() { return author; }
  double get_page_size() { return page_size; }
  int get_copies() { return copies; }
  double calculate_area() { return get_pages() * page_size * copies; }

  friend istream &operator>>(istream &res, Book &book);
};

istream &operator>>(istream &res, PrintedProducts &product) {

  cout << "Введіть назву: ";
  res >> product.title;

  cout << "Введіть кількість сторінок: ";
  res >> product.pages;
  return res;
}

istream &operator>>(istream &res, Book &book) {
  res >> (PrintedProducts &)book;

  cout << "Введіть автора: "; // ім'я автора без пробілу бо все зламається
  res >> book.author;
  cout << "Введіть площу однієї сторінки: ";
  res >> book.page_size;
  cout << "Введіть кількість примірників: ";
  res >> book.copies;
  return res;
}

int main() {
  int num;
  cout << "Введіть кількість книжок: ";
  cin >> num;

  Book *library = new Book[num];
  for (int i = 0; num > i; i++) {
    cout << "Книжка #" << i + 1 << endl;
    cin >> library[i];
  }

  for (int i = 0; i < num - 1; i++) { // сортування бульбашкою (bubble sort)
    for (int j = 0; j < num - i - 1; j++) {
      if (library[j].calculate_area() < library[j + 1].calculate_area()) {
        Book temp = library[j];
        library[j] = library[j + 1];
        library[j + 1] = temp;
      }
    }
  }

  cout << "\nСумарні витрати паперу по авторах:\n";

  for (int i = 0; i < num; i++) {

    bool found = false;

    for (int k = 0; k < i; k++) { // чи ми вже рахували цього автора раніше
      if (library[k].get_author() == library[i].get_author()) {
        found = true;
        break;
      }
    }

    if (!found) { // якщо автор новий то рахуємо його суму
      double totalForAuthor = 0;
      for (int j = i; j < num; j++) {
        if (library[j].get_author() == library[i].get_author()) {
          totalForAuthor += library[j].calculate_area();
        }
      }
      cout << "Автор: " << library[i].get_author()
           << " | Витрати: " << totalForAuthor << " кв. м." << endl;
    }
  }

  cout << "\nВідсортований список книг за витратами паперу\n" << endl;
  for (int i = 0; i < num; i++) {
    cout << "Назва книги: " << library[i].get_title()
         << ".\nІм'я автора: " << library[i].get_author()
         << "\nПлоща: " << library[i].calculate_area() << " квадратних метрів\n"
         << endl;
  }

  delete[] library;
  return 0;
}