//
// Created by slawe on 30.11.2026.
//

#include "Menu.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "interfejs/Tabela.h"
#include "pliki/Dokumenty.h"
#include "interfejs/Czas.h"

namespace {

    std::string przytnij(const std::string& tekst) {
        const auto start = tekst.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        const auto koniec = tekst.find_last_not_of(" \t\r\n");
        return tekst.substr(start, koniec - start + 1);
    }

    std::string liczbaTekst(double wartosc, int miejsca) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(miejsca) << wartosc;
        return oss.str();
    }

    std::string godzinyTekst(int otwarcie, int zamkniecie) {
        return Rezerwacja::Termin::naGodzine(otwarcie) + "-" + Rezerwacja::Termin::naGodzine(zamkniecie);
    }

    void naglowek(const std::string& tytul) {
        std::cout << "\n=== " << tytul << " ===\n";
    }

} // namespace

Menu::Menu(BazaTxt& baza)
    : baza_(baza),
      menedzer_(baza.rezerwacje()),
      folderRaportow_((baza.folderProjektu() / "raporty").string()) {}

// ---------------------------------------------------------------- wejscie

std::string Menu::czytajLinie(const std::string& zachete) const {
    std::cout << zachete << std::flush;
    std::string linia;
    if (!std::getline(std::cin, linia)) throw KoniecWejscia{};
    return przytnij(linia);
}

int Menu::czytajLiczbe(const std::string& zachete, int min, int max) const {
    while (true) {
        const std::string tekst = czytajLinie(zachete);
        try {
            std::size_t uzyte = 0;
            const int wartosc = std::stoi(tekst, &uzyte);
            if (uzyte == tekst.size() && wartosc >= min && wartosc <= max) return wartosc;
        } catch (const std::exception&) {
            // nie liczba albo za duza liczba - pytamy ponownie
        }
        std::cout << "Podaj liczbe od " << min << " do " << max << ".\n";
    }
}

// ---------------------------------------------------------------- formatowanie

std::string Menu::cenaTekst(double cena) {
    return liczbaTekst(cena, 2) + " PLN";
}

std::string Menu::ocenaTekst(const Salon& salon) {
    if (salon.oceny().liczba() == 0) return "brak ocen";
    return "★ " + liczbaTekst(salon.oceny().srednia(), 1) + " (" + std::to_string(salon.oceny().liczba()) + ")";
}

// ---------------------------------------------------------------- ekrany

void Menu::uruchom() {
    std::cout << "SYSTEM REZERWACJI USŁUG FRYZJERSKICH\n";
    try {
        menuGlowne();
    } catch (const KoniecWejscia&) {
        std::cout << "\nKoniec danych wejściowych. Do widzenia!\n";
    }
}

void Menu::menuGlowne() {
    while (true) {
        naglowek("MENU GŁÓWNE");
        std::cout << "1. Umów wizytę (wybierz miasto i salon)\n"
                     "2. Moje wizyty (podgląd i anulowanie)\n"
                     "0. Wyjście\n";
        switch (czytajLiczbe("Wybór: ", 0, 2)) {
            case 1: wyborMiasta(); break;
            case 2: mojeWizyty(); break;
            default: std::cout << "Do widzenia!\n"; return;
        }
    }
}

void Menu::wyborMiasta() {
    const auto miasta = baza_.miasta();
    naglowek("WYBÓR MIASTA");
    std::vector<Tabela::Wiersz> wiersze;
    for (std::size_t i = 0; i < miasta.size(); ++i) {
        wiersze.push_back({std::to_string(i + 1), miasta[i],
                           std::to_string(baza_.salonyWMiescie(miasta[i]).size())});
    }
    Tabela::wypisz({"Nr", "Miasto", "Liczba salonów"}, wiersze);
    const int wybor = czytajLiczbe("Numer miasta (0 = wstecz): ", 0, static_cast<int>(miasta.size()));
    if (wybor == 0) return;
    wyborSalonu(miasta[static_cast<std::size_t>(wybor) - 1]);
}

