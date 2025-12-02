#ifndef PATIENT_H
#define PATIENT_H

#include <string>

#include <string>
using namespace std;

class Patient
{
private:
    std::string idPatient;
    std::string nom;
    std::string prenom;
    int age;
    float taille;
    double poids;
    std::string residence;
    std::string profession;
    std::string telephone;
    std::string courriel;
    std::string situationMatrimoniale;
    bool edit; // what is edit ?
    string IdDossierMedical;

public:
    Patient();
    Patient(std::string n, std::string p, int a, float t,
            double po, std::string res, std::string prof, std::string tel,
            std::string mail, std::string sit, string iddos);

    friend std::ostream& operator<<(std::ostream& os, const Patient& obj);

    void afficherInfos() const;
    void editPatientData();
    string generer_id();
    static int compteurpatient;



    //getters and setters
    string GetIdpatient() const;
    void SetIdpatient(string i);
    string Getnom() const;
    void Setnom(string n);
    string Getprenom() const;
    void Setprenom(string p);
    int Getage() const;
    void Setage(int a);
    float Gettaille() const;
    void Settaille(bool t);
    double Getpoids() const;
    void Setpoids(double po);
    string Getresidence() const;
    void Setresidence(string r);
    string Getprofession() const;
    void Setprofession(string pr);
    string Gettelephone() const;
    void Settelephone(string t);
    string Getcourriel() const;
    void Setcourriel(string c);
    string GetsituationMatrimoniale() const;
    void SetsituationMatrimoniale(string s);
    string getIdDossierMedical() const;
    void setIdDossierMedical(const string& IdDossierMedical);
};

#endif
