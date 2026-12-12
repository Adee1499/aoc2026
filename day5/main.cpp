#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

enum class button_type
{
  APPEND,
  MULTIPLY,
  DIVIDE,
  REPLACE,
  OCT,
  BKSP
};

struct button
{
  button_type type;
  int a;
  int b;
};

button parse_button(std::string const &line)
{
  if (line == "[oct]")
    return {button_type::OCT, 0, 0};
  if (line == "[bksp]")
    return {button_type::BKSP, 0, 0};
  if (line.at(1) == '*')
    return {button_type::MULTIPLY, line.at(2) - '0', 0};
  if (line.at(1) == '/')
    return {button_type::DIVIDE, line.at(2) - '0', 0};
  if (line.find("->") != std::string::npos)
    return {button_type::REPLACE, line.at(1) - '0', line.at(4) - '0'};
  return {button_type::APPEND, line.at(1) - '0', 0};
}

std::size_t to_octal(std::size_t number)
{
  std::size_t result{0}, place{1};
  while (number > 0)
  {
    result += (number % 8) * place;
    place *= 10;
    number /= 8;
  }
  return result;
}

std::size_t process_button(std::size_t number, button btn)
{
  switch (btn.type)
  {
  case button_type::APPEND:
    return number * 10 + btn.a;
  case button_type::MULTIPLY:
    return number * btn.a;
  case button_type::DIVIDE:
    return number / btn.a;
  case button_type::REPLACE:
  {
    auto str = std::to_string(number);
    std::replace(str.begin(), str.end(), (char)('0' + btn.a), (char)('0' + btn.b));
    return (std::size_t)std::stoull(str);
  }
  case button_type::OCT:
    return to_octal(number);
  case button_type::BKSP:
  {
    return number / 10;
  }
  }
  return number;
}

int main()
{
  std::ifstream infile("input.txt");

  std::string line;
  std::vector<button> buttons{};
  char next;
  while (infile.get(next))
  {
    if (next == ' ' || next == '\n')
    {
      buttons.push_back(parse_button(line));
      line.resize(0);
    }
    else
      line.push_back(next);
  }

  std::set<std::size_t> possible_numbers;

  for (auto const &a : buttons)
  {
    auto n1 = process_button(0, a);
    possible_numbers.insert(n1);
    for (auto const &b : buttons)
    {
      auto n2 = process_button(n1, b);
      possible_numbers.insert(n2);
      for (auto const &c : buttons)
      {
        auto n3 = process_button(n2, c);
        possible_numbers.insert(n3);
      }
    }
  }

  std::size_t sum{0};

  for (auto i : possible_numbers)
  {
    sum += i;
  }

  std::cout << "Part One: " << sum << std::endl;

  return 0;
}
