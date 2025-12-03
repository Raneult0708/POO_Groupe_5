#ifndef DATABASE_H
#define DATABASE_H

#include "../include/user.h"
#include <string>
#include <vector>
#include "../include/Dossiermedicale.h"
#include "../include/Database.h"
#include "../include/Planning.h"
#include "sqlite3.h"

#include <string>
using namespace std;

class Database
{
    public:
        ~Database();

        Database(const Database&) = delete;
        void operator=(const Database&) = delete;

        //getters and setters
        sqlite3* Getdb() { return db; }
        void Setdb(sqlite3* val) { db = val; }

        // Database methods
        //empêche d'avoir plusieurs instances de la base de données
        static Database& getInstance();
        void createAdmin();

        //concernant les users
        void saveUser(const user& u);
        void deleteUser(const user& u);
        user getUserByUsername(const std::string& username);
        user getUserById(const std::string& id);
        user modifierUserrole(const user& u);
        user modifierUserpassword(const user& u);
        int getUserCount();
        std::vector<user> getAllUsers();
        int getUserMedecinCount();
        int getUserInfirmierCount();
        void modifierUserfirstconnection(const user& u);

        //concernant les dossiers médicaux
        Dossiermedical getDossierById(const string& id);
        int getDossierCount();
        void saveDossier(const Dossiermedical& d);
        void deleteDossier(const Dossiermedical& d);

        //concernant les patients
        Patient getPatientByIdDossier(const string& id);
        int getPatientCount();
        void savePatient(const Patient& pat);
        void deletePatient(const Patient& pat);

        //concernant les antécédents
        vector<Antecedent> getAllAntecedentsByIdDossier(const string& idDossier);
        int getAntecedentCount();
        void saveAntecedent(const Antecedent& ant);
        void deleteAntecedent(const Antecedent& ant);
        Antecedent getAntecedentById(const string& id);

        //concernant les prescriptions
        vector<Prescription> getAllPrescriptionsByIdDossier(const string& idDossier) ;
        int getPrescriptionCount();
        void savePrescription(const Prescription& pre);
        void deletePrescription(const Prescription& pre);
        Prescription getPrescriptionById(const string& id);

        //concernant les consultations
        vector<Consultation> getAllConsultationsByIdDossier(const string& idDossier);
        int getConsultationCount();
        void saveConsultation(const Consultation& con);
        void deleteConsultation(const Consultation& con);
        Consultation getConsultationById(const string& id) ;

        //concernant les examens medicaux
        vector<Examenmedical> getAllExamensByIdDossier(const string& idDossier) ;
        int getExamenmedicalCount();
        void saveExamenmedical(const Examenmedical& exa);
        void deleteExamenmedical(const Examenmedical& exa);
        Examenmedical getExamenById(const string& id);

        //concernant les planning
        void savePlanning(const Planning& plan);
        Planning getPlanningByIdMedecin(const string& idMedecin);
        int getPlanningCount();
        void creerPlanningComplet(const Planning& plan);
        Planning chargerPlanningComplet(const string& idMedecin);
        bool reserverCreneau(const string& idPlanning, int jour, int heureIndex,
                               const string& idDossierPatient, const string& motif);
        bool libererCreneau(const string& idPlanning, int jour, int heureIndex);


        //concernant les créneaux
        void saveCreneau(const creneau& cren);
        vector<creneau> getAllCreneauxByIdPlanning(const string& idPlanning);
        void deleteCreneau(const creneau& cren);
        int getCreneauCount();





    private:
        sqlite3* db;
        void createTableUser();
        void createTableDossierMedical();
        void createTablePatient();
        void createTableAntecedent();
        void createTablePrescription();
        void createTableConsultation();
        void createTableExamenMedical();
        void createTablePlanning();
        void createTableCreneaux();
        Database(const std::string& dbFile);

    protected:
};


#endif // DATABASE_H


