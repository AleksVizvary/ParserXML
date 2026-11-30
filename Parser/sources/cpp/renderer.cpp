#include "../hpp/renderer.hpp"
#include <algorithm>
#include <stdexcept>

// Klasa Arkusz
// Publicznie daje dostęp do:
// trzyma posortowane komorki       - vector<Komorka> komorki;
// trzyma posortowane listy komorek - vector<vector<Komorka>> kolumny;
// trzyma posortowane listy komorek - vector<vector<Komorka>> wiersze;

// Prywatnie jest dostęp do:
// ilosci wierszy  - int wiersze_idx
// oznaczen kolumn - vector<string> kolumny_idx;

using namespace std;

// 1.
void Arkusz::dodaj_oznaczenia_kolumn()
{
  // REZERWUJE MIEJSCE NA KOLEJNE OZNACZENIA KOLUMN
  kolumny_idx.reserve(komorki.size());

  // DODAJE KOLEJNE OZNACZENIA KOLUMN:
  for (size_t i = 0; i < static_cast<unsigned int>(komorki.size()); i++)
    kolumny_idx.push_back(komorki[i].kolumna);

  // PRZYCINAM NIEPOTRZEBNE OZNACZENIA KOLUMN:
  std::sort(kolumny_idx.begin(), kolumny_idx.end(),
            [](const string &a, const string &b)
            {
              if (a.length() != b.length())
              {
                return a.length() < b.length();
              }
              return a < b;
            });

  kolumny_idx.erase(std::unique(kolumny_idx.begin(), kolumny_idx.end()),
                    kolumny_idx.end());
}

// 2. Dla indeksu "AB12" zwraca int 28
int znajdz_numer_kolumny(string indeks_litery)
{
  if (indeks_litery.size() == 1)
  {
    int wynik = indeks_litery[0] - 'A' + 1;
    return wynik;
  }
  else
  {
    char mnoznik = indeks_litery.front() - 'A' + 1;
    indeks_litery.erase(0, 1);

    return (26 * mnoznik + znajdz_numer_kolumny(indeks_litery));
  }
}

int columnAdresToInt(string indeks_litery)
{
  return znajdz_numer_kolumny(indeks_litery);
}

// 3. Znajduje docelową ilosc kolumn - ustala ilość od 0 do najw idx;
void Arkusz::znajdz_ilosc_kolunn()
{
  string najwyzsza_kolumna = kolumny_idx[kolumny_idx.size() - 1];
  ilsoc_kolumn = znajdz_numer_kolumny(najwyzsza_kolumna);
}

// 4. Znajduje docelową ilosc wierszy - ustala ilość od 0 do najw idx;
void Arkusz::znajdz_ilosc_wierszy()
{
  // TWORZE INT ILOSC_WIERSZY - ZAKRES OZNACZEN WIERSEZY:
  int najw_wiersz_idx = 0;
  for (const Komorka &komorka : komorki)
    najw_wiersz_idx = std::max(najw_wiersz_idx, komorka.wiersz);

  ilosc_wierszy = najw_wiersz_idx;
  // ================
}

// 5. sortuje istniejące komórki po:
// oznaczeniach kolumn oraz numerach wierszy:
void Arkusz::sortuj_komorki()
{
  std::sort(komorki.begin(), komorki.end(),

            [](const Komorka &a, const Komorka &b)
            {
              if (a.kolumna == b.kolumna)
                return a.wiersz < b.wiersz;

              else if (a.kolumna.length() != b.kolumna.length())
                return a.kolumna.length() < b.kolumna.length();

              return a.kolumna < b.kolumna;
            });
}

// 6. tworzy listy list komórek
void Arkusz::utworz_kolumny()
{
  int j = 0;
  kolumny.resize(kolumny_idx.size());

  for (size_t i = 0; i < kolumny_idx.size(); i++)
  {
    string col_idx = kolumny_idx[i];

    while (j < static_cast<int>(komorki.size()) && komorki[j].kolumna == col_idx)
    {
      kolumny[i].push_back(komorki[j]);
      j++;
    }
  }
}

// 7. tworzy listy list komórek
void Arkusz::utworz_wiersze()
{
  wiersze.clear();
  wiersze.resize(ilosc_wierszy + 1);

  for (size_t i = 0; i <= static_cast<size_t>(ilosc_wierszy); i++)

    for (const Komorka &komorka : komorki)
    {
      if (komorka.wiersz == static_cast<int>(i))
        wiersze[i].push_back(komorka);
    }
}

// 8. Dla liczby 28 zwraca indeks "AB"
string znajdz_oznaczenie_kolumny(int idx)
{
  if (idx <= 0)
    throw invalid_argument("idx <= 0");
  // 28 = AB
  // 28 % 26 = 1 + 2
  //  2 % 26 = 0 + 2
  idx--;
  int reszta = idx % 26;
  int iloraz = idx / 26;

  char litera = 'A' + reszta;

  if (iloraz == 0)
    return string(1, litera);

  else
    return znajdz_oznaczenie_kolumny(iloraz) + litera;
}
// 9. Szuka, czy dana komorka istnieje w liscie komorek;
bool sprawdz_czy_istnieje_taka_komorka(const vector<Komorka> &lista_komorek, const Komorka &k2)
{
  for (Komorka k1 : lista_komorek)
    if (k1.indeks == k2.indeks)
      return true;
  return false;
}
// 9. Dodaje "puste" wiersze
void Arkusz::uzupelnij_puste_komorki()
{
  for (int w = 1; w <= ilosc_wierszy; w++)
    for (int k = 1; k <= ilsoc_kolumn; k++)
    {
      Komorka temp = Komorka(znajdz_oznaczenie_kolumny(k), w);
      if (!sprawdz_czy_istnieje_taka_komorka(komorki, temp))
        komorki.push_back(temp);
    }
}

Komorka Arkusz::cell(string adres)
{
  pair<string, int> idx = rozszczep_indeks(adres);

  for (size_t i = 0; i < komorki.size(); i++)
    if (idx.first == komorki[i].kolumna && idx.second == komorki[i].wiersz)
      return komorki[i];

  throw std::out_of_range("Nie znaleziono komorki: " + adres);
}

// ODNOSZENIE SIĘ DO KOMOREK, KOLUMN, WIERSZY:
vector<Komorka> Arkusz::kolumna(int i) { return kolumny[i]; }

vector<Komorka> Arkusz::kolumna(string nazwa)
{
  for (size_t i = 0; i < kolumny_idx.size(); i++)
    if (kolumny_idx[i] == nazwa)
      return kolumny[i];

  throw out_of_range("Nie znaleziono kolumny: " + nazwa);
}

vector<Komorka> Arkusz::wiersz(int numer)
{
  for (size_t i = 0; i <= static_cast<size_t>(ilosc_wierszy); i++)
  {
    if (i == static_cast<size_t>(numer))
      return wiersze[i];
  }

  throw out_of_range("Nie znaleziono wiersza: " + to_string(numer));
}

// Trzeba znaleźć, ile jest w sumie kolumn;
// naprawia off by one problem;
// szukamy ilości kolumn,
// bazując na najwyzszym istniejącym indeksie kolumn;
