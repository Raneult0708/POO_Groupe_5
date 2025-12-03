#include "../include/Dossiermedicale.h"
#include <fstream>
#include <iostream>
#include "../include/Prescription.h"
#include "../include/Database.h"
#include <string>
using namespace std;

int Dossiermedical::compteurdosiers = Database::getInstance().getDossierCount();
//  CONSTRUCTEUR
Dossiermedical::Dossiermedical()
{
    this->iddossiermedicale = generer_id();
    create_date();
    this->dateDerniereModif = dateCreation;
    this->statut = false;
    this->authforAdminByMed = false;
}


//getters and setters
string Dossiermedical::GetIddossiermedicale() const{
    return iddossiermedicale;
}
void Dossiermedical::SetIddossiermedicale(string id){
    iddossiermedicale = id;
}
string Dossiermedical::GetDateCreation() const{
    return dateCreation;
}
void Dossiermedical::SetDateCreation(string DateCreation_par){
    dateCreation = DateCreation_par;
}
string Dossiermedical::GetDateDerniereModif() const{
    return dateDerniereModif;
}
void Dossiermedical::SetDateDerniereModif(string DateDerniereModif_par){
    dateDerniereModif = DateDerniereModif_par;
}
bool Dossiermedical::GetStatut() const{
    return statut;
}
void Dossiermedical::SetStatut(bool statut_par){
    statut = statut_par;
}
bool Dossiermedical::GetauthforAdminByMed() const{
    return authforAdminByMed;
}
void Dossiermedical::SetauthforAdminByMed(bool authforAdminByMed_par){
    authforAdminByMed = authforAdminByMed_par;
}
Patient Dossiermedical::GetPatient(){
    return patient;
}
void Dossiermedical::SetPatient(const Patient& pat){
    patient = pat;
}
vector<Antecedent> Dossiermedical::GetAntecedents(){
    return antecedents;
}
void Dossiermedical::SetAntecedents(vector<Antecedent> antecedents_par){
    antecedents = antecedents_par;
}
vector<Consultation> Dossiermedical::GetConsulations(){
    return consultations;
}
void Dossiermedical::SetConsultations(vector<Consultation> consultations_par){
    consultations = consultations_par;
}
vector<Prescription> Dossiermedical::GetPrescriptions(){
    return prescriptions;
}
void Dossiermedical::SetPrescriptions(vector<Prescription> prescriptions_par){
    prescriptions = prescriptions_par;
}
vector<Examenmedical> Dossiermedical::GetExamens(){
    return examens;
}
void Dossiermedical::Setexamens(vector<Examenmedical> examens_par){
    examens = examens_par;
}

//  AJOUTER CONSULTATION
void Dossiermedical::ajouterConsultation(const Consultation& c)
{
    consultations.push_back(c);
    dateDerniereModif = std::time(nullptr);
}

// ==================== AJOUTER PRESCRIPTION ======================
void Dossiermedical::ajouterPrescription(const Prescription& p)
{
    prescriptions.push_back(p);
    dateDerniereModif = std::time(nullptr);
}

// ==================== AJOUTER EXAMEN ======================
void Dossiermedical::ajouterExamen(const Examenmedical& e)
{
    examens.push_back(e);
    dateDerniereModif = std::time(nullptr);
}

// ARCHIVER LE DOSSIER
bool Dossiermedical::archiver()
{
    if (statut == true)
        return false;

    statut = "Archivé";
    dateDerniereModif = std::time(nullptr);
    return true;
}

// EXPORTER EN CSV
bool Dossiermedical::exporterCSV(const std::string& path) const {
    ofstream file(path);

    if (!file.is_open())
    {
        cerr << "Erreur : impossible d'ouvrir le fichier pour l'export." << endl;
        return false;
    }

    file << "Numero Matricule;" << iddossiermedicale << "\n";
    file << "Statut;" << statut << "\n";
    file << "Date Creation;" << dateCreation << "\n";
    file << "Date Derniere Modif;" << dateDerniereModif << "\n";
    file << "\nConsultations;" << consultations.size() << "\n";
    file << "Prescriptions;" << prescriptions.size() << "\n";
    file << "Examens;" << examens.size() << "\n";

    file.close();

    return true;
}


Dossiermedical Dossiermedical::dossiermedicalrecover(const long& id_dossier){
    string id_dossier_to_use = to_string(id_dossier);

    Database& db = Database::getInstance();

    Dossiermedical d = db.getDossierById(id_dossier_to_use);
    d.SetPatient(db.getPatientByIdDossier(id_dossier_to_use));
    d.SetAntecedents(db.getAllAntecedentsByIdDossier(id_dossier_to_use));
    d.SetConsultations(db.getAllConsultationsByIdDossier(id_dossier_to_use));
    d.Setexamens(db.getAllExamensByIdDossier(id_dossier_to_use));
    d.SetPrescriptions(db.getAllPrescriptionsByIdDossier(id_dossier_to_use));

    return d;

}

string Dossiermedical::generer_id(){

    const string id_base = "DOS";
    Dossiermedical::compteurdosiers++;
    int id_pre = Dossiermedical::compteurdosiers;
    if (id_pre < 10){
        return id_base + "00" + to_string(id_pre);
    }else if (id_pre < 100 && id_pre >= 10){
        return id_base + "0" + to_string(id_pre);
    }else {
        return id_base + to_string(id_pre);
    }
};

void Dossiermedical::create_date(){
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);


    this->dateCreation = std::to_string(tm.tm_year + 1900) + "-" +
                    (tm.tm_mon + 1 < 10 ? "0" : "") + std::to_string(tm.tm_mon + 1) + "-" +
                    (tm.tm_mday < 10 ? "0" : "") + std::to_string(tm.tm_mday) + " " +
                    (tm.tm_hour < 10 ? "0" : "") + std::to_string(tm.tm_hour) + ":" +
                    (tm.tm_min < 10 ? "0" : "") + std::to_string(tm.tm_min) + ":" +
                    (tm.tm_sec < 10 ? "0" : "") + std::to_string(tm.tm_sec);

}