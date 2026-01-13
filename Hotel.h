#ifndef HOTEL_H
#define HOTEL_H

#include <string>
#include <vector>
#include <iostream>
#include "Chambre.h"

class Hotel {
private:
    std::string identifiant_;
    std::string nom_;
    std::string ville_;
    std::vector<Chambre> chambres_;
    bool valide_;

public:
    Hotel();
    Hotel(const std::string& identifiant, const std::string& nom, const std::string& ville);

    bool estValide() const;

    const std::string& identifiant() const;
    const std::string& nom() const;
    const std::string& ville() const;
    const std::vector<Chambre>& chambres() const;

    bool ajouterChambre(const Chambre& ch);
    bool supprimerChambre(int numeroChambre);

    const Chambre* trouverChambre(int numeroChambre) const;

    friend std::ostream& operator<<(std::ostream& os, const Hotel& h);
};

#endif
