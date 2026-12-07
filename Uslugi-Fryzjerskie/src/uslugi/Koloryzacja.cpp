#include "Koloryzacja.h"

Koloryzacja::Koloryzacja(
    int id,
    int idSalonu,
    const std::string& nazwaUslugi,
    double cenaBazowa,
    int czasMin,
    const std::string& rodzajKoloryzacji,
    const std::string& kolorFarby,
    double rabatZaKoloryzacje
) : Usluga(
        id,
        idSalonu,
        nazwaUslugi,
        cenaBazowa,
        czasMin
    ),
    rodzajKoloryzacji_(rodzajKoloryzacji),
    kolorFarby_(kolorFarby),
    rabatZaKoloryzacje_(rabatZaKoloryzacje) {
}

[[nodiscard]] std::string Koloryzacja::nazwaUslugi() const {
    return Usluga::nazwaUslugi();
}

[[nodiscard]] double Koloryzacja::cena() const {
    return Usluga::cena();
}

[[nodiscard]] double Koloryzacja::cenaPoPodatkach(double wartoscPodatku, double rabat) const {
    double uzytyRabat = (rabat > 0.0) ? rabat : rabatZaKoloryzacje_;
    return Usluga::cenaPoPodatkach(wartoscPodatku, uzytyRabat);
}

[[nodiscard]] int Koloryzacja::idUslugi() const {
    return Usluga::idUslugi();
}

[[nodiscard]] std::string Koloryzacja::rodzajKoloryzacji() const {
    return rodzajKoloryzacji_;
}

[[nodiscard]] std::string Koloryzacja::kolorFarby() const {
    return kolorFarby_;
}

[[nodiscard]] double Koloryzacja::rabatZaKoloryzacje() const {
    return rabatZaKoloryzacje_;
}