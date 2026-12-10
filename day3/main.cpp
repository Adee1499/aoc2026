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
  std::size_t grid_aligned_squares{0};
  std::size_t rotated_squares{0};
  for (std::size_t x = 0; x < line_length; ++x)
  {
    for (std::size_t y = 0; y < line_length; ++y)
    {
      if (map[y][x] != '#')
        continue;
      // Check for grid-aligned squares
      for (std::size_t i = x + 1; i < line_length; ++i)
      {
        std::size_t diff = i - x;
        if (y + diff >= line_length)
          break;
        if (map[y][i] == '#' && map[y + diff][x] == '#' && map[y + diff][i] == '#')
          grid_aligned_squares++;
      }
      // Check for rotated squares
      for (std::size_t i = x + 1; i < line_length; ++i)
      {
        for (std::size_t j = y + 1; j < line_length; ++j)
        {
          if (map[j][i] != '#')
            continue;
          std::size_t diff_x = i - x;
          std::size_t diff_y = j - y;
          if (y + diff_x >= line_length || j + diff_x >= line_length || diff_y > x || diff_y > i)
            break;
          if (map[y + diff_x][x - diff_y] == '#' && map[j + diff_x][i - diff_y] == '#')
            rotated_squares++;
        }
      }
    }
  }

  std::cout << "Part One: " << grid_aligned_squares << std::endl;
  std::cout << "Part Two: " << grid_aligned_squares + rotated_squares << std::endl;

  return 0;
}
