#include <algorithm>
#include <cctype>
#include <format>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>
int main() {
  std::unordered_set<std::string> st;
  for (int i = 1; i <= 50; i++)
    for (int j = 1; j <= 1000; j++) {
      std::ifstream raw_data(
          std::format("many-small-files/files_{}/f{}", i, j));
      std::string s;
      while (raw_data >> s) {
        for (char c : s)
          if (!std::isalpha(c))
            goto end1;
        st.insert(s);
      end1:;
      }
    }
  for (const char *name : {
           "British_English",
           "CSW2019_English",
           "CSW2021_English",
           "Oxford_5000",
           "SOWPODS_English",
       }) {
    std::ifstream raw_data(std::format("Xanado/dictionaries/{}.txt", name));
    std::string s;
    while (raw_data >> s) {
      for (char c : s)
        if (!std::isalpha(c))
          goto end2;
      for (char &c : s)
        c = std::tolower(c);
      st.insert(s);
    end2:;
    }
  }
  for (int i = 1; i <= 388; i++) {
    std::ifstream raw_data(
        std::format("xwy/release_windows/dicts/en-cn/data/sort{}.ini", i));
    std::string s;
    while (std::getline(raw_data, s)) {
      std::stringstream ss(s);
      std::vector<std::string> v;
      while (ss >> s)
        v.push_back(s);
      if (v.size() != 2)
        goto end3;
      for (char c : v[0])
        if (!std::isalpha(c))
          goto end3;
      for (char &c : v[0])
        c = std::tolower(c);
      st.insert(v[0]);
    end3:;
    }
  }
  std::vector<std::string> v(st.begin(), st.end());
  std::sort(v.begin(), v.end());
  std::ofstream data("data.txt");
  for (auto &&s : v)
    data << s << '\n';
}
