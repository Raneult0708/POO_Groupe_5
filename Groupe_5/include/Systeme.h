#ifndef SYSTEME_H
#define SYSTEME_H

#include <vector>
#include <string>

#include "../include/user.h"
#include "../include/admin.h"
#include "../include/Statistiques.h"
#include "../include/Dossiermedicale.h"

using namespace std;




class Systeme
{
    public:
#ifdef _WIN32
    // Déclaration uniquement → windows.h sera dans le .cpp
    static void initConsole();
    static void setWindowsColor(short color);
#endif
        Systeme();
        ~Systeme();

        // Méthodes principales
        // Retourne un pointeur vers l'utilisateur authentifié ou nullptr si échec
        user* auhentifierUtilisateur(const string& u, const string& mdp);

        //Génère et retourne les statistiques
        //statistiques genererStatistiques();

        //Gestion des données stubs
        bool sauvegarderDonnees(const string& chemin);
        bool chargerDonnees(const string& chemin);

        //Rechercher
        vector<Patient*> rechercherPatient(const string& nom);

        // Impoet CSV
        bool importerCSV(const string& chemin);


        // Accesseurs
        vector<user*>& GetlisteUtilisateurs();
        vector<Patient*>& GetlistePatients();
        vector<Consultation*>& GetlisteConsultations();
        vector<Dossiermedical*>& GetlisteDossiers();
        vector<Prescription*>& GetlistePrescriptions();
        void afficherMainMenu();
        void afficherAdminMenu();
        void afficherMedecinMenu();
        void afficherInfirmierMenu();
        void afficherDossierMedical(const string& id_dossier);
        Dossiermedical dossiermedicalrecover(const string& id_dossier);
        void afficheroptionajoutdossiermediacl();
        void afficheroptionsuppressiondossiermediacl();
        void afficheroptionmodificationdossiermediacl();
        void afficherAsciiArt();
        void afficherlesjours();
        void afficherleshoraires();
        void saisir_patient(string iddos);
    protected:

    private:
        vector<user*> listeUtilisateurs;
        vector<Patient*> listePatients;
        vector<Consultation*> listeConsultations;
        vector<Dossiermedical*> listeDossiers;
        vector<Prescription*> listePrescriptions;
        //Statistiques stats;
};

#endif // SYSTEME_H
