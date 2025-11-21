#include <iostream>
using namespace std;
class Animal { // Parent class or Base class
public:
  int age;
  string speices;
  void eat() { cout << "The animal is eating." << endl; }
  void showInfo() {
    cout << "Age: " << age << "\nit's species is: " << speices << endl;
  }
};
class dog : public Animal { // Child class or Derived class for dog
public:
  string breed;
  void bark() {
    cout << "The dog is barking." << endl;
    cout << "it's breed is: " << breed << endl;
  }
};
class cat : public Animal { // Child class or Derived class for cat
public:
  string breed;
  void meow() {
    cout << "The cat is meowing." << endl;
    cout << "it's breed is: " << breed << endl;
  }
};
class mouse : public Animal { // Child class or Derived class for mouse
public:
  string breed;
  void squeak() {
    cout << "The mouse is squeaking." << endl;
    cout << "it's breed is: " << breed << endl;
  }
};
class bird : public Animal { // Child class or Derived class for bird
public:
  string breed;
  void chirp() {
    cout << "The bird is chirping." << endl;
    cout << "it's breed is: " << breed << endl;
  }
};

int main() {
  dog myDog;
  myDog.age = 5;
  myDog.speices = "Canine";
  myDog.breed = "German Shepherd";

  myDog.eat();
  myDog.bark();
  myDog.showInfo();
  cout << endl;
  cat myCat;
  myCat.age = 3;
  myCat.speices = "Feline";
  myCat.breed = "Siamese";
  
  myCat.eat();
  myCat.meow();
  myCat.showInfo();
  cout << endl;
  mouse myMouse;
  myMouse.age = 3;
  myMouse.speices = "house mouse";
  myMouse.breed = "Mus musculus domesticus";

  myMouse.eat();
  myMouse.squeak();
  myMouse.showInfo();
  cout << endl;
  bird myBird;
  myBird.age = 3;
  myBird.speices = "Passeriformes";
  myBird.breed = "sparrow";

  myBird.eat();
  myBird.chirp();
  myBird.showInfo();

  return 0;
}