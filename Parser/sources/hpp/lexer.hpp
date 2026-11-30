#include <iostream>
#include <ostream>
#include <string>
#include <vector>
#include "utilities.hpp"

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

using namespace std;

enum TokenTyp
{
  Otwierajacy,
  Zamykajacy,
  Samozamykajacy,
  Tekst,
  KoniecPliku
};

struct Atrybut
{
  string nazwa;
  string wartosc;
};

struct Token
{
  string nazwa = "";
  string text = "";
  TokenTyp typ;
  vector<Atrybut> atrybuty;

  friend ostream &operator<<(ostream &out, const Token &token);
};

string nazwa(TokenTyp i);

vector<Token> StworzTokeny(const string &path);
