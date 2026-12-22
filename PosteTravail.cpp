#include "PosteTravail.h"
#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& sn, const std::string& ma,
    const std::string& mo, int annee, double prix, const std::string& systeme,
    int ram, const std::string& user)
    : Equipement(sn, ma, mo, annee, prix), os(systeme),
      ramGo(ram), utilisateur(user) {
    if (os.empty()) throw std::invalid_argument("Systeme d'exploitation vide");
    if (ramGo <= 0) throw std::invalid_argument("RAM invalide");
}
void PosteTravail::affecterUtilisateur(const std::string& nom) {
    if (nom.empty()) throw std::invalid_argument("Nom utilisateur vide");
    utilisateur = nom;
}
double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return getPrixAchat() * 0.05 + (ramGo > 32 ? 25 : 0);
}
void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: OS=" << os << " | RAM=" << ramGo
              << " Go | Utilisateur=" << utilisateur << "\n";
}
std::string PosteTravail::getCategorie() const { return "Poste de travail"; }
