//
// Created by Kacper Krysa on 07/12/2026.
//

#ifndef USLUGI_FRYZJERSKIE_SALON_H
#define USLUGI_FRYZJERSKIE_SALON_H
#include <array>
#include <string>


class Salon {
    public:
        class Oceny {
            private:
            std::array<int, 5> licznik_{};

            public:
            bool dodaj(int gwiazdki);
            [[nodiscard]] double srednia() const;
            [[nodiscard]] int liczba() const;
            [[nodiscard]] int ile(int gwiazdki) const;
            [[nodiscard]] std::string doLinii() const;
        };

    Salon(
        int id,
        std::string miasto,
        std::string nazwa,
        std::string adres,
        std::string telefon,
        int otwarcie,
        int zamkniecie
        );

    //gettery

    [[nodiscard]] std::string doLinii() const;
    static Salon zLinii(const std::string& linia);

    [[nodiscard]] int id() const;
    [[nodiscard]] const std::string& miasto() const;
    [[nodiscard]] const std::string& nazwa() const;
    [[nodiscard]] const std::string& adres() const;
    [[nodiscard]] const std::string& telefon() const;
    [[nodiscard]] int otwarcie() const;
    [[nodiscard]] int zamkniecie() const;

    // pozwaly podmieniac oceny
    Oceny& oceny();

    //! tylko do podgladu bo jest const 
    [[nodiscard]] const Oceny& oceny() const;

private:
    int id_;
    std::string miasto_;
    std::string nazwa_;
    std::string adres_;
    std::string telefon_;
    int otwarcie_;
    int zamkniecie_;
    Oceny oceny_;
};


#endif //USLUGI_FRYZJERSKIE_SALON_H
