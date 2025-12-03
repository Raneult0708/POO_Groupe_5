#include <iostream>
#include "../include/Patient.h"
#include "../include/Database.h"


#include <string>
using namespace std;

int Patient::compteurpatient = Database::getInstance().getPatientCount();

Patient::Patient(){

}

Patient::Patient(string n, string p, int a, float t,
                 double po, string res, string prof, string tel,
                 string mail, string sit, string iddos)
{
    this->idPatient = generer_id();
    this->IdDossierMedical = iddos;
    this->nom = n;
    this->prenom = p;
    this->age = a;
    this->taille = t;
    this->poids = po;
    this->residence = res;
    this->profession = prof;
    this->telephone = tel;
    this->courriel = mail;
    this->situationMatrimoniale = sit;
}

//getters and setters
string Patient::GetIdpatient() const{
    return idPatient;
}
void Patient::SetIdpatient(string i){
    idPatient = i;
}
string Patient::Getnom() const{
    return nom;
}
void Patient::Setnom(string n){
    nom = n;
}
string Patient::Getprenom() const{
    return prenom;
}
void Patient::Setprenom(string p){
    prenom = p;
}
int Patient::Getage() const{
    return age;
}
void Patient::Setage(int a){
    age = a;
}
float Patient::Gettaille() const{
    return taille;
}
void Patient::Settaille(bool t){
    taille = t;
}
double Patient::Getpoids() const{
    return poids;
}
void Patient::Setpoids(double po){
    poids = po;
}
string Patient::Getresidence() const{
    return residence;
}
void Patient::Setresidence(string r){
    residence = r;
}
string Patient::Getprofession() const{
    return profession;
}
void Patient::Setprofession(string pr){
    profession = pr;
}
string Patient::Gettelephone() const{
    return telephone;
}
void Patient::Settelephone(string t){
    telephone = t;
}
string Patient::Getcourriel() const{
    return courriel;
}
void Patient::Setcourriel(string c){
    courriel = c;
}
string Patient::GetsituationMatrimoniale() const{
    return situationMatrimoniale;
}
void Patient::SetsituationMatrimoniale(string s){
    situationMatrimoniale = s;
}
string Patient::getIdDossierMedical() const{
    return IdDossierMedical;
}
void Patient::setIdDossierMedical(const string& id){
    IdDossierMedical = id;
}


// ceci j'affiche les info du patient
void Patient::afficherInfos() const
{
    cout << "-- INFORMATIONS PERSONNELLES DU PATIENT --" << endl;
    cout << "\n";

    cout << "Nom : " << nom << endl;
    cout << "Prenoms : " << prenom << endl;
    cout << "Age : " << age << endl;
    cout << "Taille : " << taille << " m" << endl;
    cout << "Poids actuel : " << poids << " kg" << endl;
    cout << "Profession : " << profession << endl;
    cout << "Telephone : " << telephone << endl;
    cout << "Courriel : " << courriel << endl;
    cout << "Situation Matrimoniale : " << situationMatrimoniale << endl;
    cout << "Residence : " << residence << endl;
}


void Patient::editPatientData()
{
    cout << "Voulez-vous modifier les donnees du patient ? (1 = Oui, 0 = Non) : ";
    cin >> edit;

    if (edit)
    {
        cout << "Nouveau nom : ";
        cin >> nom;

        cout << "Nouveau prenom : ";
        cin >> prenom;

        cout << "Nouvel age : ";
        cin >> age;

        cout << "Nouvelle taille : ";
        cin >> taille;

        cout << "Nouveau poids : ";
        cin >> poids;

        cout << "Nouvelle profession : ";
        cin >> profession;

        cout << "Nouveau telephone : ";
        cin >> telephone;

        cout << "Nouveau courriel : ";
        cin >> courriel;

        cout << "Nouvelle situation matrimoniale : ";
        cin >> situationMatrimoniale;

        cout << "Nouvelle residence : ";
        cin >> residence;

        cout << "Données mises à jour avec succès !" << endl;
    }


}
std::ostream& operator<<(std::ostream& os, const Patient& obj) {
    // 1. Écrivez le format que vous souhaitez dans le flux 'os'.
    os << "-- Patient  N°" << obj.GetIdpatient() << endl ;
    os << "-- Nom : " << obj.Getnom() <<  endl;
    os << "-- Prénom : " << obj.Getprenom() << endl;
    os << "-- Âge : " << obj.Getage() <<  endl;
    os << "-- Taille : " << obj.Gettaille() << endl;
    os << "-- Poids : " << obj.Getpoids() <<  endl;
    os << "-- Profession : " << obj.Getprofession() << endl;
    os << "-- Téléphone : " << obj.Gettelephone() <<  endl;
    os << "-- Courriel : " << obj.Getcourriel() << endl;
    os << "-- Situation matrimoniale : " << obj.GetsituationMatrimoniale() <<  endl;
    os << "-- Résidence : " << obj.Getresidence() << endl;
    
    // 2. Retournez le flux pour permettre l'enchaînement.
    return os;
}

string Patient::generer_id(){

    const string id_base = "PAT";
    Patient::compteurpatient++;
    int id_pre = Patient::compteurpatient;
    if (id_pre < 10){
        return id_base + "00" + to_string(id_pre);
    }else if (id_pre < 100 && id_pre >= 10){
        return id_base + "0" + to_string(id_pre);
    }else {
        return id_base + to_string(id_pre);
    }
};