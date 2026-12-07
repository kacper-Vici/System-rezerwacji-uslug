//
// Created by Kacper Krysa on 23/11/2026.
//

#include "Strzyzenie.h"

Strzyzenie::Strzyzenie(
    int id,
    int idSalonu,
    int czasNaUsluge,
    double cenaBazowa,
    const std::string& nazwaUslugi,
    const std::string& dlugoscWlosow,
    const std::string& rodzajStrzyzenia,
    double rabatZaStrzyzenie
        ) : Usluga(
        id,
        idSalonu,
        nazwaUslugi,
        cenaBazowa,
        czasNaUsluge),
        rodzajStrzyzenia_(rodzajStrzyzenia),
        dlugoscWlosow_(dlugoscWlosow),
        rabatZaStrzyzenie_(rabatZaStrzyzenie) {

        //ustawienie wartosci
}