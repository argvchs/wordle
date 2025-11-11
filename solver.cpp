#include <flat_map>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <vector>
struct filter {
  char target;
  std::vector<int> positive;
  std::vector<int> negative;
  int count;
  bool fixed_count;
  constexpr bool operator()(std::string_view sv) const {
    for (int i : positive)
      if (sv[i] != target)
        return false;
    for (int i : negative)
      if (sv[i] == target)
        return false;
    int x = 0;
    for (char ch : sv)
      if (ch == target)
        ++x;
    if (fixed_count)
      return x == count;
    return x >= count;
  }
};
constexpr auto filter_from_string(std::string_view tv, std::string_view sv) {
  std::flat_map<char, filter> mp;
  for (int i = 0; i < std::ssize(tv); i++) {
    char target = tv[i];
    char status = sv[i];
    if (!mp.contains(target))
      mp[target].target = target;
    switch (status) {
    case '.':
      mp[target].negative.push_back(i);
      mp[target].fixed_count = true;
      break;
    case '*':
      mp[target].negative.push_back(i);
      ++mp[target].count;
      break;
    case '#':
      mp[target].positive.push_back(i);
      ++mp[target].count;
      break;
    }
  }
  return mp.values();
}
int main() {
  std::ifstream config("config.txt");
  int len;
  config >> len;
  std::vector<filter> fs;
  std::string s, t;
  while (config >> t >> s)
    fs.append_range(filter_from_string(t, s));
  std::ifstream data("data.txt");
  int x = 0;
  while (data >> s) {
    if (std::ssize(s) != len)
      goto end;
    for (auto &&f : fs)
      if (!f(s))
        goto end;
    std::cout << x << ' ' << s << std::endl;
    if (++x >= 10) {
      break;
    }
  end:;
  }
  std::cout << std::endl;
}
