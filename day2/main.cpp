#include <iostream>
#include <fstream>
#include <string_view>

constexpr std::string_view pattern { "roygbv" };

uint get_distance_between_waypoints(char current, char next)
{
  if (current == next) return pattern.size();

  uint dist = pattern.find(next) + pattern.size() - pattern.find(current);

  return dist % pattern.size();
}

int main()
{
  std::ifstream infile("input.txt");

  char position = pattern[0];
  uint travelled = 0;

  char next;
  while (infile.get(next))
  {
    if (next == '\n') break;

    travelled += get_distance_between_waypoints(position, next);
    position = next;
  }

  std::cout << "Part One: " << travelled << std::endl;

  return 0;
}
