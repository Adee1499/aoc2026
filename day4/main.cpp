#include <fstream>
#include <iostream>
#include <vector>

bool is_instruction_valid(std::string const &barcode, std::size_t p)
{
  std::string pattern{};
  pattern.assign(p, '?');
  for (std::size_t i = 0; i < barcode.length(); ++i)
  {
    if (barcode[i] == '?')
      continue;
    if (pattern[i % p] == '?')
      pattern[i % p] = barcode[i];
    else if (pattern[i % p] != barcode[i])
      return false;
  }
  return true;
}

int find_instruction(std::string const &barcode)
{
  for (std::size_t p = 1; p < barcode.length(); ++p)
  {
    if (is_instruction_valid(barcode, p))
      return p;
  }
  return barcode.length();
}

int main()
{
  std::ifstream infile("input.txt");

  std::string line;
  std::vector<std::string> barcodes;
  while (std::getline(infile, line))
  {
    barcodes.push_back(line);
  }

  std::size_t instructions{0};
  for (auto const &barcode : barcodes)
  {
    instructions += find_instruction(barcode);
  }

  std::cout << "Part One: " << instructions << std::endl;

  return 0;
}
