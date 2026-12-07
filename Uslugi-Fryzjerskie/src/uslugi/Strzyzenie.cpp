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

 // gettery

[[nodiscard]] std::string Strzyzenie::nazwaUslugi() const {
    return Usluga::nazwaUslugi();
}

[[nodiscard]] double Strzyzenie::cena() const {
    return Usluga::cena();
}

[[nodiscard]] double Strzyzenie::cenaPoPodatkach(double wartoscPodatku, double rabat) const {
    double uzytyRabat = (rabat > 0.0) ? rabat : rabatZaStrzyzenie_;
    return Usluga::cenaPoPodatkach(wartoscPodatku, uzytyRabat);
}

[[nodiscard]] int Strzyzenie::idUslugi() const {
    return Usluga::idUslugi();
}

[[nodiscard]] std::string Strzyzenie::dlugoscWlosow() const {
    return dlugoscWlosow_;
}

[[nodiscard]] std::string Strzyzenie::rodzajStrzyzenia() const {
    return rodzajStrzyzenia_;

    // TODO: Mozna pozniej zrobic jeszcze settery do pol do ktorych beda potrzebe
}