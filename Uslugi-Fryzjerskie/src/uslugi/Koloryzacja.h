#ifndef USLUGI_FRYZJERSKIE_KOLORYZACJA_H
#define USLUGI_FRYZJERSKIE_KOLORYZACJA_H

#include "Usluga.h"
#include <string>

class Koloryzacja : public Usluga {
private:
    std::string rodzajKoloryzacji_;
    std::string kolorFarby_;
    double rabatZaKoloryzacje_;
    std::string kategoria_ = "koloryzacja";

public:
    Koloryzacja(
        int id,
        int idSalonu,
        const std::string& nazwaUslugi,
        double cenaBazowa,
        int czasMin,
        const std::string& rodzajKoloryzacji,
        const std::string& kolorFarby,
        double rabatZaKoloryzacje
    );

    // Gettery
    [[nodiscard]] std::string nazwaUslugi() const override;
    [[nodiscard]] double cena() const override;
    [[nodiscard]] double cenaPoPodatkach(double wartoscPodatku, double rabat) const override;
    [[nodiscard]] int idUslugi() const override;
    [[nodiscard]] int czasMinut() const override;
    [[nodiscard]] std::string kategoria() const override;
    [[nodiscard]] std::string rodzajKoloryzacji() const;
    [[nodiscard]] std::string kolorFarby() const;
    [[nodiscard]] double rabatZaKoloryzacje() const;
};

#endif // USLUGI_FRYZJERSKIE_KOLORYZACJA_H