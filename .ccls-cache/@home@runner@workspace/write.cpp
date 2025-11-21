#include <bits/stdc++.h>
// #include <ofstream> use this for windows compilers
using namespace std;

int main() {
  //Open a file in read mode
  ifstream file("sample.txt");
  string s;

  //Read string from the file
  file >> s;
  cout << "Read string: " << s;
  return 0;
}