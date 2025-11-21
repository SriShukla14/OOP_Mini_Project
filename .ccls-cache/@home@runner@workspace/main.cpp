#include <iostream>
using namespace std;
class bankAccount {
private:
  int accountNumber;
  int password;
  int balance = 0;

public:
  bankAccount(int x, int y) {
    accountNumber = x;
    password = y;
  }
  int initialBalance() {
    cout << "Enter the initial balance: ";
    cin >> balance;
    return 0;
  }
  bool check(int acc, int pass) {
    if (acc == accountNumber && pass == password) {
      return true;
    } else {
      return false;
      cout << "Invalid Account Number or Password" << endl;
    }}
  };
class choise : public bankAccount {
public:
  int choose() {
    cout << "1. withdraw \n2. deposit \n3. check balance \n4. loan \n5. exit" << endl;
    int choice;
    cout << "Enter your choice: ";
    cin >> choice;
    switch(choice) {
      case 1 :
          if(balance <= 500) {
            cout << "Insufficient balance"
          }
          }
    return 0;
  }
};
  int main() {
    int x, y;
    cout << "Enter the Account Number: ";
    cin >> x;
    cout << "Enter the Password: ";
    cin >> y;
    bankAccount b1(123456, 1234);
    if (b1.check(x, y)) {
      cout << "your ballance is: " << endl;
    }

    return 0;
  }