#include "../include/Antecedent.h"
#include <string>
using namespace std;

// --- Constructeur complet ---

Antecedent::Antecedent(){

}
Antecedent::Antecedent(const std::string& id,
                       const std::string& type,
                       const std::string& description,
                       const string& date,
                       const Healthcareprof& pro)
    : idAntecedent(id),
      type(type),
      description(description),
      date(date),
      ajoutePar(pro)
{

}

// --- Getters ---
std::string Antecedent::getIdAntecedent() const {
    return idAntecedent;
}

std::string Antecedent::getType() const {
    return type;
}

std::string Antecedent::getDescription() const {
    return description;
}

string Antecedent::getDate() const {
    return date;
}

Healthcareprof Antecedent::getAjoutePar() const {
    return ajoutePar;
}

string Antecedent::getIdDossierMedical() const{
    return IdDossierMedical;
}

// --- Setters ---
void Antecedent::setIdDossierMedical(const string& id){
    IdDossierMedical = id;
}
void Antecedent::setType(const std::string& type) {
    this->type = type;
}

void Antecedent::setDescription(const std::string& description) {
    this->description = description;
}

void Antecedent::setDate(const string& date) {
    this->date = date;
}

void Antecedent::setAjoutePar(const Healthcareprof& pro) {
    this->ajoutePar = pro;
}
void Antecedent::setIdAntecedent(const string& id){
    idAntecedent = id;
}
