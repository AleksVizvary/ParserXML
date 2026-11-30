#include "parser.hpp"
#include "utilities.hpp"

using namespace std;

class Arkusz
{

  vector<string> kolumny_idx;

public:
  int ilosc_wierszy;
  int ilsoc_kolumn;

  vector<Komorka> komorki;
  vector<vector<Komorka>> kolumny;
  vector<vector<Komorka>> wiersze;

  Arkusz();
  Arkusz(string pathSheet1, string pathShared)
  {
    if (!czy_istnieje_plik(pathSheet1) || !czy_istnieje_plik(pathShared))
      return;

    vector<Token> tokenySheet1 = StworzTokeny(pathSheet1);
    vector<Token> tokenyShared = StworzTokeny(pathShared);

    vector<Komorka> nieuzupelnione_komorki = WyciagnijKomorki(tokenySheet1);
    komorki =
        uzupelnijWspolneKomorki(nieuzupelnione_komorki, tokenyShared);

    obsluz_konstruktor();
  }
  Arkusz(vector<Komorka> newKomorki) : komorki(std::move(newKomorki))
  {
    obsluz_konstruktor();
  }

  // --------------------------------------

private:
  void obsluz_konstruktor()
  {

    sortuj_komorki();

    dodaj_oznaczenia_kolumn();
    znajdz_ilosc_kolunn();
    znajdz_ilosc_wierszy();

    uzupelnij_puste_komorki();

    sortuj_komorki();

    utworz_kolumny();
    utworz_wiersze();

    znajdz_ilosc_kolunn();
    znajdz_ilosc_wierszy();
  }
  //
  // dodaje do list:
  //  vector<int> wiersze_idx;
  //  vector<string> kolumny_idx;
  // oznaczenia istniejących juz komórek
  void dodaj_oznaczenia_kolumn();

  // ustatala ilsoc kolumn i wierszy; od 0 do maks;
  void znajdz_ilosc_wierszy();
  void znajdz_ilosc_kolunn();

  // sortuje gotowe komorki
  void sortuj_komorki();

  void utworz_kolumny();
  void utworz_wiersze();

  // wypełnia brakujące wiersze, zeby Arkusz.wiersz[3] zwrocil 3 wiersz;
  void uzupelnij_puste_komorki();

  // --------------------------------------

public:
  Komorka cell(string adres);
  vector<Komorka> kolumna(int i);
  vector<Komorka> kolumna(string kolumna);
  vector<Komorka> wiersz(int i);

  friend ostream &operator<<(ostream &out, Arkusz &arkusz);
};
