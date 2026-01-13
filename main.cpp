#include <iostream>
#include <vector>
#include <string>
#include <limits>

#include "Hotel.h"
#include "Client.h"
#include "Reservation.h"
#include "OutilsReservation.h"

static void viderBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int lireEntier(const std::string& msg) {
    int x;
    while (true) {
        std::cout << msg;
        if (std::cin >> x) { viderBuffer(); return x; }
        std::cout << "Entree invalide. Recommence.\n";
        viderBuffer();
    }
}

static std::string lireTexte(const std::string& msg) {
    std::string s;
    std::cout << msg;
    std::getline(std::cin, s);
    return s;
}

static Date saisirDateValide() {
    while (true) {
        int j = lireEntier("Jour: ");
        int m = lireEntier("Mois: ");
        int a = lireEntier("Annee: ");
        Date d(j,m,a);
        if (d.estValide()) return d;
        std::cout << "Date invalide. Recommence.\n";
    }
}

static int saisirNuitsValide() {
    while (true) {
        int n = lireEntier("Nombre de nuits: ");
        if (n > 0) return n;
        std::cout << "Le nombre de nuits doit etre > 0.\n";
    }
}

static std::string saisirTypeChambre() {
    while (true) {
        std::string t = lireTexte("Type chambre (Single/Double/Suite): ");
        if (t == "Single" || t == "Double" || t == "Suite") return t;
        std::cout << "Type invalide. Recommence.\n";
    }
}

static int trouverClientParNom(const std::vector<Client>& clients, const std::string& nom) {
    for (size_t i = 0; i < clients.size(); ++i) {
        if (clients[i].nom() == nom) return (int)i;
    }
    return -1;
}

static void afficherToutesReservations(const std::vector<Reservation>& reservations) {
    std::cout << "\n=== Toutes les reservations ===\n";
    if (reservations.empty()) { std::cout << "(aucune)\n"; return; }
    for (size_t i = 0; i < reservations.size(); ++i) {
        std::cout << "\n--- Numero " << i << " ---\n";
        std::cout << reservations[i];
    }
}

static void afficherReservationNumero(const std::vector<Reservation>& reservations, int numero) {
    if (numero < 0 || numero >= (int)reservations.size()) {
        std::cout << "Numero invalide.\n";
        return;
    }
    std::cout << "\n--- Reservation numero " << numero << " ---\n";
    std::cout << reservations[numero];
}

static void afficherReservationsClient(const std::vector<Reservation>& reservations, const std::string& idClient) {
    std::cout << "\n=== Reservations du client " << idClient << " ===\n";
    bool trouve = false;
    for (size_t i = 0; i < reservations.size(); ++i) {
        if (reservations[i].idClient() == idClient) {
            std::cout << "\n--- Numero " << i << " ---\n";
            std::cout << reservations[i];
            trouve = true;
        }
    }
    if (!trouve) std::cout << "(aucune)\n";
}

static void annulerReservation(std::vector<Reservation>& reservations, int numero) {
    if (numero < 0 || numero >= (int)reservations.size()) {
        std::cout << "Numero invalide.\n";
        return;
    }
    reservations.erase(reservations.begin() + numero);
    std::cout << "Reservation annulee.\n";
}

static void modifierReservation(std::vector<Reservation>& reservations, const Hotel& hotel, int numero) {
    if (numero < 0 || numero >= (int)reservations.size()) {
        std::cout << "Numero invalide.\n";
        return;
    }

    Reservation& r = reservations[numero];
    const Chambre* ch = hotel.trouverChambre(r.numeroChambre());
    if (!ch) { std::cout << "Chambre introuvable.\n"; return; }

    std::cout << "Nouvelle date de debut:\n";
    Date newDebut = saisirDateValide();
    int newNuits = saisirNuitsValide();

    bool dispo = true;
    for (size_t i = 0; i < reservations.size(); ++i) {
        if ((int)i == numero) continue;
        const Reservation& other = reservations[i];
        if (other.idHotel() == r.idHotel() && other.numeroChambre() == r.numeroChambre()) {
            if (periodesSeChevauchent(newDebut, newNuits, other.dateDebut(), other.nbNuits())) {
                dispo = false;
                break;
            }
        }
    }

    if (!dispo) {
        std::cout << "Impossible: chambre non disponible a cette periode.\n";
        return;
    }

    if (r.modifierSejour(newDebut, newNuits, ch->prixParNuit())) {
        std::cout << "Reservation modifiee.\n";
    } else {
        std::cout << "Echec modification.\n";
    }
}

