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
    string ajoutePar;
    string IdDossierMedical;

public:
    // --- Constructeurs ---
    Antecedent();

    Antecedent(const std::string& type,
               const std::string& description,
               const string& pro,
               const string& iddos);
    friend std::ostream& operator<<(std::ostream& os, const Antecedent& obj);

    string generer_id();
    void create_date();

    // --- Getters ---
    std::string getIdAntecedent() const;
    std::string getType() const;
    std::string getDescription() const;
    string getDate() const;
    string getAjoutePar() const;
    string getIdDossierMedical() const;

    // --- Setters ---
    void setIdAntecedent(const string& id);
    void setType(const std::string& type);
    void setDescription(const std::string& description);
    void setDate(const string& date);
    void setAjoutePar(const string& pro);
    void setIdDossierMedical(const string& IdDossierMedical);
    static int compteurants;
};

#endif
