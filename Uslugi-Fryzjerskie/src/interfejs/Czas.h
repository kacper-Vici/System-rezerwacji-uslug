//
// Created by slawe on 19.12.2026.
//

//
// Pomocnicze funkcje daty i czasu (format daty RRRR-MM-DD, godziny w minutach od polnocy).
//

#ifndef USLUGI_FRYZJERSKIE_CZAS_H
#define USLUGI_FRYZJERSKIE_CZAS_H

#include <ctime>
#include <string>

namespace czas {

    // Aktualny czas lokalny (bezpiecznie dla Windows i Linuxa)
    inline std::tm terazLokalnie() {
        const std::time_t t = std::time(nullptr);
        std::tm wynik{};
#ifdef _WIN32
        localtime_s(&wynik, &t);
#else
        localtime_r(&t, &wynik);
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

#endif //USLUGI_FRYZJERSKIE_CZAS_H