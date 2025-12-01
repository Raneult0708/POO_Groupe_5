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
    string realisePar;
    std::string fichierJoint;
    string IdDossierMedical;

public:
    // --- Constructeurs ---
    Examenmedical() = default;

    Examenmedical(
                  const std::string& type,
                  const std::string& resultat,
                  const string& idpro,
                  const std::string& iddos);
    friend std::ostream& operator<<(std::ostream& os, const Examenmedical& obj);
    string generer_id();
    static int compteurexamemedi;
    void create_date();

    // --- Getters ---
    std::string getIdExamen() const;
    std::string getTypeExamen() const;
    string getDateExamen() const;
    std::string getResultat() const;
    string getRealisePar() const;
    std::string getFichierJoint() const;
    string getIdDossierMedical() const;

    // --- Setters ---
    void setIdExamen(const std::string& id);
    void setTypeExamen(const std::string& type);
    void setDateExamen(const string& date);
    void setResultat(const std::string& res);
    void setRealisePar(const string& pro);
    void setFichierJoint(const std::string& fichier);
    void setIdDossierMedical(const string& IdDossierMedical);
};


#endif // EXAMENMEDICAL_H
