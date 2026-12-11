#include <fstream>
#include <iterator>
#include <regex>
#include <string>

int main() {
  std::ifstream input("input.txt");
  std::ofstream output("output.txt");
  
  std::string s((std::istreambuf_iterator<char>(input)), {});


}