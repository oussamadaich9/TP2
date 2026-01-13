#include "Date.h"
#include <sstream>
#include <iomanip>

Date::Date() : jour_(1), mois_(1), annee_(2000) {}
Date::Date(int jour, int mois, int annee) : jour_(jour), mois_(mois), annee_(annee) {}

bool Date::estBissextile(int annee) const {
    return (annee % 400 == 0) || ((annee % 4 == 0) && (annee % 100 != 0));
}

int Date::joursDansMois(int mois, int annee) const {
    static const int jours[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (mois < 1 || mois > 12) return 0;
    if (mois == 2 && estBissextile(annee)) return 29;
    return jours[mois - 1];
}

bool Date::estValide() const {
    if (annee_ < 1) return false;
    if (mois_ < 1 || mois_ > 12) return false;
    int maxJ = joursDansMois(mois_, annee_);
    return (jour_ >= 1 && jour_ <= maxJ);
}

std::string Date::enTexte() const {
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << jour_ << "/"
        << std::setw(2) << mois_ << "/"
        << std::setw(4) << annee_;
    return oss.str();
}

long Date::enNombreJours() const {
    if (!estValide()) return -1;

    long total = 0;
    for (int y = 1; y < annee_; ++y) {
        total += estBissextile(y) ? 366 : 365;
    }
    for (int m = 1; m < mois_; ++m) {
        total += joursDansMois(m, annee_);
    }
    total += (jour_ - 1);
    return total;
}

Date Date::ajouterJours(int n) const {
    Date d = *this;
    if (!d.estValide()) return d;

    int pas = (n >= 0) ? 1 : -1;
    int reste = (n >= 0) ? n : -n;

    while (reste > 0) {
        int j = d.jour_;
        int m = d.mois_;
        int a = d.annee_;

        if (pas == 1) {
            j++;
            int maxJ = d.joursDansMois(m, a);
            if (j > maxJ) {
                j = 1;
                m++;
                if (m > 12) { m = 1; a++; }
            }
        } else {
            j--;
            if (j < 1) {
                m--;
                if (m < 1) { m = 12; a--; if (a < 1) a = 1; }
                Date tmp(1, m, a);
                j = tmp.joursDansMois(m, a);
            }
        }

        d = Date(j, m, a);
        reste--;
    }
    return d;
}

bool Date::operator<(const Date& autre) const {
    return enNombreJours() < autre.enNombreJours();
}

bool Date::operator==(const Date& autre) const {
    return jour_ == autre.jour_ && mois_ == autre.mois_ && annee_ == autre.annee_;
}

std::ostream& operator<<(std::ostream& os, const Date& d) {
    os << d.enTexte();
    return os;
}
