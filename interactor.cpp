#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
int main() {
  std::ofstream config("config.txt");
  int len;
  std::cin >> len;
  config << len << std::endl;
  std::system("./solver");
  std::string t, s;
  while (std::cin >> t >> s) {
    config << t << std::endl;
    config << s << std::endl;
    std::system("./solver");
  }
}
