#include <filesystem>
#include <iostream>
#include "../hpp/utilities.hpp"

using namespace std;

bool czy_istnieje_plik(const string &sciezka)
{
    error_code error;
    bool plik_istnieje = std::filesystem::exists(sciezka, error);
    if (error)
    {
        cerr << "Blad sprawdzania sciezki:\n";
        cerr << error.message() << endl;
        return false;
    }
    else if (!plik_istnieje)
    {
        cerr << "Podana sciezka nie istnieje:\n";
        cerr << filesystem::absolute(sciezka) << endl;
        return false;
    }
    return true;
}