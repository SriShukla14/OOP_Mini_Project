#include <iostream>
using namespace std;

class product {                                  // class for products
public:
  string name;
  int cost;

  void display() {
    cout << "name: " << name << "\t cost; " << cost << endl;
  }
};
int bill(int x, int n) {                                // function to calculate discount
  if (x > 1000) {
    cout << "you have bought "<< n << "products" << endl;
    
    cout << "you have 100Rs discount" << endl;
  }
  else {
    cout << "there is no discount" << endl;
  }
  return 0;
}

int main() {                                      // main function
  cout << "welcome to the shop" << endl;

  product p1;
  p1.name = "A";
  p1.cost = 500;

  product p2;
  p2.name = "B";
  p2.cost = 500;

  product p3;
  p3.name = "C";
  p3.cost = 600;
  
  bill(int n == 3 \n x == p1.cost + p2.cost + p3.cost);
  return 0;
}