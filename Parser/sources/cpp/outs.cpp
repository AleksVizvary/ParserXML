#include "../hpp/outs.hpp"

// SDOUT:

std::ostream &operator<<(ostream &out, const vector<Atrybut> &lista)
{
  if (lista.size() == 0)
    out << " --";

  else
    for (size_t i = 0; i < lista.size(); i++)
      out << "\n- " << lista[i].nazwa << ": \"" << lista[i].wartosc << "\"";

  return out;
}

std::ostream &operator<<(ostream &out, const vector<Token> &lista)
{
  for (size_t i = 0; i < lista.size(); i++)
  {
    Token t = lista[i];
    string wartosc = t.text;

    if (wartosc == "")
      wartosc = "--";

    out << "typ: " << nazwa(t.typ) << endl;
    out << "nazwa: " << t.nazwa << endl;
    out << "wartosc: " << wartosc << endl;
    out << "atrybuty: " << t.atrybuty << endl;

    out << endl;
  }
  return out;
}

std::ostream &operator<<(ostream &out, const vector<Komorka> &lista)
{
  //   string indeks;
  //   string rodzaj_zawartosci;
  //   string zawartosc;

  for (size_t i = 0; i < lista.size(); i++)
  {
    Komorka k = lista[i];
    out << k << endl;
  }
  return out;
}

ostream &operator<<(ostream &out, Arkusz &arkusz)
{
  for (size_t i = 0; i < arkusz.komorki.size(); i++)
  {
    if (arkusz.komorki[i].zawartosc == "")
      continue;
    out << arkusz.komorki[i].kolumna << "-" << arkusz.komorki[i].wiersz << ": "
        << arkusz.komorki[i].zawartosc << endl;
    out << "===================" << endl;
  }
  return out;
}

std::ostream &operator<<(ostream &out, const Token &token)
{
  out << "Typ: " << nazwa(token.typ) << endl;

  if (token.nazwa != "")
    out << "Nazwa: " << token.nazwa << endl;

  if (token.text != "")
    out << "Tekst: " << token.text << endl;

  if (!token.atrybuty.empty())
  {
    for (size_t i = 0; i < token.atrybuty.size(); i++)
    {
      cout << token.atrybuty[i].nazwa << ": ";
      cout << "\"" << token.atrybuty[i].wartosc << "\"" << endl;
    }
  }

  return out;
}

std::ostream &operator<<(ostream &out, const Komorka &k)
{
  string rodzaj = k.rodzaj_zawartosci;
  string zawartosc = k.zawartosc;

  if (rodzaj == "")
  {
    rodzaj = "--";
    zawartosc = "--";
  }

  out << "Adres: " << k.indeks << endl;
  out << "Rodzaj zawartosci: " << rodzaj << endl;
  out << "Zawartosc: " << zawartosc << endl;
  out << endl;
  return out;
}
