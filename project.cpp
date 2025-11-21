#include <iostream>
using namespace std;
class user {
private:
  string name;
  int age;
  int balance;
public:
  user(string name, int age) {
    this->name = name;
    this->age = age;
  }
  bool check(int pin) {
    if (pin == 9876) {
      return true;
      cout << "Welcome" << endl;
    }
    else {
      return false;
      cout << "Invalid Pin" << endl;
    }
  }
};
class emlployee : public user {
private:
  string transaction;
public:
  emlployee(string name, int age, string transation) : user(name, age) {
    this->transaction = transaction;
  }
  
};