int main() {

    Hotel hotel("OCEAN11", "Le Bellagio", "Las Vegas");
    if (!hotel.estValide()) { std::cout << "Hotel invalide.\n"; return 1; }

    hotel.ajouterChambre(Chambre(101, "Single", 100));
    hotel.ajouterChambre(Chambre(102, "Single", 100));
    hotel.ajouterChambre(Chambre(103, "Single", 100));

    hotel.ajouterChambre(Chambre(201, "Double", 125));
    hotel.ajouterChambre(Chambre(202, "Double", 125));
    hotel.ajouterChambre(Chambre(203, "Double", 125));
    hotel.ajouterChambre(Chambre(204, "Double", 125));
    hotel.ajouterChambre(Chambre(205, "Double", 125));

    hotel.ajouterChambre(Chambre(301, "Suite", 210));
    hotel.ajouterChambre(Chambre(302, "Suite", 210));


    std::cout << "=== HOTEL ===\n" << hotel << "\n";


    std::vector<Client> clients;
    clients.push_back(Client("c1", "Ginhac", "Dominique"));
    clients.push_back(Client("c2", "Smith", "Anna"));
    clients.push_back(Client("c3", "Ben", "Youssef"));


    std::cout << "=== CLIENTS ===\n";
    for (const auto& c : clients) std::cout << c << "\n";

    std::vector<Reservation> reservations;

    while (true) {
        std::cout << "\n=== MENU ===\n"
                  << "1) Creer une reservation\n"
                  << "2) Afficher toutes les reservations\n"
                  << "3) Afficher reservation par numero\n"
                  << "4) Afficher reservations d'un client\n"
                  << "5) Modifier une reservation\n"
                  << "6) Annuler une reservation\n"
                  << "0) Quitter\n";

        int choix = lireEntier("Choix: ");
        if (choix == 0) break;

        if (choix == 1) {
            std::string nomClient = lireTexte("Nom du client: ");
            int idx = trouverClientParNom(clients, nomClient);

            if (idx == -1) {
                std::cout << "Client introuvable. Ajout.\n";
                std::string prenom = lireTexte("Prenom: ");
                std::string id = "c" + std::to_string((int)clients.size() + 1);
                Client nouveau(id, nomClient, prenom);
                if (!nouveau.estValide()) {
                    std::cout << "Client invalide. Annulation.\n";
                    continue;
                }
                clients.push_back(nouveau);
                idx = (int)clients.size() - 1;
            }

            std::cout << "Client selectionne: " << clients[idx] << "\n";

            std::cout << "Date de debut:\n";
            Date debut = saisirDateValide();
            int nuits = saisirNuitsValide();

            std::string type = saisirTypeChambre();
            int numeroChoisi = trouverPremiereChambreDisponible(hotel, reservations, type, debut, nuits);

            if (numeroChoisi == -1) {
                std::cout << "Aucune chambre disponible.\n";
                continue;
            }

            const Chambre* ch = hotel.trouverChambre(numeroChoisi);
            std::cout << "Chambre selectionnee: #" << numeroChoisi
                      << " | prix/nuit: " << ch->prixParNuit() << "€\n";

            double total = nuits * ch->prixParNuit();
            std::cout << "Prix exact: " << total << "€\n";

            Reservation r(debut, nuits, hotel.identifiant(), numeroChoisi, clients[idx].identifiant(), ch->prixParNuit());
            if (!r.estValide()) {
                std::cout << "Reservation invalide.\n";
                continue;
            }
            reservations.push_back(r);
            std::cout << "Reservation creee (numero " << (reservations.size() - 1) << "):\n" << r;

        } else if (choix == 2) {
            afficherToutesReservations(reservations);

        } else if (choix == 3) {
            int num = lireEntier("Numero reservation: ");
            afficherReservationNumero(reservations, num);

        } else if (choix == 4) {
            std::string id = lireTexte("Identifiant client (ex: c1): ");
            afficherReservationsClient(reservations, id);

        } else if (choix == 5) {
            int num = lireEntier("Numero reservation a modifier: ");
            modifierReservation(reservations, hotel, num);

        } else if (choix == 6) {
            int num = lireEntier("Numero reservation a annuler: ");
            annulerReservation(reservations, num);

        } else {
            std::cout << "Choix invalide.\n";
        }
    }

    std::cout << "Fin.\n";
    return 0;
}
