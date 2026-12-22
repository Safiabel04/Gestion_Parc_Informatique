#ifndef SERVEUR_H
#define SERVEUR_H
#include "Equipement.h"

class Serveur : public Equipement {
private:
    int nbCoeurs;
    double stockageTo;
    bool estVirtualise;
public:
    Serveur(const std::string& sn, const std::string& ma,
            const std::string& mo, int annee, double prix,
            int coeurs, double stockage, bool virtualise);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
};
#endif
