#include "Chambre.h"

Chambre::Chambre() : numero_(-1), type_(""), prix_par_nuit_(0.0), valide_(false) {}

Chambre::Chambre(int numero, const std::string& type, double prixParNuit)
    : numero_(numero), type_(type), prix_par_nuit_(prixParNuit), valide_(true) {
    if (numero_ <= 0) valide_ = false;
    if (type_.empty()) valide_ = false;
    if (prix_par_nuit_ <= 0) valide_ = false;
}

bool Chambre::estValide() const { return valide_; }
int Chambre::numero() const { return numero_; }
const std::string& Chambre::type() const { return type_; }
double Chambre::prixParNuit() const { return prix_par_nuit_; }

bool Chambre::modifierPrix(double nouveauPrix) {
    if (!valide_) return false;
    if (nouveauPrix <= 0) return false;
    prix_par_nuit_ = nouveauPrix;
    return true;
}

std::ostream& operator<<(std::ostream& os, const Chambre& ch) {
    os << "Chambre #" << ch.numero_
       << " | type: " << ch.type_
       << " | prix/nuit: " << ch.prix_par_nuit_ << "€";
    return os;
}
