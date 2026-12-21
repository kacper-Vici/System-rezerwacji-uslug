//
// Created by kacpe on 30.11.2026.
//
#include "rezerwacje/Rezerwacja.h"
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