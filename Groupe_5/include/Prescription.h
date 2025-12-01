#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include <string>
#include <vector>
#include <ctime>
#include "../include/Healthcareprof.h"

#include <string>
using namespace std;

class Prescription
{
private:
    std::string idPrescription;
    string medicament;
    std::string posologie;
    std::string dateDebut;
    std::string dateFin;
    string prescripteur;
    bool estValidee;
    string IdDossierMedical;

public:
    Prescription();
    Prescription(std::string id,
                 string med,
                 std::string posologie,
                 std::string dateDebut,
                 std::string dateFin,
                 string medecin);


    friend std::ostream& operator<<(std::ostream& os, const Prescription& obj);
    string generer_id();
    static int compteurprescrip;

    //getters and setters
    string GetidPrescription() const;
    void SetidPrescription(string i);
    Healthcareprof Getprescripteur() const;
    void Setprescripteur(Healthcareprof p);
    string GetdateDebut() const;
    void SetdateDebut(string de);
    string GetdateFin() const;
    void SetdateFin(string fi);
    string Getmedicament() const;
    void Setmedicament(string m);
    bool GetestValidee() const;
    void SetestValidee(bool e);
    string Getposologie() const;
    void Setposologie(string po);
    string getIdDossierMedical() const;
    void setIdDossierMedical(const string& IdDossierMedical);

    bool renouveler(int jours);   // prolonge la date de fin
    bool valider();               // valide la prescription
};

#endif


