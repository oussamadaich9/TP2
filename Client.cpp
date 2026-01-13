#include "Client.h"

Client::Client() : identifiant_(""), nom_(""), prenom_(""), valide_(false) {}

Client::Client(const std::string& identifiant, const std::string& nom, const std::string& prenom)
    : identifiant_(identifiant), nom_(nom), prenom_(prenom), valide_(true) {
    if (identifiant_.empty()) valide_ = false;
    if (nom_.empty() || prenom_.empty()) valide_ = false;
}

bool Client::estValide() const { return valide_; }
const std::string& Client::identifiant() const { return identifiant_; }
const std::string& Client::nom() const { return nom_; }
const std::string& Client::prenom() const { return prenom_; }

std::ostream& operator<<(std::ostream& os, const Client& c) {
    os << "Client [" << c.identifiant_ << "] " << c.prenom_ << " " << c.nom_;
    return os;
}
