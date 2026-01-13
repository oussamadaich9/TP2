#include "Reservation.h"

Reservation::Reservation()
    : date_debut_(Date()), nb_nuits_(0), id_hotel_(""), numero_chambre_(0),
      id_client_(""), montant_total_(0.0), valide_(false) {}

Reservation::Reservation(const Date& debut,
                         int nbNuits,
                         const std::string& idHotel,
                         int numeroChambre,
                         const std::string& idClient,
                         double prixParNuit)
    : date_debut_(debut), nb_nuits_(nbNuits), id_hotel_(idHotel),
      numero_chambre_(numeroChambre), id_client_(idClient),
      montant_total_(0.0), valide_(true) {

    if (!date_debut_.estValide()) valide_ = false;
    if (nb_nuits_ <= 0) valide_ = false;
    if (id_hotel_.empty()) valide_ = false;
    if (numero_chambre_ <= 0) valide_ = false;
    if (id_client_.empty()) valide_ = false;
    if (prixParNuit <= 0) valide_ = false;

    if (valide_) montant_total_ = nb_nuits_ * prixParNuit;
}

bool Reservation::estValide() const { return valide_; }

const Date& Reservation::dateDebut() const { return date_debut_; }
int Reservation::nbNuits() const { return nb_nuits_; }
Date Reservation::dateFin() const { return date_debut_.ajouterJours(nb_nuits_); }

const std::string& Reservation::idHotel() const { return id_hotel_; }
int Reservation::numeroChambre() const { return numero_chambre_; }
const std::string& Reservation::idClient() const { return id_client_; }
double Reservation::montantTotal() const { return montant_total_; }

bool Reservation::modifierSejour(const Date& nouveauDebut, int nouveauNbNuits, double prixParNuit) {
    if (!valide_) return false;
    if (!nouveauDebut.estValide()) return false;
    if (nouveauNbNuits <= 0) return false;
    if (prixParNuit <= 0) return false;

    date_debut_ = nouveauDebut;
    nb_nuits_ = nouveauNbNuits;
    montant_total_ = nb_nuits_ * prixParNuit;
    return true;
}

std::ostream& operator<<(std::ostream& os, const Reservation& r) {
    os << "Reservation:\n"
       << "  Client : " << r.id_client_ << "\n"
       << "  Hotel  : " << r.id_hotel_ << "\n"
       << "  Chambre: " << r.numero_chambre_ << "\n"
       << "  Debut  : " << r.date_debut_ << "\n"
       << "  Nuits  : " << r.nb_nuits_ << "\n"
       << "  Fin    : " << r.dateFin() << "\n"
       << "  Total  : " << r.montant_total_ << "€\n";
    return os;
}
