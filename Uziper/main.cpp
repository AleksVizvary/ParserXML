#include <cstdlib>
#include <filesystem>

#include <iostream>
#include <ostream>
#include <string>
#include <system_error>
#include <vector>

int main() {
  namespace fs = std::filesystem;

  if (fs::exists("plik.txt")) {
    // istnieje
  }

  std::system("bash ./extract_xlsx.sh ../grafik.xlsx");

  return 0;
}