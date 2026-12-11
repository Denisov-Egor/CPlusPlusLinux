#include <fstream>
#include <string>

int main() {
  std::string s;
  bool flag = false;

  std::ifstream input("input.txt");
  std::ofstream output("output.txt");

  getline(input, s);

  for (char c : s) {
    if (c == '{')
      flag = true;
    else if (c == '}')
      flag = false;
    else if (flag)
      output << c;
  }
}


// из файла удалить коменты 