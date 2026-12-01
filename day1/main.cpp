#include <fstream>
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

using Entry = std::pair<int, int>;
using Comparator = bool (*)(Entry const&, Entry const&);

bool cmp_asc(Entry const& a, Entry const& b)
{
  return a.second < b.second;
}

bool cmp_desc(Entry const& a, Entry const& b)
{
  return a.second > b.second;
}

std::vector<Entry> sort(std::unordered_map<int, int> const& M, Comparator cmp)
{
  std::vector<Entry> A;

  for (auto const& it : M)
  {
    A.push_back(it);
  }

  std::sort(A.begin(), A.end(), cmp);

  return A;
}

int multiply_range(std::vector<Entry> const& A, int startIndex, int endIndex)
{
  int result = A.at(startIndex).first;

  for (uint i = startIndex + 1; i <= endIndex; i++)
  {
    result *= A.at(i).first;
  }

  return result;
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

  auto sorted = sort(containers, cmp_desc);
  uint sorted_size = sorted.size();

  std::cout << "Part One: " << multiply_range(sorted, 0, 2) << std::endl;
  std::cout << "Part Two: " << multiply_range(sorted, sorted_size - 3, sorted_size - 1) << std::endl;

  return 0;
}
