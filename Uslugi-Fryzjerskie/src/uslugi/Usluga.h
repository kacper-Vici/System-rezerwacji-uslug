//
// Created by Kacper Krysa on 23/11/2026.
//

#ifndef USLUGI_FRYZJERSKIE_USLUGA_H
#define USLUGI_FRYZJERSKIE_USLUGA_H
#include <memory>
#include <string>


class Usluga {
protected:
    int id_ = 0;
    int idSalonu_ = 0; // po pozniejszej implementacji w poszczgolnych salonach
    int czasNaUslugeMin_ = 0;
    double cenaBazowa_ =0  ;
    std::string nazwaUslugi_;

    // Konstruktor
    Usluga(int id, int idSalonu, std::string nazwa, double cenaBazowa, int czasMin):
                id_(id),
                idSalonu_(idSalonu),
                czasNaUslugeMin_(czasMin),
                cenaBazowa_(cenaBazowa),
                nazwaUslugi_(nazwa) {}

public:
    //  destruktor
    virtual ~Usluga() = default;

    // czysta virtualna metoda polegajaca na przymusowym wprowadzeniu danych [np. musi wpisac nazwe]
    //                 ustawiona wartosc domyslna dla vatu 23% mozna ja podmienic w funkcjach dziedziczanych i wywulujacyj ja
    [[nodiscard]] virtual double cenaPoPodatkach(double wartoscPodatku = 0.23, double rabat = 0) const {
        return cenaBazowa_*(1 - rabat) * (1 + wartoscPodatku);
    }

    [[nodiscard]] virtual std::string nazwaUslugi() const = 0;
    [[nodiscard]] virtual double cena() const = 0;
    [[nodiscard]] virtual int idUslugi() const = 0;
    [[nodiscard]] virtual int czasMinut() const = 0;
    [[nodiscard]] virtual std::string kategoria() const = 0;


    // zapis i odczyt z pliku uslugi.txt
    // linia: id;idSalonu;kategoria;nazwa;cenaBazowa;czasMin
    [[nodiscard]] std::string doLinii() const;
    static std::unique_ptr<Usluga> zLinii(const std::string& linia);

    // gettery i settery
    [[nodiscard]] int idSalonu() const { return idSalonu_; }
};


#endif //USLUGI_FRYZJERSKIE_USLUGA_H