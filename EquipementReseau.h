#ifndef EQUIPEMENTRESEAU_H
#define EQUIPEMENTRESEAU_H
#include "Equipement.h"

class EquipementReseau : public Equipement {
private:
    int nbPorts;
    double debitGbps;
    std::string adresseIP;
public:
    EquipementReseau(const std::string& sn, const std::string& ma,
                     const std::string& mo, int annee, double prix,
                     int ports, double debit, const std::string& ip);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
};
#endif