void Menu::wyborSalonu(const std::string& miasto) {
    while (true) {
        const auto salony = baza_.salonyWMiescie(miasto);
        naglowek("SALONY: " + miasto);
        std::vector<Tabela::Wiersz> wiersze;
        for (std::size_t i = 0; i < salony.size(); ++i) {
            const Salon& s = *salony[i];
            wiersze.push_back({std::to_string(i + 1), s.nazwa(), s.adres(), s.telefon(),
                               godzinyTekst(s.otwarcie(), s.zamkniecie()), ocenaTekst(s)});
        }
        Tabela::wypisz({"Nr", "Salon", "Adres", "Telefon", "Godziny otwarcia", "Ocena"}, wiersze);
        const int wybor = czytajLiczbe("Numer salonu (0 = wstecz): ", 0, static_cast<int>(salony.size()));
        if (wybor == 0) return;
        kartaSalonu(*salony[static_cast<std::size_t>(wybor) - 1]);
    }
}

void Menu::kartaSalonu(Salon& salon) {
    while (true) {
        naglowek("KARTA SALONU: " + salon.nazwa());
        std::cout << salon.adres() << ", " << salon.miasto() << "\n"
                  << "Telefon: " << salon.telefon() << "\n"
                  << "Godziny otwarcia: " << godzinyTekst(salon.otwarcie(), salon.zamkniecie()) << "\n"
                  << "Ocena: " << ocenaTekst(salon) << "\n\n"
                  << "1. Cennik\n"
                     "2. Fryzjerzy\n"
                     "3. Rozkład ocen\n"
                     "4. Oceń salon (1-5 gwiazdek)\n"
                     "5. Umów wizytę\n"
                     "6. Raport dnia (zapis do pliku)\n"
                     "0. Wstecz\n";
        switch (czytajLiczbe("Wybór: ", 0, 6)) {
            case 1: pokazCennik(salon); break;
            case 2: pokazFryzjerow(salon); break;
            case 3: pokazOceny(salon); break;
            case 4: ocenSalon(salon); break;
            case 5: umowWizyte(salon); break;
            case 6: raportDnia(salon); break;
            default: return;
        }
    }
}

void Menu::pokazCennik(const Salon& salon) const {
    naglowek("CENNIK: " + salon.nazwa());
    std::vector<Tabela::Wiersz> wiersze;
    int nr = 1;
    for (const Usluga* u : baza_.uslugiSalonu(salon.id())) {
        wiersze.push_back({std::to_string(nr++), u->kategoria(), u->nazwaUslugi(),
                           std::to_string(u->czasMinut()) + " min", cenaTekst(u->cena())});
    }
    Tabela::wypisz({"Nr", "Kategoria", "Usługa", "Czas", "Cena (stylista)"}, wiersze);
    std::cout << "Cena zależy od poziomu fryzjera: junior x0.9, stylista x1.0, mistrz x1.3.\n";
}

void Menu::pokazFryzjerow(const Salon& salon) const {
    naglowek("FRYZJERZY: " + salon.nazwa());
    std::vector<Tabela::Wiersz> wiersze;
    int nr = 1;
    for (const Fryzjer* f : baza_.fryzjerzySalonu(salon.id())) {
        std::string kategorie;
        for (const auto& k : f->kategorie()) kategorie += (kategorie.empty() ? "" : ", ") + k;
        wiersze.push_back({std::to_string(nr++), f->imie(), f->poziomTekst(),
                           "x" + liczbaTekst(f->mnoznikCeny(), 1), kategorie});
    }
    Tabela::wypisz({"Nr", "Imię", "Poziom", "Mnożnik ceny", "Wykonuje"}, wiersze);
}

