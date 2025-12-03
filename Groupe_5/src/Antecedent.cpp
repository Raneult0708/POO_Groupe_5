#include "../include/Antecedent.h"
#include "../include/Database.h"
#include <string>
using namespace std;

// --- Constructeur complet ---

int Antecedent::compteurants = Database::getInstance().getAntecedentCount();
Antecedent::Antecedent(){

}
Antecedent::Antecedent(const std::string& type,
                       const std::string& description,
                       const string& idpro,
                       const string& iddos)
{
    this->idAntecedent = generer_id();
    this->type = type;
    this->description = description;
    this->ajoutePar = Database::getInstance().getUserById(idpro).Getnom() + Database::getInstance().getUserById(idpro).Getprenom();
    this->IdDossierMedical = iddos;
    create_date();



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

string Antecedent::getAjoutePar() const {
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

void Antecedent::setAjoutePar(const string& idpro) {
    this->ajoutePar = Database::getInstance().getUserById(idpro).Getnom() + " " + Database::getInstance().getUserById(idpro).Getprenom();
}
void Antecedent::setIdAntecedent(const string& id){
    idAntecedent = id;
}

std::ostream& operator<<(std::ostream& os, const Antecedent& obj) {
    // 1. Écrivez le format que vous souhaitez dans le flux 'os'.
    os << "Antécédent N°" << obj.getIdAntecedent() << endl ;
    os << "  Type " << obj.getType() <<  endl;
    os << "  Description : " << obj.getDescription() << endl;
    os << "  Enregistré le " << obj.getDate() << " , par "  << obj.getAjoutePar() << " ." << endl;
    
    // 2. Retournez le flux pour permettre l'enchaînement.
    return os;
}


string Antecedent::generer_id(){

    const string id_base = "ANT";
    Antecedent::compteurants++;
    int id_pre = Antecedent::compteurants;
    if (id_pre < 10){
        return id_base + "00" + to_string(id_pre);
    }else if (id_pre < 100 && id_pre >= 10){
        return id_base + "0" + to_string(id_pre);
    }else {
        return id_base + to_string(id_pre);
    }
};

void Antecedent::create_date(){
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);


    this->date = std::to_string(tm.tm_year + 1900) + "-" +
                    (tm.tm_mon + 1 < 10 ? "0" : "") + std::to_string(tm.tm_mon + 1) + "-" +
                    (tm.tm_mday < 10 ? "0" : "") + std::to_string(tm.tm_mday) + " " +
                    (tm.tm_hour < 10 ? "0" : "") + std::to_string(tm.tm_hour) + ":" +
                    (tm.tm_min < 10 ? "0" : "") + std::to_string(tm.tm_min) + ":" +
                    (tm.tm_sec < 10 ? "0" : "") + std::to_string(tm.tm_sec);

}

