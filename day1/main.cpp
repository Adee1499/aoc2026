#include <fstream>
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

bool cmp(std::pair<int, int> const& a, std::pair<int, int> const& b)
{
  return a.second > b.second;
}

std::vector<std::pair<int, int>> sort(std::unordered_map<int, int> const& M)
{
  std::vector<std::pair<int, int>> A;

  for (auto const& it : M)
  {
    A.push_back(it);
  }

  sort(A.begin(), A.end(), cmp);

  return A;
}

int main()
{
  std::ifstream infile("input.txt");
  int a;
  std::unordered_map<int, int> containers {};

  while (infile >> a)
  {
    containers[a]++;
  }

  auto sorted = sort(containers);

  int i = 0;
  int result = 0;

  for (auto const& it : sorted)
  {
    if (i == 0)
    {
      result = it.first;
    }
    else
    {
      result *= it.first;
    }
    i++;

    if (i >= 3) break;
  }

  std::cout << result << std::endl;

  return 0;
}