void Menu::pokazOceny(const Salon& salon) const {
    naglowek("OCENY: " + salon.nazwa());
    const int suma = salon.oceny().liczba();
    std::vector<Tabela::Wiersz> wiersze;
    for (int gwiazdki = 5; gwiazdki >= 1; --gwiazdki) {
        const int ile = salon.oceny().ile(gwiazdki);
        const int dlugosc = suma > 0 ? (ile * 20 + suma / 2) / suma : 0;   // pasek do 20 znakow
        wiersze.push_back({std::to_string(gwiazdki) + " ★", std::to_string(ile),
                           std::string(static_cast<std::size_t>(dlugosc), '#')});
    }
    Tabela::wypisz({"Gwiazdki", "Liczba ocen", "Rozkład"}, wiersze);
    std::cout << "Średnia: " << ocenaTekst(salon) << "\n";
}

void Menu::ocenSalon(Salon& salon) {
    naglowek("OCEŃ SALON: " + salon.nazwa());
    const int gwiazdki = czytajLiczbe("Twoja ocena 1-5 (0 = anuluj): ", 0, 5);
    if (gwiazdki == 0) return;
    if (!salon.oceny().dodaj(gwiazdki)) {
        std::cout << "Ocena musi być w zakresie 1-5.\n";
        return;
    }
    if (baza_.zapiszOceny()) {
        std::cout << "Dziękujemy! Nowa średnia: " << ocenaTekst(salon) << "\n";
    } else {
        std::cout << "Ocena dodana, ale nie udało się zapisać pliku oceny.txt!\n";
    }
}

