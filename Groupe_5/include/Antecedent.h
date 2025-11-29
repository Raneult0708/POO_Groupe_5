#ifndef ANTECEDENT_HPP
#define ANTECEDENT_HPP

#include "../include/Healthcareprof.h"
#include <string>
using namespace std;

class Antecedent {
private:
    std::string idAntecedent;
    std::string type;
    std::string description;
    string date;
    Healthcareprof ajoutePar;
    string IdDossierMedical;

public:
    // --- Constructeurs ---
    Antecedent();

    Antecedent(const std::string& id,
               const std::string& type,
               const std::string& description,
               const string& date,
               const Healthcareprof& pro);

    // --- Getters ---
    std::string getIdAntecedent() const;
    std::string getType() const;
    std::string getDescription() const;
    string getDate() const;
    Healthcareprof getAjoutePar() const;
    string getIdDossierMedical() const;

    // --- Setters ---
    void setIdAntecedent(const string& id);
    void setType(const std::string& type);
    void setDescription(const std::string& description);
    void setDate(const string& date);
    void setAjoutePar(const Healthcareprof& pro);
    void setIdDossierMedical(const string& IdDossierMedical);
};

#endif
