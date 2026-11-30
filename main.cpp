#include "Parser/sources/hpp/renderer.hpp"

#include <exception>
#include <iostream>

int main(int argc, char **argv)
{
  if (argc != 1 && argc != 3)
  {
    std::cerr << "Usage: " << argv[0] << " [sheet.xml sharedStrings.xml]\n";
    return 1;
  }

  const char *sheet = argc == 3 ? argv[1] : "examples/sheet1.xml";
  const char *strings = argc == 3 ? argv[2] : "examples/sharedStrings.xml";

  try
  {
    Arkusz worksheet(sheet, strings);
    for (const auto &row : worksheet.wiersze)
      for (const auto &cell : row)
        if (!cell.zawartosc.empty() && cell.zawartosc != "--")
          std::cout << cell.indeks << ": " << cell.zawartosc << '\n';
  }
  catch (const std::exception &error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
