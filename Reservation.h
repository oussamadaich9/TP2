#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <iostream>
#include "Date.h"

class Reservation {
private:
    Date date_debut_;
    int nb_nuits_;
    std::string id_hotel_;
    int numero_chambre_;
    std::string id_client_;
    double montant_total_;
    bool valide_;

public:
    Reservation();
    Reservation(const Date& debut,
                int nbNuits,
                const std::string& idHotel,
                int numeroChambre,
                const std::string& idClient,
                double prixParNuit);

    bool estValide() const;

    const Date& dateDebut() const;
    int nbNuits() const;
    Date dateFin() const;

    const std::string& idHotel() const;
    int numeroChambre() const;
    const std::string& idClient() const;
    double montantTotal() const;

    bool modifierSejour(const Date& nouveauDebut, int nouveauNbNuits, double prixParNuit);

    friend std::ostream& operator<<(std::ostream& os, const Reservation& r);
};

#endif
