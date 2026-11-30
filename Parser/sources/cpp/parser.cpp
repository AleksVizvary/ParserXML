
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

#include "../hpp/parser.hpp"

using namespace std;

// ============================================================
vector<Komorka> WyciagnijKomorki(vector<Token> tokeny)
{

  vector<Komorka> komorki;
  etapKomorki stan = Czekaj;
  KontekstTekstu kontekst = Brak;

  Komorka komorka;

  for (size_t i = 0; i < tokeny.size(); i++)
  {
    const Token &token = tokeny[i];

    // ============================================================
    // STAN: oczekiwanie na rozpoczęcie nowej komórki

    if (stan == Czekaj)
    {

      // Zwykła komórka:
      // <c r="B2" s="143" t="s">
      if (token.typ == Otwierajacy && token.nazwa == "c")
      {
        komorka = {};
        kontekst = Brak;

        for (size_t j = 0; j < token.atrybuty.size(); j++)
        {
          const auto &atrybut = token.atrybuty[j];

          if (atrybut.nazwa == "r")
          {
            komorka.indeks = atrybut.wartosc;
            pair<string, int> idx = rozszczep_indeks(komorka.indeks);
            komorka.kolumna = idx.first;
            komorka.wiersz = idx.second;
          }

          else if (atrybut.nazwa == "s")
            komorka.styl = atrybut.wartosc;

          else if (atrybut.nazwa == "t")
            komorka.rodzaj_zawartosci = atrybut.wartosc;
        }

        stan = Otwarta;
        continue;
      }

      // Pusta, samozamykająca komórka:
      // <c r="C2" s="144"/>
      if (token.typ == Samozamykajacy && token.nazwa == "c")
      {
        komorka = {};

        for (size_t j = 0; j < token.atrybuty.size(); j++)
        {
          const auto &atrybut = token.atrybuty[j];

          if (atrybut.nazwa == "r")
          {
            komorka.indeks = atrybut.wartosc;
            pair<string, int> idx = rozszczep_indeks(komorka.indeks);
            komorka.kolumna = idx.first;
            komorka.wiersz = idx.second;
          }

          else if (atrybut.nazwa == "s")
            komorka.styl = atrybut.wartosc;

          else if (atrybut.nazwa == "t")
            komorka.rodzaj_zawartosci = atrybut.wartosc;
        }

        komorki.push_back(komorka);
        continue;
      }
    }

    // ============================================================
    // STAN: wewnątrz <c> ... </c>

    else if (stan == Otwarta)
    {

      // <v>
      if (token.typ == Otwierajacy && token.nazwa == "v")
      {
        kontekst = WartoscV;
        continue;
      }

      // <t> wewnątrz tekstu inline
      if (token.typ == Otwierajacy && token.nazwa == "t")
      {
        kontekst = TekstInline;
        continue;
      }

      // Tekst znajdujący się wewnątrz <v> lub <t>
      if (token.typ == Tekst)
      {
        if (kontekst == WartoscV || kontekst == TekstInline)
        {
          komorka.zawartosc += token.text;
        }

        continue;
      }

      // </v> lub </t>
      if (token.typ == Zamykajacy &&
          (token.nazwa == "v" || token.nazwa == "t"))
      {
        kontekst = Brak;
        continue;
      }

      // </c> — komórka jest kompletna
      if (token.typ == Zamykajacy && token.nazwa == "c")
      {
        komorki.push_back(komorka);

        komorka = {};
        stan = Czekaj;
        kontekst = Brak;

        continue;
      }
    }
  }

  return komorki;
}

pair<string, int> rozszczep_indeks(string indeks)
{
  string kolumna, wiersz;

  for (size_t i = 0; i < indeks.size(); i++)
  {
    if (indeks[i] >= '0' && indeks[i] <= '9')
      wiersz += indeks[i];

    else
      kolumna += indeks[i];
  }

  pair<string, int> idx = {kolumna, stoi(wiersz)};
  return idx;
}

vector<Komorka> uzupelnijWspolneKomorki(vector<Komorka> komorki,
                                        vector<Token> wspolne)
{
  vector<string> lista_uzupelnien;
  for (size_t i = 0; i < wspolne.size(); i++)
  {
    if (wspolne[i].typ == Tekst)
      lista_uzupelnien.push_back(wspolne[i].text);
  }

  for (size_t i = 0; i < komorki.size(); i++)
  {
    if (komorki[i].rodzaj_zawartosci == "s")
    {
      int idx = stoi(komorki[i].zawartosc);
      komorki[i].zawartosc = lista_uzupelnien[idx];
    }
  }
  return komorki;
}
