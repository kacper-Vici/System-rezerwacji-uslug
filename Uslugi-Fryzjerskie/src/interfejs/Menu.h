//
// Created by slawe on 30.11.2026.
//


#ifndef USLUGI_FRYZJERSKIE_MENU_H
#define USLUGI_FRYZJERSKIE_MENU_H

#include <string>
#include <vector>

#include "pliki/BazaTxt.h"
#include "rezerwacje/MenedzerRezerwacji.h"

// Konsolowy interfejs programu: menu, wybor miasta i salonu, karta salonu,
// umawianie wizyt, moje wizyty, oceny i raport dnia. Dane pokazuje w tabelach.
class Menu {
public:
    explicit Menu(BazaTxt& baza);

    // Glowna petla programu; konczy sie po wybraniu "Wyjscie" lub przy koncu danych wejsciowych
    void uruchom();

private:
    struct KoniecWejscia {};   // rzucane, gdy strumien wejsciowy sie skonczyl (np. Ctrl+D / Ctrl+Z)

    // Pobieranie danych od uzytkownika
    std::string czytajLinie(const std::string& zachete) const;
    int czytajLiczbe(const std::string& zachete, int min, int max) const;

    // Ekrany
    void menuGlowne();
    void wyborMiasta();
    void wyborSalonu(const std::string& miasto);
    void kartaSalonu(Salon& salon);
    void pokazCennik(const Salon& salon) const;
    void pokazFryzjerow(const Salon& salon) const;
    void pokazOceny(const Salon& salon) const;
    void ocenSalon(Salon& salon);
    void umowWizyte(const Salon& salon);
    void mojeWizyty();
    void raportDnia(const Salon& salon);

    // Formatowanie
    static std::string cenaTekst(double cena);
    static std::string ocenaTekst(const Salon& salon);

    BazaTxt& baza_;
    MenedzerRezerwacji menedzer_;
    std::string folderRaportow_;
};

#endif //USLUGI_FRYZJERSKIE_MENU_H
