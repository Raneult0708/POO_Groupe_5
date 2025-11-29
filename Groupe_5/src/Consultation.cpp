#include "../include/Consultation.h"
#include <iostream>
#include <string>
#include "../include/Prescription.h"

using namespace std;

// ============ CONSTRUCTEUR ============
Consultation::Consultation(){

}
Consultation::Consultation(string id,
                           Healthcareprof pro,
                           string date,
                           string heure,
                           string motifInitial)
    : idConsultation(id),
      dateConsultation(date),
      heureConsultation(heure),
      motif(motifInitial)
{
    observations = "";
    diagnostic = "";
    statut = StatutConsultation::Planifiee;
}

//getters and setters
string Consultation::GetidConsultation() const{
    return idConsultation;
}
void Consultation::SetidConsultation(string i){
    idConsultation = i;
}
Healthcareprof Consultation::Getprofessionnel() const{
    return professionnel;
}
void Consultation::Setprofessionnel(Healthcareprof p){
    professionnel = p;
}
string Consultation::GetdateConsultation() const{
    return dateConsultation;
}
void Consultation::SetdateConsultation(string d){
    dateConsultation = d;
}
string Consultation::GetheureConsultation() const{
    return heureConsultation;
}
void Consultation::SetheureConsultation(string h){
    heureConsultation = h;
}
string Consultation::Getmotif() const{
    return motif;
}
void Consultation::Setmotif(string m){
    motif = m;
}
string Consultation::Getobservations() const{
    return observations;
}
void Consultation::Setobservations(string o){
    observations = o;
}
string Consultation::Getdiagnostic() const{
    return diagnostic;
}
void Consultation::Setdiagnostic(string d){
    diagnostic = d;
}
StatutConsultation Consultation::Getstatut() const{
    return statut;
}
void Consultation::Setstatut(StatutConsultation s){
    statut = s;
}
string Consultation::getIdDossierMedical() const{
    return IdDossierMedical;
}
void Consultation::setIdDossierMedical(const string& id){
    IdDossierMedical = id;
}

// ============ VALIDER ============
bool Consultation::valider()
{
    if (statut == StatutConsultation::Annulee)
        return false;

    statut = StatutConsultation::Validee;
    return true;
}

// ============ ANNULER ============
bool Consultation::annuler()
{
    if (statut == StatutConsultation::Validee)
        return false;

    statut = StatutConsultation::Annulee;
    return true;
}

// ============ MODIFIER ============
bool Consultation::modifier(const map<string, string>& changements)
{
    if (statut == StatutConsultation::Annulee)
        return false;

    for (auto const& item : changements)
    {
        const string& key = item.first;
        const string& value = item.second;

        if (key == "motif")
            motif = value;
        else if (key == "observations")
            observations = value;
        else if (key == "diagnostic")
            diagnostic = value;
        else if (key == "heure")
            heureConsultation = value;
        else
            cout << "[ATTENTION] Clé inconnue : " << key << endl;
    }

    statut = StatutConsultation::EnCours;
    return true;
}

/*// ============ AJOUT PRESCRIPTION ============
void Consultation::ajouterPrescription(const Prescription& p)
{
    prescriptions.push_back(p);
}*/
