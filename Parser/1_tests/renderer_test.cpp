#include "../sources/hpp/outs.hpp"
#include "../sources/hpp/utilities.hpp"

using namespace std;

namespace ogólne
{
} // namespace ogólne

int main()
{
  string pathShared = "examples/sharedStrings.xml";
  string pathSheet1 = "examples/sheet1.xml";

  if (!czy_istnieje_plik(pathShared) || !czy_istnieje_plik(pathSheet1))
    return 1;

  Arkusz arkusz1(pathSheet1, pathShared);

  cout << arkusz1.wiersz(2) << endl;
  return 0;
}