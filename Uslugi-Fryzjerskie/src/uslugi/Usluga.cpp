//
// Created by Kacper Krysa on 23/11/2026.
//

#include "Usluga.h"

#include <sstream>
#include <stdexcept>

#include "Koloryzacja.h"
#include "Strzyzenie.h"
#include "Stylizacja.h"

// Zapis uslugi do jednej linii pliku uslugi.txt.
// Zapisujemy cenaBazowa_ (a nie cena()), bo cena() w Koloryzacji dolicza 40 zl
// i przy kazdym zapisie i odczycie cena by rosla.
std::string Usluga::doLinii() const {
    std::ostringstream oss;
    oss << id_ << ';'
        << idSalonu_ << ';'
        << kategoria() << ';'
        << nazwaUslugi_ << ';'
        << cenaBazowa_ << ';'
        << czasNaUslugeMin_;
    return oss.str();
}

// Odczyt uslugi z jednej linii pliku uslugi.txt.
// Po polu "kategoria" wybiera, ktora podklase utworzyc.
// Pol, ktorych nie ma w pliku (rodzaj, kolor, rabat...), nie znamy,
// wiec dostaja wartosci domyslne.
std::unique_ptr<Usluga> Usluga::zLinii(const std::string& linia) {
    std::stringstream ss(linia);
    std::string idStr, idSalonuStr, kategoria, nazwa, cenaStr, czasStr;

    std::getline(ss, idStr, ';');
    std::getline(ss, idSalonuStr, ';');
    std::getline(ss, kategoria, ';');
    std::getline(ss, nazwa, ';');
    std::getline(ss, cenaStr, ';');
    std::getline(ss, czasStr, ';');

    if (idStr.empty() || czasStr.empty()) {
        throw std::invalid_argument("Niepoprawna linia uslugi: " + linia);
    }

    const int id = std::stoi(idStr);
    const int idSalonu = std::stoi(idSalonuStr);
    const double cena = std::stod(cenaStr);
    const int czas = std::stoi(czasStr);

    if (kategoria == "strzyzenie") {
        // uwaga: Strzyzenie ma inna kolejnosc argumentow (czas przed cena)
        return std::make_unique<Strzyzenie>(id, idSalonu, czas, cena, nazwa, "", "", 0.0);
    }
    if (kategoria == "koloryzacja") {
        return std::make_unique<Koloryzacja>(id, idSalonu, nazwa, cena, czas, "", "", 0.0);
    }
    if (kategoria == "stylizacja") {
        return std::make_unique<Stylizacja>(id, idSalonu, nazwa, cena, czas, "", "", 0.0);
    }

    throw std::invalid_argument("Nieznana kategoria uslugi: " + kategoria);
}