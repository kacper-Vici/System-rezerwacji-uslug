// Dołączamy nagłówek z Twoimi klasami Dokument, PotwierdzenieWizyty i RaportDnia.
// Jeśli w projekcie masz ustawiony katalog nagłówków, może wystarczyć "Dokumenty.h"
// zamiast "pliki/Dokumenty.h" — dopasuj do swojej ścieżki.
#include "pliki/Dokumenty.h"

#include <iostream>
#include <memory> // std::unique_ptr — bezpieczny wskaźnik na obiekt klasy bazowej
#include <vector>

int main() {
    // Tworzymy wektor wskaźników na klasę bazową Dokument.
    // Pozwala trzymać w jednej liście różne typy dokumentów.
    std::vector<std::unique_ptr<Dokument>> dokumenty;
    // 1. Test potwierdzenia wizyty (konstruktor bez adresu, jak w Twojej wersji).
    dokumenty.push_back(std::make_unique<PotwierdzenieWizyty>(
        "Salon PIERWSZY",
        "123-456-789",
        "jedynka",
        "strzyzenie meskie",
        "2026-12-10 20:30",
        85.0
    ));

    // 2. Test raportu dnia.
    dokumenty.push_back(std::make_unique<RaportDnia>(
        "Salon u Ani",
        "2026-12-07",
        1240.5,
        4.9
    ));

    // Przechodzimy przez wszystkie dokumenty i sprawdzamy:
    // a) wypisanie na konsolę (std::cout),
    // b) zapis do lokalnego folderu "raporty".
    for (const auto& dok : dokumenty) {
        std::cout << "=============================" << std::endl;
        dok->wypisz(std::cout);

        dok->zapiszDoPliku("raporty");
        std::cout << "zapisano do folderu: raporty" << std::endl;
    }

    return 0;
}