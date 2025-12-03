#include "../include/Examenmedical.h"
#include "../include/Database.h"

#include <iostream>
#include <string>
using namespace std;

// --- Constructeur complet ---
int Examenmedical::compteurexamemedi = Database::getInstance().getExamenmedicalCount();

Examenmedical::Examenmedical(
                             const std::string& type,
                             const std::string& resultat,
                             const string& idpro,
                             const string& iddos
                            )

{
    this->idExamen = generer_id();
    create_date();
    this->typeExamen = type;
    this->resultat = resultat;
    this->IdDossierMedical = iddos;
    this->realisePar = Database::getInstance().getUserById(idpro).Getnom() + Database::getInstance().getUserById(idpro).Getprenom();

}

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

string Examenmedical::getRealisePar() const {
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

void Examenmedical::setRealisePar(const string& idpro) {
    realisePar = Database::getInstance().getUserById(idpro).Getnom() + Database::getInstance().getUserById(idpro).Getprenom();;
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
    os << "Fait le " << obj.getDateExamen() << " , par " << obj.getRealisePar() << " ." << endl;
    
    // 2. Retournez le flux pour permettre l'enchaînement.
    return os;
}

string Examenmedical::generer_id(){

    const string id_base = "EXM";
    Examenmedical::compteurexamemedi++;
    int id_pre = Examenmedical::compteurexamemedi;
    if (id_pre < 10){
        return id_base + "00" + to_string(id_pre);
    }else if (id_pre < 100 && id_pre >= 10){
        return id_base + "0" + to_string(id_pre);
    }else {
        return id_base + to_string(id_pre);
    }
};


void Examenmedical::create_date(){
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);


    this->dateExamen = std::to_string(tm.tm_year + 1900) + "-" +
                    (tm.tm_mon + 1 < 10 ? "0" : "") + std::to_string(tm.tm_mon + 1) + "-" +
                    (tm.tm_mday < 10 ? "0" : "") + std::to_string(tm.tm_mday) + " " +
                    (tm.tm_hour < 10 ? "0" : "") + std::to_string(tm.tm_hour) + ":" +
                    (tm.tm_min < 10 ? "0" : "") + std::to_string(tm.tm_min) + ":" +
                    (tm.tm_sec < 10 ? "0" : "") + std::to_string(tm.tm_sec);

}