void Menu::umowWizyte(const Salon& salon) {
    naglowek("UMAWIANIE WIZYTY: " + salon.nazwa());

    // 1. usluga
    const auto uslugi = baza_.uslugiSalonu(salon.id());
    if (uslugi.empty()) {
        std::cout << "Ten salon nie ma jeszcze żadnych usług w cenniku.\n";
        return;
    }
    std::vector<Tabela::Wiersz> wUslugi;
    for (std::size_t i = 0; i < uslugi.size(); ++i) {
        wUslugi.push_back({std::to_string(i + 1), uslugi[i]->kategoria(), uslugi[i]->nazwaUslugi(),
                           std::to_string(uslugi[i]->czasMinut()) + " min", cenaTekst(uslugi[i]->cena())});
    }
    Tabela::wypisz({"Nr", "Kategoria", "Usługa", "Czas", "Cena (stylista)"}, wUslugi);
    const int nrUslugi = czytajLiczbe("Numer usługi (0 = wstecz): ", 0, static_cast<int>(uslugi.size()));
    if (nrUslugi == 0) return;
    const Usluga& usluga = *uslugi[static_cast<std::size_t>(nrUslugi) - 1];

    // 2. fryzjer - tylko osoby wykonujace te usluge
    std::vector<const Fryzjer*> kandydaci;
    for (const Fryzjer* f : baza_.fryzjerzySalonu(salon.id())) {
        if (f->wykonuje(usluga.kategoria())) kandydaci.push_back(f);
    }
    if (kandydaci.empty()) {
        std::cout << "Żaden fryzjer w tym salonie nie wykonuje tej usługi.\n";
        return;
    }
    std::vector<Tabela::Wiersz> wFryzjerzy;
    for (std::size_t i = 0; i < kandydaci.size(); ++i) {
        wFryzjerzy.push_back({std::to_string(i + 1), kandydaci[i]->imie(), kandydaci[i]->poziomTekst(),
                              cenaTekst(menedzer_.cenaWizyty(*kandydaci[i], usluga))});
    }
    Tabela::wypisz({"Nr", "Fryzjer", "Poziom", "Cena u tej osoby"}, wFryzjerzy);
    const int nrFryzjera = czytajLiczbe("Numer fryzjera (0 = wstecz): ", 0, static_cast<int>(kandydaci.size()));
    if (nrFryzjera == 0) return;
    const Fryzjer& fryzjer = *kandydaci[static_cast<std::size_t>(nrFryzjera) - 1];

    // 3. dzien i wolna godzina
    Rezerwacja::Termin wybrany("", 0, 0);
    while (true) {
        const std::string data = czytajLinie("Dzień wizyty RRRR-MM-DD (puste = wstecz): ");
        if (data.empty()) return;
        if (!czas::poprawnaData(data)) {
            std::cout << "Niepoprawna data. Przykład: " << czas::dzisiaj() << "\n";
            continue;
        }
        if (data < czas::dzisiaj()) {
            std::cout << "Nie można umówić wizyty w przeszłości (dzisiaj jest " << czas::dzisiaj() << ").\n";
            continue;
        }
        const auto wolne = menedzer_.wolneTerminy(salon, fryzjer, usluga, data);
        if (wolne.empty()) {
            std::cout << fryzjer.imie() << " nie ma wolnych godzin " << data << ". Spróbuj inny dzień.\n";
            continue;
        }
        std::vector<Tabela::Wiersz> wGodziny;
        for (std::size_t i = 0; i < wolne.size(); ++i) {
            wGodziny.push_back({std::to_string(i + 1), wolne[i].godziny()});
        }
        std::cout << "Wolne godziny: " << fryzjer.imie() << ", " << data << "\n";
        Tabela::wypisz({"Nr", "Godziny wizyty"}, wGodziny);
        const int nrGodziny = czytajLiczbe("Numer godziny (0 = inny dzień): ", 0, static_cast<int>(wolne.size()));
        if (nrGodziny == 0) continue;
        wybrany = wolne[static_cast<std::size_t>(nrGodziny) - 1];
        break;
    }

    // 4. dane klienta
    std::string klient;
    while (klient.empty()) {
        klient = MenedzerRezerwacji::oczyscTekst(czytajLinie("Imię i nazwisko: "));
        if (klient.empty()) std::cout << "Podaj imię.\n";
    }
    std::string telefon;
    while (telefon.empty()) {
        telefon = MenedzerRezerwacji::normalizujTelefon(czytajLinie("Telefon (9 cyfr): "));
        if (telefon.empty()) std::cout << "Niepoprawny numer. Podaj 9 cyfr, np. 600 200 300.\n";
    }

    // 5. zapis wizyty
    const auto rezerwacja = menedzer_.zarezerwuj(salon, fryzjer, usluga, wybrany, klient, telefon);
    if (!rezerwacja) {
        std::cout << "Ten termin został w międzyczasie zajęty. Wybierz inny.\n";
        return;
    }
    if (!baza_.zapiszRezerwacje()) {
        std::cout << "UWAGA: wizyta zapisana tylko w pamięci, nie udało się zapisać pliku rezerwacje.txt!\n";
    }

    // 6. potwierdzenie na ekranie i w pliku
    const PotwierdzenieWizyty potwierdzenie(salon.nazwa(), salon.telefon(), fryzjer.imie(),
                                            usluga.nazwaUslugi(),
                                            wybrany.data() + " " + wybrany.godziny(), rezerwacja->cena());
    std::cout << "\nWizyta umówiona! Numer wizyty: " << rezerwacja->id() << "\n";
    potwierdzenie.wypisz(std::cout);
    potwierdzenie.zapiszDoPliku(folderRaportow_);
    std::cout << "(potwierdzenie zapisano w folderze: " << folderRaportow_ << ")\n";
}

