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
        double rabatZaStzyrzenie_;

    public:
        Strzyzenie(int id, int idSalonu, int czasNaUsluge, double cenaBazowa,const std::string& nazwaUslugi,const std::string& dlugoscWlosow,const std::string& rodzajStrzyzenia, double rabatZaStrzyrzenie) :
            Usluga(id,
                idSalonu,
                nazwaUslugi,
                cenaBazowa,
                czasNaUsluge),
                rodzajStrzyzenia_(rodzajStrzyzenia),
                dlugoscWlosow_(dlugoscWlosow),
                rabatZaStzyrzenie_(rabatZaStrzyrzenie){}
    //gettery
    [[nodiscard]] std::string nazwaUslugi() const override { return nazwaUslugi_; }
    [[nodiscard]] double cena() const override { return cenaBazowa_; }
    [[nodiscard]] double cenaPoPodatkach(double wartoscPodatku, double rabat) const override {
            double uzytyRabat = (rabat > 0.0) ? rabat : rabatZaStzyrzenie_;
            return Usluga::cenaPoPodatkach(wartoscPodatku, uzytyRabat);
        }
    [[nodiscard]] int idUslugi() const override { return id_; }
    [[nodiscard]] std::string dlugoscWlosow() const { return dlugoscWlosow_; }
    [[nodiscard]] std::string rodzajStrzyzenia() const { return rodzajStrzyzenia_; }
};


#endif //USLUGI_FRYZJERSKIE_STRZYZENIE_H