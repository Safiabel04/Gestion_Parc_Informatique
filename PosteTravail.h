#ifndef POSTETRAVAIL_H
#define POSTETRAVAIL_H
#include "Equipement.h"

class PosteTravail : public Equipement {
private:
    std::string os;
    int ramGo;
    std::string utilisateur;
public:
    PosteTravail(const std::string& sn, const std::string& ma,
                 const std::string& mo, int annee, double prix,
                 const std::string& systeme, int ram,
                 const std::string& user = "Non affecte");
    void affecterUtilisateur(const std::string& nom);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
};
#endif
