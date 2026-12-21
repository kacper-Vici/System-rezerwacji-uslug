    //
    // Created by kacper on 30.11.2026.
    //

    #ifndef USLUGI_FRYZJERSKIE_REZERWACJA_H
    #define USLUGI_FRYZJERSKIE_REZERWACJA_H
    #include <string>

    class Rezerwacja {
    public:
        class Termin {
        public:
            Termin(std::string data, int poczatek, int koniec);
            bool kolidujeZ(const Termin& inny) const;
            const std::string& data() const;
            int poczatek() const;
            int koniec() const;
            std::string godziny() const; //godziny jako tekst do wyswietlenia
            static int naMinuty (const std::string& hhmm);
            static std::string naGodzine(int minuty);
        private:
            std::string data_;
            int poczatek_, koniec_;
        };
        enum class Status { Aktywna, Anulowana };

        Rezerwacja(int id, int idFryzjera, int idUslugi,
            Termin termin, std::string klient, std::string telefon, double cena, Status status = Status::Aktywna);

        std::string doLinii() const;
        static Rezerwacja zLinii(const std::string& linia);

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
