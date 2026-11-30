#include "../hpp/lexer.hpp"
#include <fstream>
#include <string>
#include <vector>

// 1) Daje fkcje StworzTokeny
//  ktora z pliku xml zwraca lsite tokenow

// struct Token:
//   string nazwa = "";
//   string text = "";
//   TokenTyp typ;
//   vector<Atrybut> atrybuty;
//

// struct Atrybut:
//   string nazwa;
//   string wartosc;

namespace
{

  void nadaj_typ(Token &token, const string &chunk)
  {
    // sprawdzam, czy otwierajacy:
    if (chunk[1] != '/' && chunk[chunk.size() - 2] != '/')
      token.typ = Otwierajacy;

    // sprawdzam, czy zamykajacy
    else if (chunk[1] == '/')
      token.typ = Zamykajacy;

    // sprawdzam, czy samozamyk
    if (chunk[1] != '/' && chunk[chunk.size() - 2] == '/')
      token.typ = Samozamykajacy;
  }

  void nadaj_nazwe(Token &token, size_t &poczatek, size_t &koniec, string &chunk)
  {
    poczatek = 1;
    if (chunk.size() >= 2 && chunk[1] == '/')
      poczatek = 2;
    koniec = chunk.find_first_of(" />", poczatek);

    string nazwa = chunk.substr(poczatek, koniec - poczatek);
    token.nazwa = nazwa;
  }

  void nadaj_atrybuty(string chunk_copy, Token &token)
  {
    // chunk: <?xml version="1.0" encoding="UTF-8"?>
    //        01234567890123456789012345678901234567
    //              version="1.0"
    //              16     23
    //              _______
    //               23-16

    size_t poczatek_tag, koniec_tag, poczatek_atr, koniec_atr;

    vector<Atrybut> atrybuty;

    while (!chunk_copy.empty())
    {
      Atrybut temp;

      // szukam taga
      poczatek_tag = chunk_copy.find(" ");
      koniec_tag = chunk_copy.find("=");
      if (poczatek_tag == string::npos)
        break;
      string tag =
          chunk_copy.substr(poczatek_tag + 1, koniec_tag - poczatek_tag - 1);
      // cout << "Tag: " << tag << endl;
      // ===============

      // szukam atrybutu:
      poczatek_atr = chunk_copy.find("\"");
      koniec_atr = chunk_copy.find("\"", poczatek_atr + 1);
      if (poczatek_atr == string::npos)
        break;
      string atr =
          chunk_copy.substr(poczatek_atr + 1, koniec_atr - poczatek_atr - 1);
      // cout << "Atrybut: " << atr << endl;
      // ===============

      chunk_copy = chunk_copy.substr(koniec_atr + 1);
      // ===============
      temp.nazwa = tag;
      temp.wartosc = atr;
      atrybuty.push_back(temp);
    }
    token.atrybuty = atrybuty;
  }
} // namespace

string nazwa(TokenTyp i)
{
  switch (i)
  {
  case 0:
    return "Otwierajacy";
  case 1:
    return "Zamykajacy";

  case 2:
    return "Samozamykajacy";
  case 3:
    return "Tekst";
  case 4:
    return "Koniec Pliku";
  }
  return "Nieznany typ";
}

vector<Token> StworzTokeny(const string &path)
{

  ifstream plik(path);
  string linia;

  vector<Token> tokeny;

  while (getline(plik, linia))
  {

    while (!linia.empty())
    {

      Token token;
      // ========================================
      // dzielę linie na chunk: od '<' do '>'
      size_t poczatek = linia.find("<");
      if (poczatek == string::npos)
        break;
      size_t koniec = linia.find(">");
      if (koniec == string::npos)
        break;

      string chunk = linia.substr(poczatek, koniec - poczatek + 1);
      linia = linia.substr(koniec + 1);

      // ========================================
      // szukam, czy istnieje token TEKST:
      size_t nastepny_tag = linia.find("<");
      string tekst = linia.substr(0, nastepny_tag);
      if (nastepny_tag != string::npos)
      {
        linia = linia.substr(nastepny_tag);
      }
      else
      {
        linia.clear();
      }

      // ========================================
      // nadaje typ:
      nadaj_typ(token, chunk);

      // nadaje nazwa:
      nadaj_nazwe(token, poczatek, koniec, chunk);

      // atrybuty:
      if (chunk.find(" ") != string::npos)
      {
        nadaj_atrybuty(chunk, token);
      }

      // ========================================
      // dodaje token
      tokeny.push_back(token);

      // jezeli istnieje token TEKST, dodaje go do tokenów:
      bool zachowaj_biale_znaki = false;

      if (token.typ == Otwierajacy && token.nazwa == "t")
      {
        for (const Atrybut &atrybut : token.atrybuty)
        {
          if (atrybut.nazwa == "xml:space" &&
              atrybut.wartosc == "preserve")
          {
            zachowaj_biale_znaki = true;
            break;
          }
        }
      }

      bool zawiera_zwykly_tekst =
          tekst.find_first_not_of(" \r\t\n") != string::npos;

      if (zawiera_zwykly_tekst ||
          (zachowaj_biale_znaki && !tekst.empty()))
      {
        Token token_tekst;
        token_tekst.typ = Tekst;
        token_tekst.text = tekst;
        tokeny.push_back(token_tekst);
      }
      // ========================================
    }
  }

  return tokeny;
}
