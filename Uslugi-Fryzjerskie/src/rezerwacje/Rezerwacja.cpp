//
// Created by kacpe on 30.11.2026.
//
#include "rezerwacje/Rezerwacja.h"

// Przeksztalcanie godziny na minuty
int Rezerwacja::Termin::naMinuty(const std::string& hhmm) {
    const auto dwukropek = hhmm.find(':');
    std::string godzTekst = hhmm.substr(0, dwukropek);
    std::string minTekst = hhmm.substr(dwukropek + 1);
    int godz = std::stoi(godzTekst);
    int min = std::stoi (minTekst);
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