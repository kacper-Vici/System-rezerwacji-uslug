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

    public:
        Strzyzenie(int id, int idSalonu, int czasNaUsluge, double cenaBazowa,const std::string& nazwaUslugi,const std::string& dlugoscWlosow,const std::string& rodzajStrzyzenia) :
            Usluga(id,
                idSalonu,
                nazwaUslugi,
                cenaBazowa,
                czasNaUsluge),
                rodzajStrzyzenia_(rodzajStrzyzenia),
                dlugoscWlosow_(dlugoscWlosow) {}

    [[nodiscard]] std::string nazwaUslugi() const override { return nazwaUslugi_; }
    [[nodiscard]] double cena() const override { return cenaBazowa_; }
};


#endif //USLUGI_FRYZJERSKIE_STRZYZENIE_H