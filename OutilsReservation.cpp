#include "OutilsReservation.h"

bool periodesSeChevauchent(const Date& d1, int nuits1, const Date& d2, int nuits2) {
    if (!d1.estValide() || !d2.estValide()) return true;
    if (nuits1 <= 0 || nuits2 <= 0) return true;

    long a1 = d1.enNombreJours();
    long b1 = d1.ajouterJours(nuits1).enNombreJours();

    long a2 = d2.enNombreJours();
    long b2 = d2.ajouterJours(nuits2).enNombreJours();

    return (a1 < b2) && (a2 < b1);
}

bool chambreDisponible(const std::vector<Reservation>& reservations,
                       const std::string& idHotel,
                       int numeroChambre,
                       const Date& debut,
                       int nbNuits) {
    for (const auto& r : reservations) {
        if (!r.estValide()) continue;
        if (r.idHotel() == idHotel && r.numeroChambre() == numeroChambre) {
            if (periodesSeChevauchent(debut, nbNuits, r.dateDebut(), r.nbNuits())) {
                return false;
            }
        }
    }
    return true;
}

int trouverPremiereChambreDisponible(const Hotel& hotel,
                                     const std::vector<Reservation>& reservations,
                                     const std::string& type,
                                     const Date& debut,
                                     int nbNuits) {
    for (const auto& ch : hotel.chambres()) {
        if (ch.type() == type) {
            if (chambreDisponible(reservations, hotel.identifiant(), ch.numero(), debut, nbNuits)) {
                return ch.numero();
            }
        }
    }
    return -1;
}
