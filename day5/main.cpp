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
  std::size_t new_value{number};
  switch (btn.type)
  {
  case button_type::APPEND:
    new_value = number * 10 + btn.a;
    break;
  case button_type::MULTIPLY:
    new_value = number * btn.a;
    break;
  case button_type::DIVIDE:
    new_value = number / btn.a;
    break;
  case button_type::REPLACE:
  {
    auto str = std::to_string(number);
    std::replace(str.begin(), str.end(), (char)('0' + btn.a), (char)('0' + btn.b));
    new_value = (std::size_t)std::stoull(str);
    break;
  }
  case button_type::OCT:
    new_value = to_octal(number);
    break;
  case button_type::BKSP:
  {
    new_value = number / 10;
    break;
  }
  }
  return new_value > 9999 ? number : new_value;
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

  std::vector<bool> seen(10000, false);
  std::vector<std::size_t> worklist;
  seen[0] = true;
  worklist.push_back(0);

  while (!worklist.empty())
  {
    auto n = worklist.back();
    worklist.pop_back();

    for (auto const &btn : buttons)
    {
      auto m = process_button(n, btn);
      if (!seen[m])
      {
        seen[m] = true;
        worklist.push_back(m);
      }
    }
  }

  std::size_t sum_two{0};
  for (std::size_t i = 0; i < 10000; ++i)
  {
    if (seen[i])
      sum_two += i;
  }

  std::cout << "Part Two: " << sum_two << std::endl;

  return 0;
}
