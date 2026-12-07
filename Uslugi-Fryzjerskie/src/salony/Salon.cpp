#include "Salon.h"

#include <iomanip>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
    // Pomocnicza funkcja: "09:00" -> 540
    int godzinaNaMinuty(const std::string& hhmm) {
        auto dwukropek = hhmm.find(':');
        if (dwukropek == std::string::npos) {
            throw std::invalid_argument("Niepoprawny format godziny: " + hhmm);
        }
        int godziny = std::stoi(hhmm.substr(0, dwukropek));
        int minuty = std::stoi(hhmm.substr(dwukropek + 1));
        return godziny * 60 + minuty;
    }

    // Pomocnicza funkcja: 540 -> "09:00"
    std::string minutyNaGodzine(int minutyOdPolnocy) {
        int godziny = minutyOdPolnocy / 60;
        int minuty = minutyOdPolnocy % 60;
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << godziny << ':'
            << std::setw(2) << std::setfill('0') << minuty;
        return oss.str();
    }
}

// --- Klasa wewnętrzna Salon::Oceny ---

bool Salon::Oceny::dodaj(int gwiazdki) {
    if (gwiazdki < 1 || gwiazdki > 5) {
        return false;
    }
    licznik_[gwiazdki - 1]++;
    return true;
}

double Salon::Oceny::srednia() const {
    int sumaOcen = liczba();
    if (sumaOcen == 0) {
        return 0.0;
    }
    int sumaGwiazdek = 0;
    for (int i = 0; i < 5; ++i) {
        sumaGwiazdek += (i + 1) * licznik_[i];
    }
    return static_cast<double>(sumaGwiazdek) / sumaOcen;
}

int Salon::Oceny::liczba() const {
    return std::accumulate(licznik_.begin(), licznik_.end(), 0);
}

int Salon::Oceny::ile(int gwiazdki) const {
    if (gwiazdki < 1 || gwiazdki > 5) {
        return 0;
    }
    return licznik_[gwiazdki - 1];
}

std::string Salon::Oceny::doLinii() const {
    std::ostringstream oss;
    for (int i = 0; i < 5; ++i) {
        if (i > 0) {
            oss << ';';
        }
        oss << licznik_[i];
    }
    return oss.str();
}

// --- Klasa główna Salon ---

Salon::Salon(
    int id,
    std::string miasto,
    std::string nazwa,
    std::string adres,
    std::string telefon,
    int otwarcie,
    int zamkniecie
) : id_(id),
    miasto_(std::move(miasto)),
    nazwa_(std::move(nazwa)),
    adres_(std::move(adres)),
    telefon_(std::move(telefon)),
    otwarcie_(otwarcie),
    zamkniecie_(zamkniecie) {
}

std::string Salon::doLinii() const {
    std::ostringstream oss;
    oss << id_ << ';'
        << miasto_ << ';'
        << nazwa_ << ';'
        << adres_ << ';'
        << telefon_ << ';'
        << minutyNaGodzine(otwarcie_) << ';'
        << minutyNaGodzine(zamkniecie_);
    return oss.str();
}

Salon Salon::zLinii(const std::string& linia) {
    std::stringstream ss(linia);
    std::string idStr, miasto, nazwa, adres, telefon, otwarcieStr, zamkniecieStr;

    std::getline(ss, idStr, ';');
    std::getline(ss, miasto, ';');
    std::getline(ss, nazwa, ';');
    std::getline(ss, adres, ';');
    std::getline(ss, telefon, ';');
    std::getline(ss, otwarcieStr, ';');
    std::getline(ss, zamkniecieStr, ';');

    return Salon(
        std::stoi(idStr),
        miasto,
        nazwa,
        adres,
        telefon,
        godzinaNaMinuty(otwarcieStr),
        godzinaNaMinuty(zamkniecieStr)
    );
}

int Salon::id() const {
    return id_;
}

const std::string& Salon::miasto() const {
    return miasto_;
}

const std::string& Salon::nazwa() const {
    return nazwa_;
}

const std::string& Salon::adres() const {
    return adres_;
}

const std::string& Salon::telefon() const {
    return telefon_;
}

int Salon::otwarcie() const {
    return otwarcie_;
}

int Salon::zamkniecie() const {
    return zamkniecie_;
}

Salon::Oceny& Salon::oceny() {
    return oceny_;
}

const Salon::Oceny& Salon::oceny() const {
    return oceny_;
}