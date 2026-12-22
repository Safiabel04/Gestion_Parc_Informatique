#include "EquipementReseau.h"
#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& sn, const std::string& ma,
    const std::string& mo, int annee, double prix, int ports, double debit,
    const std::string& ip)
    : Equipement(sn, ma, mo, annee, prix), nbPorts(ports),
      debitGbps(debit), adresseIP(ip) {
    if (nbPorts <= 0 || debitGbps <= 0 || adresseIP.empty())
        throw std::invalid_argument("Caracteristiques reseau invalides");
}
double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return getPrixAchat() * 0.07 + (debitGbps >= 10 ? nbPorts * 5 : 0);
}
void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: Ports=" << nbPorts << " | Debit=" << debitGbps
              << " Gbps | IP Admin=" << adresseIP << "\n";
}
std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }
