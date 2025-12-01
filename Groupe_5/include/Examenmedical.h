#ifndef EXAMENMEDICAL_H
#define EXAMENMEDICAL_H

#include <string>
#include "../include/Healthcareprof.h"

#include <string>
using namespace std;
class Examenmedical {
private:
    std::string idExamen;
    std::string typeExamen;
    string dateExamen;
    std::string resultat;
    Healthcareprof realisePar;
    std::string fichierJoint;
    string IdDossierMedical;

public:
    // --- Constructeurs ---
    Examenmedical() = default;

    Examenmedical(const std::string& id,
                  const std::string& type,
                  const string& date,
                  const std::string& resultat,
                  const Healthcareprof& pro,
                  const std::string& fichier);
    friend std::ostream& operator<<(std::ostream& os, const Examenmedical& obj);

    // --- Getters ---
    std::string getIdExamen() const;
    std::string getTypeExamen() const;
    string getDateExamen() const;
    std::string getResultat() const;
    Healthcareprof getRealisePar() const;
    std::string getFichierJoint() const;
    string getIdDossierMedical() const;

    // --- Setters ---
    void setIdExamen(const std::string& id);
    void setTypeExamen(const std::string& type);
    void setDateExamen(const string& date);
    void setResultat(const std::string& res);
    void setRealisePar(const Healthcareprof& pro);
    void setFichierJoint(const std::string& fichier);
    void setIdDossierMedical(const string& IdDossierMedical);
};


#endif // EXAMENMEDICAL_H
