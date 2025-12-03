#ifndef DOSSIER_MEDICAL_H
#define DOSSIER_MEDICAL_H
#include <string>
#include <vector>
#include <ctime>
#include "../include/Patient.h"
#include "../include/Antecedent.h"
#include "../include/Consultation.h"
#include "../include/Prescription.h"
#include "../include/Examenmedical.h"

#include <string>
using namespace std;



class Dossiermedical
{
private:
    std::string iddossiermedicale;
    std::string dateCreation;
    std::string dateDerniereModif;
    bool statut; //archiver ou pas (1 pour archiver et 0 pour le contraire)
    bool authforAdminByMed; //autorisé à voir par l'admin ou pas (1 si autoriser et o sinon)

    Patient patient;
    std::vector<Antecedent> antecedents;
    std::vector<Consultation> consultations;
    std::vector<Prescription> prescriptions;
    std::vector<Examenmedical> examens;

public:
    // Constructeur
    Dossiermedical();

    // Méthodes principales
    //void modifierInfospatient()
    void ajouterConsultation(const Consultation& c);
    void ajouterPrescription(const Prescription& p);
    void ajouterExamen(const Examenmedical& e);
    Dossiermedical dossiermedicalrecover(const long& id_dossier);
    string generer_id();
    static int compteurdosiers;

    //getters and setters
    string GetIddossiermedicale() const;
    void SetIddossiermedicale(string id);
    string GetDateCreation() const;
    void SetDateCreation(string DateCreation_par);
    string GetDateDerniereModif() const;
    void SetDateDerniereModif(string DdateDerniereModif_par);
    bool GetStatut() const;
    void SetStatut(bool statut);
    bool GetauthforAdminByMed() const;
    void SetauthforAdminByMed(bool authforAdminByMed);
    Patient GetPatient();
    void SetPatient(const Patient& pat);
    vector<Antecedent> GetAntecedents();
    void SetAntecedents(vector<Antecedent> antecedents);
    vector<Consultation> GetConsulations();
    void SetConsultations(vector<Consultation> consultations);
    vector<Prescription> GetPrescriptions();
    void SetPrescriptions(vector<Prescription> prescriptions);
    vector<Examenmedical> GetExamens();
    void Setexamens(vector<Examenmedical> examens);


    bool archiver();  // Change statut
    bool exporterCSV(const std::string& path) const; // Exporte sous forme CSV
    void create_date();
};

#endif

