#include <array>
#include <iostream>
#include <fstream>
#include <string_view>

constexpr std::string_view pattern { "roygbv" };

std::size_t distance(std::size_t from, std::size_t to)
{
  if (from == to) return pattern.size();
  return (to + pattern.size() - from) % pattern.size();
}

int main()
{
  std::ifstream infile("input.txt");

  std::size_t position = 0;
  std::size_t travelled = 0;

  char next;
  std::array<std::size_t, pattern.size()> waypoints {};
  while (infile.get(next))
  {
    if (next == '\n') break;

    std::size_t idx = pattern.find(next);
    waypoints[idx]++;

    travelled += distance(position, idx);
    position = idx;
  }

  std::cout << "Part One: " << travelled << std::endl;

  position = 0;
  std::size_t max_distance = 0;

  for (std::size_t i = 0; i < pattern.size(); ++i)
  {
    std::size_t cur = (pattern.size() - i) % pattern.size();
    std::size_t count = waypoints.at(cur);
    if (count > 0)
    {
      max_distance += distance(position, cur);
      max_distance += (count - 1) * pattern.size();
      position = cur;
    }
  }

  std::cout << "Part Two: " << max_distance << std::endl;

  return 0;
}
