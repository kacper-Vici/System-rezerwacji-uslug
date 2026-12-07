#include "Stylizacja.h"

Stylizacja::Stylizacja(
    int id,
    int idSalonu,
    const std::string& nazwaUslugi,
    double cenaBazowa,
    int czasMin,
    const std::string& rodzajStylizacji,
    const std::string& dodatatkoweStylizacje,
    double rabatZaStylizacje
) : Usluga(
        id,
        idSalonu,
        nazwaUslugi,
        cenaBazowa,
        czasMin
    ),
    rodzajStylizacji_(rodzajStylizacji),
    dodatatkoweStylizacje_(dodatatkoweStylizacje),
    rabatZaStylizacje_(rabatZaStylizacje) {
}


//gettery
[[nodiscard]] std::string Stylizacja::nazwaUslugi() const {
    return nazwaUslugi_;
}

[[nodiscard]] double Stylizacja::cena() const {
    return cenaBazowa_;
}

[[nodiscard]] int Stylizacja::idUslugi() const {
    return id_;
}


[[nodiscard]] std::string Stylizacja::kategoria() const {
    return kategoria_;
}

[[nodiscard]] int Stylizacja::czasMinut() const {
    return czasNaUslugeMin_;
}

[[nodiscard]] double Stylizacja::cenaPoPodatkach(double wartoscPodatku, double rabat) const {
    double uzytyRabat = (rabat > 0.0) ? rabat : rabatZaStylizacje_;
    return Usluga::cenaPoPodatkach(wartoscPodatku, uzytyRabat);
}


[[nodiscard]] std::string Stylizacja::rodzajStylizacji() const {
    return rodzajStylizacji_;
}

[[nodiscard]] std::string Stylizacja::dodatatkoweStylizacje() const {
    return dodatatkoweStylizacje_;
}
