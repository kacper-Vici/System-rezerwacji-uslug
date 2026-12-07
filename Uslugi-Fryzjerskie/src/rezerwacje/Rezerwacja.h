    //
    // Created by kacper on 30.11.2026.
    //

    #ifndef USLUGI_FRYZJERSKIE_REZERWACJA_H
    #define USLUGI_FRYZJERSKIE_REZERWACJA_H
    #include <string>

    class Rezerwacja {
    public:
        class Termin {  //klasa wewnetrzna, przedzial czasu jedenj wizyty w danym dniu.
        public:
            Termin(std::string data, int poczatek, int koniec); //tworzy termin, data w formacie rok,miesiac,dzien, godzina w minutach od polnocy
            bool kolidujeZ(const Termin& inny) const; // true, gdy terminy są tego samego dnia i godziny na siebie nachodzą
            const std::string& data() const;
            int poczatek() const;                    // data i godziny w minutach od polnocy
            int koniec() const;
            std::string godziny() const; //godziny jako tekst do wyswietlenia
            static int naMinuty (const std::string& hhmm);
            static std::string naGodzine(int minuty);
        private:
            std::string data_;
            int poczatek_, koniec_;
        };
        enum class Status { Aktywna, Anulowana };
        // Wszystkie dane jednej wizyty, w kolejnosci jak w pliku
        Rezerwacja(int id, int idFryzjera, int idUslugi,
            Termin termin, std::string klient, std::string telefon, double cena, Status status = Status::Aktywna);
        // Zapis i odczyt jednej linii pliku rezerwacje.txt
        std::string doLinii() const;
        static Rezerwacja zLinii(const std::string& linia);
        // Gettery
        int id() const;
        int idFryzjera() const;
        int idUslugi() const;
        const Termin& termin() const;
        const std::string& klient() const;
        const std::string& telefon() const;
        double cena() const;
        Status status() const;
        bool aktywna() const; // true, gdy status == Aktywna
        void anuluj(); //zmiana statusu na Anulowana
    private:
        int id_;
        int idFryzjera_;
        int idUslugi_;
        Termin termin_;
        std::string klient_;
        std::string telefon_;
        double cena_;
        Status status_;
    };
    #endif //USLUGI_FRYZJERSKIE_REZERWACJA_H
