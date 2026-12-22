#include "Equipement.h"
#include <iostream>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE: return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE: return "Hors service";
    }
    return "Inconnu";
}

Equipement::Equipement(const std::string& sn, const std::string& ma,
                       const std::string& mo, int annee, double prix)
    : id(prochainId++), numeroSerie(sn), marque(ma), modele(mo),
      anneeAcquisition(annee), prixAchat(prix),
      etat(EtatEquipement::EN_SERVICE) {
    if (sn.empty()) throw std::invalid_argument("Numero de serie vide");
    if (prix <= 0) throw std::invalid_argument("Prix d'achat invalide");
    if (annee < 1990) throw std::invalid_argument("Annee invalide");
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : id(prochainId++), numeroSerie(autre.numeroSerie),
      marque(autre.marque), modele(autre.modele),
      anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat), etat(autre.etat) {
    ++nbEquipementsActifs;
}

Equipement::~Equipement() { --nbEquipementsActifs; }

int Equipement::getId() const { return id; }
std::string Equipement::getNumeroSerie() const { return numeroSerie; }
std::string Equipement::getMarque() const { return marque; }
std::string Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }

void Equipement::setNumeroSerie(const std::string& sn) {
    if (sn.empty()) throw std::invalid_argument("Numero de serie vide");
    numeroSerie = sn;
}
void Equipement::setPrixAchat(double prix) {
    if (prix <= 0) throw std::invalid_argument("Prix d'achat invalide");
    prixAchat = prix;
}
void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE)
        throw std::logic_error("Un equipement hors service ne peut plus changer d'etat");
    etat = nouvelEtat;
}
int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }

void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id << "] " << getCategorie()
              << " | SN: " << numeroSerie << " | " << marque << " "
              << modele << " (" << anneeAcquisition << ")\n"
              << "Etat: " << etatToString(etat)
              << " | Prix achat: " << prixAchat << " DH"
              << " | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}
