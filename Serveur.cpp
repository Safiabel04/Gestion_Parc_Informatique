#include "Serveur.h"
#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& sn, const std::string& ma,
    const std::string& mo, int annee, double prix, int coeurs,
    double stockage, bool virtualise)
    : Equipement(sn, ma, mo, annee, prix), nbCoeurs(coeurs),
      stockageTo(stockage), estVirtualise(virtualise) {
    if (nbCoeurs <= 0 || stockageTo <= 0)
        throw std::invalid_argument("Caracteristiques serveur invalides");
}
double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return getPrixAchat() * 0.10 + (nbCoeurs > 16 ? (nbCoeurs - 16) * 15 : 0);
}
void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: CPU=" << nbCoeurs << " coeurs | Stockage="
              << stockageTo << " To | Virtualise=" << (estVirtualise ? "Oui" : "Non") << "\n";
}
std::string Serveur::getCategorie() const { return "Serveur"; }
