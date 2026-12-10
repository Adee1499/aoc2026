#include <cstddef>
#include <fstream>
#include <iostream>
#include <vector>

int main()
{
  std::ifstream infile("input.txt");

  std::string line;
  std::vector<std::string> map;
  while (std::getline(infile, line))
  {
    map.push_back(line);
  }

  std::size_t line_length{map[0].length()};
  std::size_t squares{0};
  for (std::size_t x = 0; x < line_length; ++x)
  {
    for (std::size_t y = 0; y < line_length; ++y)
    {
      if (map[y][x] != '#')
        continue;
      // Check if we have a square
      for (std::size_t i = x + 1; i < line_length; ++i)
      {
        std::size_t diff = i - x;
        if (y + diff > line_length - 1)
          break;
        if (map[y][i] == '#' && map[y + diff][x] == '#' && map[y + diff][i] == '#')
        {
          squares++;
        }
      }
    }
  }

  std::cout << "Part One: " << squares << std::endl;

  return 0;
}
