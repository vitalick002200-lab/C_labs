#include <cstddef>
#include <cstdlib>
#include <iostream>

using namespace std;

class A {
  int x;

public:
  A(int x = 0) {
    cout << "A(int) = " << x << endl;
    this -> x = x;
  }
  void print() { cout << x << endl; }
  ~A() { cout << "~A = " << x << endl; }

  void *operator new(size_t size) {
    cout << "A::new(size_t size)" << endl;
    return malloc(size);
  }

  void operator delete(void *p) {
    cout << "A::delete(void *p)" << endl;
    free(p);
  }

  void *operator new[](size_t size) {
    cout << "A::new[] (size_t size)" << endl;
    return malloc(size);
  }

  void operator delete[](void *p) {
    cout << "A::delete[] (void *p)" << endl;
    free(p);
  }
};

int main() {
  A *p = new A(1);
  p->print();
  delete p;

  cout << "--- Array Section ---" << endl;
  A *q = new A[4];
  for (int i = 0; i < 4; i++) {
    q[i] = A(i + 1);
  }
  delete[] q;

  return 0;
}