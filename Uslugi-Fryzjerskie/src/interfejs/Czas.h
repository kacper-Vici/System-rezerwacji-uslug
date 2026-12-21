//
// Pomocnicze funkcje: data i czas (format RRRR-MM-DD, godziny w minutach od polnocy)
// oraz sprawdzanie tekstu wpisanego w menu (telefon, imie).
//

#ifndef USLUGI_FRYZJERSKIE_CZAS_H
#define USLUGI_FRYZJERSKIE_CZAS_H
#include <cctype>
#include <ctime>
#include <string>

namespace czas {

    // Aktualny czas lokalny (MSVC, MinGW i Linux)
    inline std::tm terazLokalnie() {
        const std::time_t t = std::time(nullptr);
        std::tm wynik{};
#if defined(_MSC_VER)
        localtime_s(&wynik, &t);
#else
        const std::tm* lokalny = std::localtime(&t);   // dziala tez w MinGW (CLion na Windowsie)
        if (lokalny != nullptr) wynik = *lokalny;
#endif
        return wynik;
    }

    // Dzisiejsza data jako "RRRR-MM-DD"
    inline std::string dzisiaj() {
        const std::tm tm = terazLokalnie();
        char bufor[16];
        std::strftime(bufor, sizeof(bufor), "%Y-%m-%d", &tm);
        return bufor;
    }

    // Aktualna godzina w minutach od polnocy
    inline int minutyTeraz() {
        const std::tm tm = terazLokalnie();
        return tm.tm_hour * 60 + tm.tm_min;
    }

    // Czy napis to poprawna data kalendarzowa w formacie RRRR-MM-DD
    inline bool poprawnaData(const std::string& d) {
        if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
        for (std::size_t i = 0; i < d.size(); ++i) {
            if (i == 4 || i == 7) continue;
            if (d[i] < '0' || d[i] > '9') return false;
        }
        const int rok = std::stoi(d.substr(0, 4));
        const int mies = std::stoi(d.substr(5, 2));
        const int dzien = std::stoi(d.substr(8, 2));
        if (rok < 2000 || mies < 1 || mies > 12 || dzien < 1) return false;
        static const int dni[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int maks = dni[mies - 1];
        const bool przestepny = (rok % 4 == 0 && rok % 100 != 0) || rok % 400 == 0;
        if (mies == 2 && przestepny) maks = 29;
        return dzien <= maks;
    }

} // namespace czas

namespace walidacja {

    // "600 200-300" / "+48600200300" -> "600200300"; pusty napis, gdy numer jest niepoprawny
    inline std::string normalizujTelefon(const std::string& telefon) {
        std::string cyfry;
        for (std::size_t i = 0; i < telefon.size(); ++i) {
            const unsigned char c = static_cast<unsigned char>(telefon[i]);
            if (std::isdigit(c)) {
                cyfry += static_cast<char>(c);
            } else if (c == ' ' || c == '-' || (c == '+' && i == 0)) {
                continue;
            } else {
                return "";
            }
        }
        if (cyfry.rfind("0048", 0) == 0) cyfry.erase(0, 4);
        else if (cyfry.size() == 11 && cyfry.rfind("48", 0) == 0) cyfry.erase(0, 2);
        return cyfry.size() == 9 ? cyfry : "";
    }

    // Obcina spacje i zamienia znaki, ktore psulyby plik (srednik, znaki sterujace)
    inline std::string oczyscTekst(const std::string& tekst) {
        std::string wynik;
        for (const char znak : tekst) {
            const unsigned char c = static_cast<unsigned char>(znak);
            const char wstaw = (znak == ';' || c < 32) ? ' ' : znak;
            if (wstaw == ' ' && !wynik.empty() && wynik.back() == ' ') continue;
            wynik += wstaw;
        }
        const auto start = wynik.find_first_not_of(' ');
        if (start == std::string::npos) return "";
        const auto koniec = wynik.find_last_not_of(' ');
        return wynik.substr(start, koniec - start + 1);
    }

} // namespace walidacja

#endif //USLUGI_FRYZJERSKIE_CZAS_H
