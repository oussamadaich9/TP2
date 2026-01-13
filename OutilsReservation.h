#ifndef OUTILSRESERVATION_H
#define OUTILSRESERVATION_H

#include <vector>
#include <string>
#include "Reservation.h"
#include "Hotel.h"

bool periodesSeChevauchent(const Date& d1, int nuits1, const Date& d2, int nuits2);

bool chambreDisponible(const std::vector<Reservation>& reservations,
                       const std::string& idHotel,
                       int numeroChambre,
                       const Date& debut,
                       int nbNuits);

int trouverPremiereChambreDisponible(const Hotel& hotel,
                                     const std::vector<Reservation>& reservations,
                                     const std::string& type,
                                     const Date& debut,
                                     int nbNuits);

#endif
