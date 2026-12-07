//
// Created by Kacper Krysa on 23/11/2026.
//

#ifndef USLUGI_FRYZJERSKIE_STYLIZACJA_H
#define USLUGI_FRYZJERSKIE_STYLIZACJA_H
#include "Usluga.h"


class Stylizacja: public Usluga {
    private:
        std::string rodzajStylizacji_;
        std::string dodatatkoweStylizacje_;
        std::string kategoria_ = "stylizacja";
    public:
        double rabatZaStylizacje_;

    Stylizacja(
        int id,
        int idSalonu,
        const std::string& nazwaUslugi,
        double cenaBazowa,
        int czasMin,
        const std::string& rodzajStylizacji,
        const std::string& dodatatkoweStylizacje,
        double rabatZaStylizacje);

    //gettery

    [[nodiscard]] std::string nazwaUslugi() const override;
    [[nodiscard]] double cena() const override;
    [[nodiscard]] double cenaPoPodatkach(double wartoscPodatku, double rabat) const override;
    [[nodiscard]] int idUslugi() const override;
    [[nodiscard]] int czasMinut() const override;
    [[nodiscard]] std::string kategoria() const override;
    [[nodiscard]] std::string rodzajStylizacji() const;
    [[nodiscard]] std::string dodatatkoweStylizacje() const;
};


#endif //USLUGI_FRYZJERSKIE_STYLIZACJA_H
