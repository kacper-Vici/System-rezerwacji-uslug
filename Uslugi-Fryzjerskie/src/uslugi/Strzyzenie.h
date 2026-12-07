//
// Created by Kacper Krysa on 23/11/2026.
//

#ifndef USLUGI_FRYZJERSKIE_STRZYZENIE_H
#define USLUGI_FRYZJERSKIE_STRZYZENIE_H
#include <string>

#include "Usluga.h"


class Strzyzenie: public Usluga{
    private:
        std::string rodzajStrzyzenia_;
        std::string dlugoscWlosow_;
        std::string kategoria_ = "strzyzenie";
    public:
        double rabatZaStrzyzenie_;

        Strzyzenie(
            int id,
            int idSalonu,
            int czasNaUsluge,
            double cenaBazowa,
            const std::string& nazwaUslugi,
            const std::string& dlugoscWlosow,
            const std::string& rodzajStrzyzenia,
            double rabatZaStrzyrzenie);


    //gettery w pamieci
    [[nodiscard]] std::string nazwaUslugi() const override;
    [[nodiscard]] double cena() const override;
    [[nodiscard]] double cenaPoPodatkach(double wartoscPodatku, double rabat) const override;
    [[nodiscard]] int idUslugi() const override;
    [[nodiscard]] int czasMinut() const override;
    [[nodiscard]] std::string kategoria() const override;
    [[nodiscard]] std::string dlugoscWlosow() const;
    [[nodiscard]] std::string rodzajStrzyzenia() const;

};


#endif //USLUGI_FRYZJERSKIE_STRZYZENIE_H