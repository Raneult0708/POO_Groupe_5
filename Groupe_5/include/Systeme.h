#ifndef SYSTEME_H
#define SYSTEME_H

#include <vector>
#include <string>

#include "../include/user.h"
//#include "statistiques.h"

using namespace std;


// Declaration des variables
class Patient;
class Medecin;
class Infirmier;
class Consultation;
class DossierMedical;
class Prescription;



class Systeme
{
    public:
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
        vector<Medecin*>& GetlisteMedecins();
        vector<Infirmier*>& GetlisteInfirmiers();
        vector<Consultation*>& GetlisteConsultations();
        vector<DossierMedical*>& GetlisteDossiers();
        vector<Prescription*>& GetlistePrescriptions();
        void afficherMainMenu();
        void afficherAdminMenu();
        void afficherDossierMedical(long iddossiermedicale);
        void afficherMedecinMenu();
        void afficherInfirmierMenu();
    protected:

    private:
        vector<user*> listeUtilisateurs;
        vector<Patient*> listePatients;
        vector<Medecin*> listeMedecins;
        vector<Infirmier*> listeInfirmiers;
        vector<Consultation*> listeConsultations;
        vector<DossierMedical*> listeDossiers;
        vector<Prescription*> listePrescriptions;
        //Statistiques stats;
};

#endif // SYSTEME_H
