#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <string>

enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };

std::string etatToString(EtatEquipement etat);

class Equipement {
private:
    int id;
    std::string numeroSerie, marque, modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

    static int prochainId;
    static int nbEquipementsActifs;

public:
    Equipement(const std::string& sn, const std::string& ma,
               const std::string& mo, int annee, double prix);
    Equipement(const Equipement& autre);
    virtual ~Equipement();

    int getId() const;
    std::string getNumeroSerie() const;
    std::string getMarque() const;
    std::string getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    void setNumeroSerie(const std::string& sn);
    void setPrixAchat(double prix);
    void changerEtat(EtatEquipement nouvelEtat);

    static int getNbEquipementsActifs();

    virtual void afficherInfos() const;
    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;
};

#endif
