#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include "../include/user.h"
#include <string>
#include <vector>
#include "../include/Dossiermedicale.h"
#include "../include/Database.h"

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
        Antecedent getAntecedentByIdDossier(const string& id);
        int getAntecedentCount();
        void saveAntecedent(const Antecedent& ant);
        void deleteAntecedent(const Antecedent& ant);

        //concernant les prescriptions
        Prescription getPrescriptionByIdDossier(const string& id);
        int getPrescriptionCount();
        void savePrescription(const Prescription& pre);
        void deletePrescription(const Prescription& pre);

        //concernant les consultations
        Consultation getConsultationByIdDossier(const string& id);
        int getConsultationCount();
        void saveConsultation(const Consultation& con);
        void deleteConsultation(const Consultation& con);

        //concernant les examens medicaux
        Examenmedical getExamenmedicalByIdDossier(const string& id);
        int getExamenmedicalCount();
        void saveExamenmedical(const Examenmedical& exa);
        void deleteExamenmedical(const Examenmedical& exa);



    private:
        sqlite3* db;
        void createTableUser();
        void createTableDossierMedical();
        void createTablePatient();
        void createTableAntecedent();
        void createTablePrescription();
        void createTableConsultation();
        void createTableExamenMedical();
        Database(const std::string& dbFile);

    protected:
};


#endif // DATABASE_H


