#include "../sources/hpp/outs.hpp"
#include "../sources/hpp/utilities.hpp"
#include <vector>

using namespace std;

int main()
{

  string pathShared = "examples/sheet1.xml";
  if (!czy_istnieje_plik(pathShared))
    return 1;

  vector<Token> tokeny_Shared = StworzTokeny(pathShared);

  cout << tokeny_Shared << endl;
  return 0;
}
