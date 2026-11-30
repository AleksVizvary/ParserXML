#include "lexer.hpp"

// 1) daje fkcje: WyciagnijKomorki
// na podstawie listy tokenów
// zwraca liste komorek

// struct Komorka
//   string kolumna;
//   int wiersz;
//   string indeks;
//   string styl;
//   string rodzaj_zawartosci;
//   string zawartosc;

// 2) daje fkcje: uzupelnijWspolneKomorki
// ktora zwraca liste uzupelnionych o SharedStrings komorki

using namespace std;

enum etapKomorki
{
  Otwarta,
  Czekaj
};
enum KontekstTekstu
{
  Brak,
  WartoscV,
  TekstInline
};

struct Komorka
{
  string kolumna;
  int wiersz;
  string indeks;
  string styl;
  string rodzaj_zawartosci;
  string zawartosc;
  int kolejnosc_w_arkusuz;
  Komorka() {};
  Komorka(string kolumna, int wiersz) : kolumna(kolumna), wiersz(wiersz)
  {
    zawartosc = "--";
    indeks = kolumna + to_string(wiersz);
  };
};

// ============================================================

vector<Komorka> WyciagnijKomorki(vector<Token> tokeny);

pair<string, int> rozszczep_indeks(string indeks);

vector<Komorka> uzupelnijWspolneKomorki(vector<Komorka> komorki,
                                        vector<Token> wspolne);
