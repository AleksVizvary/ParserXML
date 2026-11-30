#pragma once
#include "renderer.hpp"

// SDOUT:

std::ostream &operator<<(ostream &out, const vector<Atrybut> &lista);

std::ostream &operator<<(ostream &out, const vector<Token> &lista);

std::ostream &operator<<(ostream &out, const vector<Komorka> &lista);

ostream &operator<<(ostream &out, Arkusz &arkusz);

ostream &operator<<(ostream &out, const Token &token);

std::ostream &operator<<(ostream &out, const Komorka &k);
