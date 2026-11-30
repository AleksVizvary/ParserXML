#include "../sources/hpp/outs.hpp"

using namespace std;

namespace ogólne
{
} // namespace ogólne

int main()
{
    string pathShared = "examples/sharedStrings.xml";
    string pathSheet1 = "examples/sheet1.xml";

    vector<Token> tokenySheet1 = StworzTokeny(pathSheet1);
    vector<Token> tokenyShared = StworzTokeny(pathShared);

    vector<Komorka> komorki = WyciagnijKomorki(tokenySheet1);
    vector<Komorka> komorki_pelne =
        uzupelnijWspolneKomorki(komorki, tokenyShared);
    cout << komorki_pelne << endl;
    return 0;
}