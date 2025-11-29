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
    Healthcareprof professionnel;
    std::string dateConsultation;
    std::string heureConsultation;
    std::string motif;
    std::string observations;
    std::string diagnostic;
    StatutConsultation statut;
    string IdDossierMedical;

public:
    Consultation();
    Consultation(std::string id,
                 Healthcareprof pro,
                 std::string date,
                 std::string heure,
                 std::string motifInitial);

    bool valider();
    bool annuler();
    bool modifier(const std::map<std::string, std::string>& changements);

    void ajouterPrescription(const Prescription& p);

    //getters and setters
    string GetidConsultation() const;
    void SetidConsultation(string i);
    Healthcareprof Getprofessionnel() const;
    void Setprofessionnel(Healthcareprof p);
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
};

#endif

