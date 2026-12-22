#include <iostream>
#include <iomanip>
#include <memory>
#include <limits>
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"
#include "EquipementReseau.h"

void ajouterDonneesTest(ParcInformatique& parc) {
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL001", "Dell", "Latitude 5540", 2024, 14000, "Ubuntu 24.04", 64, "Sara"));
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "HP002", "HP", "ProBook 450", 2023, 11000, "Windows 11", 16));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "SRV001", "HPE", "ProLiant DL380", 2023, 65000, 32, 8.0, true));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "SRV002", "Dell", "PowerEdge R550", 2022, 48000, 8, 4.0, false));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "SW001", "Cisco", "Catalyst 9200", 2022, 22000, 48, 10.0, "192.168.10.1"));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "RTR002", "TP-Link", "Archer", 2024, 2500, 8, 1.0, "192.168.10.254"));
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    ParcInformatique parc;
    ajouterDonneesTest(parc);

    // Tests des regles de gestion demandes dans le TP
    bool doublon = parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL001", "Dell", "Latitude", 2024, 14000, "Windows 11", 16));
    std::cout << "Ajout du numero de serie deja existant : "
              << (doublon ? "accepte (erreur)" : "refuse (OK)") << "\n";

    Equipement* poste = parc.rechercherParId(1);
    if (poste) {
        PosteTravail* p = dynamic_cast<PosteTravail*>(poste);
        if (p) p->affecterUtilisateur("Sara Benali");
    }

    Equipement* serveur = parc.rechercherParId(3);
    if (serveur) serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);

    Equipement* reseau = parc.rechercherParId(5);
    if (reseau) reseau->changerEtat(EtatEquipement::HORS_SERVICE);

    int choix = -1;
    do {
        std::cout << "\n===== GESTION DU PARC INFORMATIQUE =====\n"
                  << "1. Afficher l'inventaire complet\n"
                  << "2. Afficher les equipements en service\n"
                  << "3. Rechercher par ID\n"
                  << "4. Rechercher par numero de serie\n"
                  << "5. Changer l'etat d'un equipement\n"
                  << "6. Affecter un utilisateur a un poste\n"
                  << "7. Supprimer un equipement\n"
                  << "8. Afficher le recapitulatif financier\n"
                  << "0. Quitter\n"
                  << "Votre choix : ";
        if (!(std::cin >> choix)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choix = -1;
            std::cout << "Saisie invalide.\n";
            continue;
        }

        try {
            if (choix == 1) {
                parc.afficherInventaire();
            } else if (choix == 2) {
                parc.afficherParEtat(EtatEquipement::EN_SERVICE);
            } else if (choix == 3) {
                int id;
                std::cout << "ID : "; std::cin >> id;
                Equipement* e = parc.rechercherParId(id);
                if (e) e->afficherInfos(); else std::cout << "Introuvable.\n";
            } else if (choix == 4) {
                std::string sn;
                std::cout << "Numero de serie : "; std::cin >> sn;
                Equipement* e = parc.rechercherParNumeroSerie(sn);
                if (e) e->afficherInfos(); else std::cout << "Introuvable.\n";
            } else if (choix == 5) {
                int id, etat;
                std::cout << "ID : "; std::cin >> id;
                std::cout << "Etat (1=EN_SERVICE, 2=EN_MAINTENANCE, 3=HORS_SERVICE) : ";
                std::cin >> etat;
                Equipement* e = parc.rechercherParId(id);
                if (!e) std::cout << "Introuvable.\n";
                else if (etat == 1) e->changerEtat(EtatEquipement::EN_SERVICE);
                else if (etat == 2) e->changerEtat(EtatEquipement::EN_MAINTENANCE);
                else if (etat == 3) e->changerEtat(EtatEquipement::HORS_SERVICE);
                else std::cout << "Etat invalide.\n";
            } else if (choix == 6) {
                int id; std::string nom;
                std::cout << "ID du poste : "; std::cin >> id;
                std::cout << "Nom utilisateur (sans espace) : "; std::cin >> nom;
                Equipement* e = parc.rechercherParId(id);
                PosteTravail* p = dynamic_cast<PosteTravail*>(e);
                if (p) p->affecterUtilisateur(nom);
                else std::cout << "Poste introuvable ou ID non valide.\n";
            } else if (choix == 7) {
                int id; std::cout << "ID a supprimer : "; std::cin >> id;
                std::cout << (parc.supprimerEquipement(id) ? "Supprime.\n" : "Introuvable.\n");
            } else if (choix == 8) {
                std::cout << "Cout total acquisition : "
                          << parc.calculerCoutTotalAcquisition() << " DH\n"
                          << "Cout annuel maintenance : "
                          << parc.calculerCoutTotalMaintenance() << " DH\n"
                          << "Equipements actifs en memoire : "
                          << Equipement::getNbEquipementsActifs() << "\n";
            } else if (choix != 0) {
                std::cout << "Choix invalide.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "Erreur : " << ex.what() << "\n";
        }
    } while (choix != 0);

    std::cout << "Fin du programme.\n";
    return 0;
}
