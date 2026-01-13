#ifndef CHAMBRE_H
#define CHAMBRE_H

#include <string>
#include <iostream>

class Chambre {
private:
    int numero_;
    std::string type_;
    double prix_par_nuit_;
    bool valide_;

public:
    Chambre();
    Chambre(int numero, const std::string& type, double prixParNuit);

    bool estValide() const;

    int numero() const;
    const std::string& type() const;
    double prixParNuit() const;

    bool modifierPrix(double nouveauPrix);

    friend std::ostream& operator<<(std::ostream& os, const Chambre& ch);
};

#endif
