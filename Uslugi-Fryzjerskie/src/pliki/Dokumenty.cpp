//
// Created by slawe on 30.11.2026.
//

#include "Dokumenty.h"

#include <filesystem>
#include <fstream>
#include <iomanip>

void Dokument::zapiszDoPliku(const std::string& folder) const {
    std::filesystem::create_directory(folder);
    const std::filesystem::path sciezka = std::filesystem::path(folder)/nazwaPliku();
    std::ofstream plik(sciezka);
    if (!plik.is_open()) {
        return;
    }
    wypisz(plik);
}
PotwierdzenieWizyty::PotwierdzenieWizyty(std::string salon,std::string telefon, std::string fryzjer, std::string usluga, std::string termin, double cena):
salon_(std::move(salon)),
telefon_(std::move(telefon)),
fryzjer_(std::move(fryzjer)),
usluga_(std::move(usluga)),
termin_(std::move(termin)),
cena_(cena) {}

std::string PotwierdzenieWizyty::nazwaPliku() const {
    return "potwierdzenieWizyty.txt";
}

void PotwierdzenieWizyty::wypisz(std::ostream& out) const {
    out << "POTWIERDZENIE WIZYTY" << std::endl;
    out << "salon:" << salon_ << std::endl;
    out << "telefon:" << telefon_ << std::endl;
    out << "fryzjer:" << fryzjer_ << std::endl;
    out << "usluga:" << usluga_ << std::endl;
    out << "termin:" << termin_ << std::endl;
    out<< std::fixed << std::setprecision(2);
    out << "cena:" << cena_ << "PLN" << std::endl;
}

RaportDnia::RaportDnia(std::string salon, std::string data, double przychod, double sredniaOcen):
salon_(std::move(salon)),
data_(std::move(data)),
przychod_(przychod),
sredniaOcen_(sredniaOcen) {}

std::string RaportDnia::nazwaPliku() const {
    return "raport" + data_ + ".txt";
}

void RaportDnia::wypisz(std::ostream& out) const {
    out << "RAPORT Z DNIA" << std::endl;
    out << "salon:  " << salon_ << std::endl;
    out << "data:   " << data_ << std::endl;
    out << std::fixed << std::setprecision(2);
    out << "przychod:  " << przychod_ << "PLN"<<std::endl;
    out << "srednia ocen:  " << sredniaOcen_ << std::endl;
}