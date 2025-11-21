#include <iostream>
#include <vector>
using namespace std;

class Book {
    string title;
    bool issued;
public:
    Book(string t) : title(t), issued(false) {}
    void issue() { issued = true; }
    void ret() { issued = false; }
    void display() {
        cout << title << " - " << (issued ? "Issued" : "Available") << endl;
    }
};

int main() {
    vector<Book> library = { Book("C++ Basics"), Book("OOP Concepts"), Book("Data Structures") };

    library[0].issue();
    library[1].display();
    library[0].display();
    library[0].ret();
    library[0].display();

    return 0;
}