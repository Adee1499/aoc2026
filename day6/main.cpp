#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>

struct Light
{
  int x, y;
};

constexpr Light target1{47, 30}, target2{29, 59}, target3{56, 35};
constexpr std::size_t query_id = 2026;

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

Light orient(std::size_t k, Light l, int n)
{
  switch (k)
  {
  case 0:
    return {l.x, l.y};
  case 1:
    return {l.y, n - 1 - l.x};
  case 2:
    return {n - 1 - l.x, n - 1 - l.y};
  case 3:
    return {n - 1 - l.y, l.x};
  case 4:
    return {l.x, n - 1 - l.y};
  case 5:
    return {n - 1 - l.y, n - 1 - l.x};
  case 6:
    return {n - 1 - l.x, l.y};
  case 7:
    return {l.y, l.x};
  default:
    return l;
  }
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

  std::set<std::size_t> corners{};
  for (auto const &l : lights)
  {
    if (l.second.size() == 2)
    {
      corners.insert(l.first);
    }
  }
  int n = static_cast<int>(std::sqrt(lights.size()));
  std::size_t first_corner{*corners.begin()};
  auto distance_map_c1 = distances_from(lights, first_corner);

  std::size_t adjacent_corner{0};
  for (auto c : corners)
  {
    if (distance_map_c1.at(c) == n - 1)
    {
      adjacent_corner = c;
      break;
    }
  }

  auto distance_map_c2 = distances_from(lights, adjacent_corner);

  std::map<std::size_t, Light> local_coords;
  for (auto const &l : distance_map_c1)
  {
    int x = (l.second + distance_map_c2[l.first] - (n - 1)) / 2;
    int y = (l.second - distance_map_c2[l.first] + (n - 1)) / 2;
    local_coords[l.first] = {x, y};
    if (x == (n - 1) / 2 && y == (n - 1) / 2)
      std::cout << "Part One: " << l.first << std::endl;
  }

  for (std::size_t k = 0; k <= 7; ++k)
  {
    Light l1 = orient(k, local_coords[1], n);
    int shift_x = target1.x - l1.x;
    int shift_y = target1.y - l1.y;
    auto l2 = orient(k, local_coords[2], n);
    auto l3 = orient(k, local_coords[3], n);
    if (l2.x + shift_x == target2.x && l2.y + shift_y == target2.y && l3.x + shift_x == target3.x &&
        l3.y + shift_y == target3.y)
    {
      auto l2026 = orient(k, local_coords[query_id], n);
      std::cout << "Part Two: x=" << l2026.x + shift_x << ",y=" << l2026.y + shift_y << "\n";
    }
  }

  return 0;
}
