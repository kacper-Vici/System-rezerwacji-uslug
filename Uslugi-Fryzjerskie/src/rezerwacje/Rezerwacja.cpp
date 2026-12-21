//
// Created by kacpe on 30.11.2026.
//
#include "rezerwacje/Rezerwacja.h"
#include <sstream>
#include <vector>
#include <stdexcept>
Rezerwacja::Rezerwacja(int id, int idFryzjera, int idUslugi, Termin termin, std::string klient,
                       std::string telefon, double cena, Status status)
                           : id_(id), idFryzjera_(idFryzjera), idUslugi_(idUslugi), termin_(termin), klient_(klient),
                            telefon_(telefon), cena_(cena), status_(status) {
}

int Rezerwacja::id() const { return id_; }
int Rezerwacja::idFryzjera() const { return idFryzjera_; }
int Rezerwacja::idUslugi() const { return idUslugi_; }
const Rezerwacja::Termin& Rezerwacja::termin() const { return termin_; }
const std::string& Rezerwacja::klient() const { return klient_; }
const std::string& Rezerwacja::telefon() const { return telefon_; }
double Rezerwacja::cena() const { return cena_; }
Rezerwacja::Status Rezerwacja::status() const { return status_; }

bool Rezerwacja::aktywna() const {
    return status_ == Rezerwacja::Status::Aktywna;
}
void Rezerwacja::anuluj() {
    status_ = Rezerwacja::Status::Anulowana;
}

std::string Rezerwacja::doLinii() const {
    std::ostringstream linia;
    linia << id_ << ';' << idFryzjera_ << ';' << idUslugi_ << ';'
    << termin_.data() << ';' << Termin::naGodzine(termin_.poczatek()) << ';'
    << Termin::naGodzine(termin_.koniec()) << ';' << klient_ << ';' << telefon_ << ';' << cena_ << ';'
    << (aktywna() ? "aktywna" : "anulowana");
    return linia.str();
}

Rezerwacja Rezerwacja::zLinii(const std::string& linia) {
    // tnie linię po ';' na 10 kawałków
    std::istringstream strumien(linia);
    std::vector<std::string> pola;
    std::string pole;
    while (std::getline(strumien, pole, ';')) {
        pola.push_back(pole);
    }
    if (pola.size() != 10) {
        throw std::invalid_argument("Zla linia w rezerwacje.txt" + linia);
    }

    // z kawalkow 3,4,5 tworzymy termin
    Termin termin(pola[3], Termin::naMinuty(pola[4]), Termin::naMinuty(pola[5]));
    Status status = (pola[9] == "aktywna") ? Status::Aktywna : Status::Anulowana;
    // budowa rezerwacji
    return Rezerwacja(std::stoi(pola[0]), std::stoi(pola[1]), std::stoi(pola[2]), termin,
        pola[6], pola[7], std::stod(pola[8]), status);


}