#include "rezerwacje/Rezerwacja.h"

// Przeksztalcanie godziny na minuty
int Rezerwacja::Termin::naMinuty(const std::string &hhmm) {
    const auto dwukropek = hhmm.find(':');
    std::string godzTekst = hhmm.substr(0, dwukropek);
    std::string minTekst = hhmm.substr(dwukropek + 1);
    int godz = std::stoi(godzTekst);
    int min = std::stoi(minTekst);
    return godz * 60 + min;
}

// Przeksztalcanie minuty na godziny
std::string Rezerwacja::Termin::naGodzine(int minuty) {
    int godz = minuty / 60;
    int min = minuty % 60;
    std::string wynik;
    if (godz < 10) wynik += '0';
    wynik += std::to_string(godz);
    wynik += ':';
    if (min < 10) wynik += '0';
    wynik += std::to_string(min);
    return wynik;
}

// Zapisywanie danych do pól z godziną
Rezerwacja::Termin::Termin(std::string data, int poczatek, int koniec) : data_(data), poczatek_(poczatek),
                                                                         koniec_(koniec) {
}

//Gettery
const std::string &Rezerwacja::Termin::data() const { return data_; }
int Rezerwacja::Termin::poczatek() const { return poczatek_; }
int Rezerwacja::Termin::koniec() const { return koniec_; }

// Wywolanie godzin np. "10:00-12:00"
std::string Rezerwacja::Termin::godziny() const {
    return naGodzine(poczatek_) + "-" + naGodzine(koniec_);
}

//Czy dwa terminy na siebie nachodza
bool Rezerwacja::Termin::kolidujeZ(const Termin &inny) const {
    if (data_ != inny.data_) return false;
    return poczatek_ < inny.koniec_ && koniec_ > inny.poczatek_;
}
