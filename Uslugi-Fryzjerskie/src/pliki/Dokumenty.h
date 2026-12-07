//
// Created by slawe on 30.11.2026.
//

#ifndef SYSTEM_REZERWACJI_USLUG_DOKUMENTY_H
#define SYSTEM_REZERWACJI_USLUG_DOKUMENTY_H
#include <ostream>
#include <string>
class Dokument {
public:
    virtual ~Dokument() = default;
    virtual std::string nazwaPliku() const = 0;
    virtual void wypisz(std::ostream& out) const = 0;
    void zapiszDoPliku(const std::string& folder) const;
};

class PotwierdzenieWizyty : public Dokument {
public:
    PotwierdzenieWizyty(std::string salon,
                       std::string telefon,
                       std::string fryzjer,
                       std::string usluga,
                       std::string termin,
                       double cena);
    std::string nazwaPliku() const override;
    void wypisz(std::ostream& out) const override;
private:
    std::string salon_;
    std::string telefon_;
    std::string fryzjer_;
    std::string usluga_;
    std::string termin_;
    double cena_;
};

class RaportDnia : public Dokument {
public:
    RaportDnia(std::string salon,
               std::string data,
               double przychod,
               double sredniaOcen);
    std::string nazwaPliku() const override;
    void wypisz(std::ostream& out) const override;
private:
    std::string salon_;
    std::string data_;
    double przychod_;
    double sredniaOcen_;
};
#endif