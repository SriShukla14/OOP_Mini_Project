#include <iostream>
using namespace std;
class Complex {
public:
  double real, imag;
  Complex(double r=0, double i=0) { real=r; imag=i; }
  Complex operator + (Complex const &c) {
    return Complex(real + c.real , imag + c.imag);
  }
  void display() { cout << real << "+" << imag << "i\n" ; }
};
int main() {
  Complex c1(6,2), c2(3,4);
  Complex c3 = c1 + c2;
  c3.display();
  return 0;
}