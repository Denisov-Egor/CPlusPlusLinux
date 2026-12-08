#include <string>
#include <cctype>
#include <fstream>

int main()
{
  std::ifstream input("input.txt");
  std::ofstream output("output.txt");

  std::string s;

  while (input >> s)
  {
    if (isupper(s[0]))
    {
      output << s << '\n';
    }
  }
}