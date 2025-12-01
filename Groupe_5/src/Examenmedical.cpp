#include "../include/Examenmedical.h"

#include <iostream>
#include <string>
using namespace std;

// --- Constructeur complet ---
Examenmedical::Examenmedical(const std::string& id,
                             const std::string& type,
                             const string& date,
                             const std::string& resultat,
                             const Healthcareprof& pro,
                             const std::string& fichier)
    : idExamen(id),
      typeExamen(type),
      dateExamen(date),
      resultat(resultat),
      realisePar(pro),
      fichierJoint(fichier)
{}

// --- Getters ---
std::string Examenmedical::getIdExamen() const {
    return idExamen;
}

std::string Examenmedical::getTypeExamen() const {
    return typeExamen;
}

string Examenmedical::getDateExamen() const {
    return dateExamen;
}

std::string Examenmedical::getResultat() const {
    return resultat;
}

Healthcareprof Examenmedical::getRealisePar() const {
    return realisePar;
}

std::string Examenmedical::getFichierJoint() const {
    return fichierJoint;
}
string Examenmedical::getIdDossierMedical() const{
    return IdDossierMedical;
}

// --- Setters ---
void Examenmedical::setIdExamen(const std::string& id) {
    idExamen = id;
}

void Examenmedical::setTypeExamen(const std::string& type) {
    typeExamen = type;
}

void Examenmedical::setDateExamen(const string& date) {
    dateExamen = date;
}

void Examenmedical::setResultat(const std::string& res) {
    resultat = res;
}

void Examenmedical::setRealisePar(const Healthcareprof& pro) {
    realisePar = pro;
}

void Examenmedical::setFichierJoint(const std::string& fichier) {
    fichierJoint = fichier;
}
void Examenmedical::setIdDossierMedical(const string& id){
    IdDossierMedical = id;
}


std::ostream& operator<<(std::ostream& os, const Examenmedical& obj) {
    // 1. Écrivez le format que vous souhaitez dans le flux 'os'.
    os << "Examen médical  N°" << obj.getIdExamen() << endl ;
    os << "Type " << obj.getTypeExamen() <<  endl;
    os << "Résultat : " << obj.getResultat() << endl;
    os << "Fait le " << obj.getDateExamen() << " , par " << endl;// << obj.getrealisePar() << " ." << endl;
    
    // 2. Retournez le flux pour permettre l'enchaînement.
    return os;
}
