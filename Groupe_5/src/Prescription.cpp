#include "../include/Prescription.h"
#include "../include/Healthcareprof.h"
#include <iostream>

using namespace std;

#include <string>

// ================== CONSTRUCTEUR ==================
Prescription::Prescription(){

}
Prescription::Prescription(string id,
                           string meds,
                           string pos,
                           string debut,
                           string fin,
                           Healthcareprof doc)
    : idPrescription(id),
      medicament(meds),
      posologie(pos),
      dateDebut(debut),
      dateFin(fin),
      prescripteur(doc)
{
    // le code est propre ici
}

//getters and setters
string Prescription::GetidPrescription() const{
    return idPrescription;
}
void Prescription::SetidPrescription(string i){
    idPrescription = i;
}
Healthcareprof Prescription::Getprescripteur() const{
    return prescripteur;
}
void Prescription::Setprescripteur(Healthcareprof p){
    prescripteur = p;
}
string Prescription::GetdateDebut() const{
    return dateDebut;
}
void Prescription::SetdateDebut(string de){
    dateDebut = de;
}
string Prescription::GetdateFin() const{
    return dateFin;
}
void Prescription::SetdateFin(string fi){
    dateFin = fi;
}
string Prescription::Getmedicament() const{
    return medicament;
}
void Prescription::Setmedicament(string m){
    medicament = m;
}
bool Prescription::GetestValidee() const{
    return estValidee;
}
void Prescription::SetestValidee(bool e){
    estValidee = e;
}
string Prescription::Getposologie() const{
    return posologie;
}
void Prescription::Setposologie(string po){
    posologie = po;
}
string Prescription::getIdDossierMedical() const{
    return IdDossierMedical;
}
void Prescription::setIdDossierMedical(const string& id){
    IdDossierMedical = id;
}

// ================== RENOUVELER ==================
bool Prescription::renouveler(int jours)
{
    if (!estValidee)
    {
        cout << "Impossible de renouveler : la prescription n'est pas encore validée." << endl;
        return false;
    }

    if (jours <= 0)
        return false;

    // On ajoute des jours à la date de fin
    dateFin += jours * 24 * 3600; // conversion jours → secondes

    return true;
}

// ================== VALIDER ==================
bool Prescription::valider()
{
    if (estValidee)
        return false;

    estValidee = true;
    return true;
}

std::ostream& operator<<(std::ostream& os, const Prescription& obj) {
    // 1. Écrivez le format que vous souhaitez dans le flux 'os'.
    os << "Prescription  N°" << obj.GetidPrescription() << endl ;
    os << "  Prendre le médicament " << obj.Getmedicament() <<  endl;
    os << "  Du  " << obj.GetdateDebut() << " au " << obj.GetdateFin() << ", (" << obj.Getposologie() << ")" << endl;
    os << "  Fait par " << endl;// << obj.getrealisePar() << " ." << endl;
    
    // 2. Retournez le flux pour permettre l'enchaînement.
    return os;
}
