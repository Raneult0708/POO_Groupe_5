#ifndef CONSULTATION_HPP
#define CONSULTATION_HPP
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include "../include/Patient.h"
#include "../include/Healthcareprof.h"
#include "../include/Prescription.h"

using namespace std;


// Statuts possibles
enum class StatutConsultation { Planifiee, EnCours, Validee, Annulee };

class Consultation
{
private:
    std::string idConsultation;
    string professionnel;
    std::string dateConsultation;
    std::string heureConsultation;
    std::string motif;
    std::string observations;
    std::string diagnostic;
    StatutConsultation statut;
    string IdDossierMedical;


public:
    Consultation();
    Consultation(
                 string pro,
                 std::string date,
                 std::string heure,
                 std::string motifInitial,
                        string observations,
                        string diagnostic,
                        string iddos,
                        StatutConsultation statut);


    friend std::ostream& operator<<(std::ostream& os, const Consultation& obj);

    bool valider();
    bool annuler();
    bool modifier(const std::map<std::string, std::string>& changements);

    void ajouterPrescription(const Prescription& p);
    string generer_id();

    //getters and setters
    string GetidConsultation() const;
    void SetidConsultation(string i);
    string Getprofessionnel() const;
    void Setprofessionnel(string p);
    string GetdateConsultation() const;
    void SetdateConsultation(string d);
    string GetheureConsultation() const;
    void SetheureConsultation(string h);
    string Getmotif() const;
    void Setmotif(string m);
    string Getobservations() const;
    void Setobservations(string o);
    string Getdiagnostic() const;
    void Setdiagnostic(string d);
    StatutConsultation Getstatut() const;
    void Setstatut(StatutConsultation s);
    string getIdDossierMedical() const;
    void setIdDossierMedical(const string& IdDossierMedical);
    static int compteurscons;
};

#endif

