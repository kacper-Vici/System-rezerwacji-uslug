//
// Created by kacpe on 30.11.2026.
//

#ifndef USLUGI_FRYZJERSKIE_REZERWACJA_H
#define USLUGI_FRYZJERSKIE_REZERWACJA_H
#include <string>

class Rezerwacja {
public:
    class Termin {  //klasa wewnetrzna, przedzial czasu jedenj wizyty w danym dniu.
    public:
        Termin(std::string data, int poczatek, int koniec); //tworzy termin, data w formacie rok,miesiac,dzien, godzina w minutach od polnocy
        bool kolidujeZ(const Termin& inny) const; //daje true, gdy terminy sa tego samego dnia i godziny na siebie nachodza (jedna wizyta sie konczy a druga zaczyna
        const std::string& data() const;
        int poczatek() const;                    // data i godziny w minutach od polnocy
        int koniec() const;
        std::string godziny() const; //godziny jako tekst do wyswietlenia
        static int naMinuty (const std::string& hhmm);
        static std::string naGodzine(int minuty);
    private:
        std::string data_;
        int poczatek_, koniec_;
    };
    enum class Status { Aktywna, Anulowana };
};


#endif //USLUGI_FRYZJERSKIE_REZERWACJA_H
