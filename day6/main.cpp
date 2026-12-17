#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <vector>

std::map<std::size_t, std::size_t> distances_from(std::map<std::size_t, std::set<std::size_t>> const &lights,
                                                  std::size_t start)
{
  std::queue<std::size_t> queue;
  std::size_t current_light{start};
  std::set<std::size_t> visited{current_light};
  std::map<std::size_t, std::size_t> distance_map;
  queue.push(current_light);
  distance_map[current_light] = 0;
  while (!queue.empty())
  {
    current_light = queue.front();
    queue.pop();
    for (auto const &neighbour : lights.at(current_light))
    {
      if (visited.find(neighbour) == visited.end())
      {
        visited.insert(neighbour);
        queue.push(neighbour);
        distance_map[neighbour] = distance_map[current_light] + 1;
      }
    }
  }
  return distance_map;
}

int main()
{
  std::ifstream infile("input.txt");

  std::map<std::size_t, std::set<std::size_t>> lights{};
  std::string line;
  while (std::getline(infile, line))
  {
    auto dash = line.find('-');
    std::size_t light_index = std::stoul(line.substr(0, dash));
    std::istringstream rest(line.substr(dash + 1));
    std::string token;
    while (std::getline(rest, token, ','))
    {
      std::size_t cur_light = std::stoul(token);
      lights[light_index].insert(cur_light);
      lights[cur_light].insert(light_index);
    }
  }

  std::vector<std::size_t> corners{};
  for (auto const &l : lights)
  {
    if (l.second.size() == 2)
    {
      corners.push_back(l.first);
    }
  }
  std::size_t n = std::sqrt(lights.size());
  auto distance_map_c1 = distances_from(lights, corners[0]);
  auto distance_map_c2 = distances_from(lights, corners[1]);

  std::set<std::size_t> candidates;
  for (auto const &l : distance_map_c1)
  {
    if (l.second == n - 1 && l.first != corners[2] && l.first != corners[3])
      candidates.insert(l.first);
  }
  for (auto const &l : distance_map_c2)
  {
    if (l.second == n - 1 && l.first != corners[2] && l.first != corners[3])
    {
      auto p = candidates.insert(l.first);
      if (!p.second)
        std::cout << "Part One: " << l.first << std::endl;
    }
  }

  // Part Two
  // Trilateration from ID 1, 2, 3 until point 2026
  // 1 - 47,30
  // 2 - 29,59
  // 3 - 56,35
  auto distance_map_2026 = distances_from(lights, 2026);
  std::size_t distance_to_1 = distance_map_2026[1];
  std::size_t distance_to_2 = distance_map_2026[2];
  std::size_t distance_to_3 = distance_map_2026[3];

  std::cout << "Distance to 1: " << distance_to_1 << "\n";
  std::cout << "Distance to 2: " << distance_to_2 << "\n";
  std::cout << "Distance to 3: " << distance_to_3 << "\n";

  for (std::size_t x = 0; x < 100; ++x)
  {
    for (std::size_t y = 0; y < 100; ++y)
    {
      std::size_t dist_1 = std::abs((int)x - 47) + std::abs((int)y - 30);
      std::size_t dist_2 = std::abs((int)x - 29) + std::abs((int)y - 59);
      std::size_t dist_3 = std::abs((int)x - 56) + std::abs((int)y - 35);
      if (dist_1 == distance_to_1 && dist_2 == distance_to_2 && dist_3 == distance_to_3)
        std::cout << "Part Two: " << x << "," << y << "\n";
    }
  }

  return 0;
}
