#include "../include/Consultation.h"
#include <iostream>
#include <string>
#include "../include/Prescription.h"
#include "../include/Database.h"

using namespace std;

int Consultation::compteurscons = Database::getInstance().getConsultationCount();

// ============ CONSTRUCTEUR ============
Consultation::Consultation(){

}
Consultation::Consultation(
                           string idpro,
                           string date,
                           string heure,
                           string motifInitial,
                        string observations,
                        string diagnostic,
                        string iddos,
                        StatutConsultation statut
                    )
{
    this->idConsultation = generer_id();
    this->professionnel = Database::getInstance().getUserById(idpro).Getnom() + Database::getInstance().getUserById(idpro).Getprenom();
    this->dateConsultation = date;
    this->heureConsultation = heure;
    this->motif = motifInitial;
    this->observations = observations;
    this->diagnostic = diagnostic;
    this->IdDossierMedical = iddos;
    this->statut = statut;


}

//getters and setters
string Consultation::GetidConsultation() const{
    return idConsultation;
}
void Consultation::SetidConsultation(string i){
    idConsultation = i;
}
string Consultation::Getprofessionnel() const{
    return professionnel;
}
void Consultation::Setprofessionnel(string idpro){
    professionnel = Database::getInstance().getUserById(idpro).Getnom() + Database::getInstance().getUserById(idpro).Getprenom();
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


std::ostream& operator<<(std::ostream& os, const Consultation& obj) {
    // 1. Écrivez le format que vous souhaitez dans le flux 'os'.
    os << "Consultation N°" << obj.GetidConsultation() << " ," ;
    os << "Faite le " << obj.GetdateConsultation() << " à " << obj.GetheureConsultation() << " " << endl;
    //os << "(Medecin: " << obj.Getprofessionnel() << ")" << std::endl;
    os << "  Motif: " << obj.Getmotif() << endl; 
    os << "  Observations: " << obj.Getobservations() << endl; 
    os << "  Diagnostic: " << obj.Getdiagnostic() << endl; 
    
    // 2. Retournez le flux pour permettre l'enchaînement.
    return os;
}

string Consultation::generer_id(){

    const string id_base = "CONS";
    int id_pre = Consultation::compteurscons + 1;
    if (id_pre < 10){
        return id_base + "00" + to_string(id_pre);
    }else if (id_pre < 100 && id_pre >= 10){
        return id_base + "0" + to_string(id_pre);
    }else {
        return id_base + to_string(id_pre);
    }
};