void Menu::mojeWizyty() {
    naglowek("MOJE WIZYTY");
    std::string telefon;
    while (telefon.empty()) {
        const std::string wpis = czytajLinie("Twój numer telefonu (puste = wstecz): ");
        if (wpis.empty()) return;
        telefon = MenedzerRezerwacji::normalizujTelefon(wpis);
        if (telefon.empty()) std::cout << "Niepoprawny numer. Podaj 9 cyfr.\n";
    }

    while (true) {
        const auto wizyty = menedzer_.wizytyKlienta(telefon);
        if (wizyty.empty()) {
            std::cout << "Brak wizyt dla tego numeru.\n";
            return;
        }
        std::vector<Tabela::Wiersz> wiersze;
        std::vector<int> aktywne;
        for (const auto& r : wizyty) {
            const Fryzjer* f = baza_.fryzjer(r.idFryzjera());
            const Salon* s = (f != nullptr) ? baza_.salon(f->idSalonu()) : nullptr;
            const Usluga* u = baza_.usluga(r.idUslugi());
            wiersze.push_back({std::to_string(r.id()),
                               s != nullptr ? s->nazwa() : "?",
                               f != nullptr ? f->imie() : "?",
                               u != nullptr ? u->nazwaUslugi() : "?",
                               r.termin().data() + " " + r.termin().godziny(),
                               cenaTekst(r.cena()),
                               r.aktywna() ? "aktywna" : "anulowana"});
            if (r.aktywna()) aktywne.push_back(r.id());
        }
        Tabela::wypisz({"Nr wizyty", "Salon", "Fryzjer", "Usługa", "Termin", "Cena", "Status"}, wiersze);
        if (aktywne.empty()) {
            std::cout << "Nie masz aktywnych wizyt do anulowania.\n";
            return;
        }

        const int id = czytajLiczbe("Numer wizyty do anulowania (0 = wstecz): ", 0, 1000000000);
        if (id == 0) return;
        if (std::find(aktywne.begin(), aktywne.end(), id) == aktywne.end()) {
            std::cout << "Nie ma aktywnej wizyty o takim numerze.\n";
            continue;
        }
        if (czytajLinie("Na pewno anulować wizytę nr " + std::to_string(id) + "? (t/n): ") != "t") {
            std::cout << "Anulowanie przerwane.\n";
            continue;
        }
        if (menedzer_.anuluj(id, telefon)) {
            if (!baza_.zapiszRezerwacje()) {
                std::cout << "UWAGA: nie udało się zapisać pliku rezerwacje.txt!\n";
            }
            std::cout << "Wizyta nr " << id << " została anulowana.\n";
        }
    }
}

void Menu::raportDnia(const Salon& salon) {
    naglowek("RAPORT DNIA: " + salon.nazwa());
    std::string data;
    while (true) {
        data = czytajLinie("Data raportu RRRR-MM-DD (Enter = dzisiaj, 0 = wstecz): ");
        if (data == "0") return;
        if (data.empty()) data = czas::dzisiaj();
        if (czas::poprawnaData(data)) break;
        std::cout << "Niepoprawna data. Przykład: " << czas::dzisiaj() << "\n";
    }

    // wizyty tego salonu w danym dniu = wizyty jego fryzjerow
    std::vector<const Rezerwacja*> wizyty;
    for (const auto& r : baza_.rezerwacje()) {
        const Fryzjer* f = baza_.fryzjer(r.idFryzjera());
        if (f != nullptr && f->idSalonu() == salon.id() && r.aktywna() && r.termin().data() == data) {
            wizyty.push_back(&r);
        }
    }
    std::sort(wizyty.begin(), wizyty.end(), [&](const Rezerwacja* a, const Rezerwacja* b) {
        const std::string& fa = baza_.fryzjer(a->idFryzjera())->imie();
        const std::string& fb = baza_.fryzjer(b->idFryzjera())->imie();
        if (fa != fb) return fa < fb;
        return a->termin().poczatek() < b->termin().poczatek();
    });

    double przychod = 0.0;
    std::vector<Tabela::Wiersz> wiersze;
    for (const Rezerwacja* r : wizyty) {
        const Usluga* u = baza_.usluga(r->idUslugi());
        przychod += r->cena();
        wiersze.push_back({baza_.fryzjer(r->idFryzjera())->imie(), r->termin().godziny(),
                           u != nullptr ? u->nazwaUslugi() : "?", r->klient(), cenaTekst(r->cena())});
    }
    Tabela::wypisz({"Fryzjer", "Godziny", "Usługa", "Klient", "Cena"}, wiersze);
    std::cout << "Przychód: " << cenaTekst(przychod) << ", średnia ocen: "
              << liczbaTekst(salon.oceny().srednia(), 2) << "\n";

    const RaportDnia raport(salon.nazwa(), data, przychod, salon.oceny().srednia());
    raport.zapiszDoPliku(folderRaportow_);
    std::cout << "Raport zapisano w folderze: " << folderRaportow_ << " (plik " << raport.nazwaPliku() << ")\n";
}
