//
// Created by slawe on 30.11.2026.
//

#ifndef USLUGI_FRYZJERSKIE_TABELA_H
#define USLUGI_FRYZJERSKIE_TABELA_H

#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "interfejs/tabulate.hpp"

// Cienka nakladka na biblioteke tabulate: jedna funkcja wypisuje tabele z naglowkiem i wierszami.
namespace Tabela {

    using Wiersz = std::vector<std::string>;

    // tabulate zle liczy szerokosc znakow wielobajtowych (ramki sie rozjezdzaja), wiec w komorkach
    // zamieniamy polskie litery na ich odpowiedniki bez ogonkow, a gwiazdke na '*'.
    // Poza tabelami (zwykly tekst) polskie znaki zostaja bez zmian.
    inline std::string naAscii(const std::string& tekst) {
        static const std::vector<std::pair<std::string, char>> mapa = {
            {"ą", 'a'}, {"ć", 'c'}, {"ę", 'e'}, {"ł", 'l'}, {"ń", 'n'},
            {"ó", 'o'}, {"ś", 's'}, {"ź", 'z'}, {"ż", 'z'},
            {"Ą", 'A'}, {"Ć", 'C'}, {"Ę", 'E'}, {"Ł", 'L'}, {"Ń", 'N'},
            {"Ó", 'O'}, {"Ś", 'S'}, {"Ź", 'Z'}, {"Ż", 'Z'}, {"★", '*'}};
        std::string wynik;
        for (std::size_t i = 0; i < tekst.size();) {
            const unsigned char c = static_cast<unsigned char>(tekst[i]);
            if (c < 0x80) {                       // zwykly znak ASCII
                wynik += tekst[i++];
                continue;
            }
            bool znaleziono = false;
            for (const auto& para : mapa) {
                if (tekst.compare(i, para.first.size(), para.first) == 0) {
                    wynik += para.second;
                    i += para.first.size();
                    znaleziono = true;
                    break;
                }
            }
            if (znaleziono) continue;
            wynik += '?';                          // inny znak spoza ASCII
            ++i;
            while (i < tekst.size() && (static_cast<unsigned char>(tekst[i]) & 0xC0) == 0x80) ++i;
        }
        return wynik;
    }

    inline void wypisz(const Wiersz& naglowek, const std::vector<Wiersz>& wiersze,
                       std::ostream& out = std::cout) {
        if (wiersze.empty()) {
            out << "(brak danych)\n";
            return;
        }
        const auto doKomorek = [](const Wiersz& wiersz) {
            tabulate::Table::Row_t komorki;
            for (const auto& tekst : wiersz) komorki.emplace_back(naAscii(tekst));
            return komorki;
        };
        tabulate::Table tabela;
        tabela.add_row(doKomorek(naglowek));
        for (const auto& wiersz : wiersze) tabela.add_row(doKomorek(wiersz));
        out << tabela << '\n';
    }

} // namespace Tabela

#endif //USLUGI_FRYZJERSKIE_TABELA_H
