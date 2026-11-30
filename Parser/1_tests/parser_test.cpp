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

  vector<Token> tokenySheet1 = StworzTokeny(pathSheet1);
  vector<Token> tokenyShared = StworzTokeny(pathShared);

  vector<Komorka> komorki = WyciagnijKomorki(tokenySheet1);
  // vector<Komorka> komorki_pelne =
  //     uzupelnijWspolneKomorki(komorki, tokenyShared);
  cout << komorki << endl;
  return 0;
}