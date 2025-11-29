#include "../include/Systeme.h"
#include "../include/Statistiques.h"
#include "../include/user.h"

#include <string>
using namespace std;

Systeme::Systeme()
{

}

Systeme::~Systeme()
{
    //dtor
}


// Retourner un pointeur vers l'utilisateurs authentifier ou nullptr
/*
user* systeme::auhentifierUtilisateur(const string& u, const string& mdp)
{
    for (auto* usr : listeUtilisateurs)
    {
        if (usr != nullptr && usr->authentifier(u, mdp))
        {
            return usr;
        }
    }
    return nullptr;
}

 Gerer statistique
statistiques systeme::genererStatistiques()
{
    stats.SetnombreUtilisateurs(static_cast<int>(listeUtilisateurs.size()));
    stats.SetnombrePatients(static_cast<int>(listePatients.size()));
    stats.SetnombreMedecin(static_cast<int>(listeMedecins.size()));
    stats.SetnombreInfirmier(static_cast<int>(listeInfirmiers.size()));
    stats.SetDossiermedicaux(static_cast<int>(listeDossiers.size()));
    stats.SetnombreConsultations(static_cast<int>(listeConsultations.size()));

    return stats;

}
*/

// sauvegarde et chargement
/*
bool systeme::sauvegarderDonnees(const string& chemin)
{
    (void)chemin;
    return false;
}

bool systeme::chargerDonnees(const string& chemin)
{
    (void)chemin;
    return false;
}

// Rechercher patient
vector<Patient*> systeme::rechercherPatient(const string& nom)
{
    vector<Patient*> resultats;
    // modification à faire si la classe Patient est complètement implimenté
    return resultats;
}

// Import CSV
bool systeme::importerCSV(const string& chemin)
{
    (void)chemin;
    return false;
}

//Accesseurs
vector<user*>& systeme::GetlisteUtilisateurs()
{
    return listeUtilisateurs;
}

vector<Patient*>& systeme::GetlistePatients()
{
    return listePatients;
}

vector<Medecin*>& systeme::GetlisteMedecins()
{
    return listeMedecins;
}

vector<Infirmier*>& systeme::GetlisteInfirmiers()
{
    return listeInfirmiers;
}

vector<Consultation*>& systeme::GetlisteConsultations()
{
    return listeConsultations;
}
vector<DossierMedical*>& systeme::GetlisteDossiers()
{
    return listeDossiers;
}

vector<Prescription*>& systeme::GetlistePrescriptions()
{
    return listePrescriptions;
}
*/

void Systeme::afficherMainMenu(){
    cout << "================================================================" << endl;
    cout << "******** Bienvenue dans le système de gestion médicales ********" << endl;
    cout << "================================================================" << endl;
    cout << "1. Connectez-vous en tant qu'administrateur avec les identifiants suivants :" << endl;
    if (user::compteurUtilisateurs == 0){
        cout << "   - Nom d'utilisateur : " << "MediAdmin" << endl;
        cout << "   - Mot de passe : " << "admin123" << endl;

    }

    cout << "================================================================\n\n" << endl;
    cout << "2. Connectez-vous en tant que professinnel de santé avec les identifiants qui vous ont été fournis lors de la création de votre compte." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "3. Quitter le système." << endl;
    cout << "================================================================\n\n" << endl;

}

void Systeme::afficherAdminMenu(){
                cout << "=============================MENU ADMIN=========================\n\n" << endl;
                cout << "1. Créer le compte d'un nouveau professionnel de santé." << endl;
                cout << "================================================================\n\n" << endl;
                cout << "2. Supprimer le compte d'un professionnel de santé." << endl;
                cout << "================================================================\n\n" << endl;
                cout << "3. Modifier le rôle d'un professionnel de santé." << endl;
                cout << "================================================================\n\n" << endl;
                cout << "4. Voir un dossier médical (avec autorisations du médecin traitant)." << endl;
                cout << "================================================================\n\n" << endl;
                cout << "5. Voir les statistiques sur l'utilisation du système." << endl;
                cout << "================================================================\n\n" << endl;
                cout << "6. Archiver un dossier médical" << endl;
                cout << "================================================================\n\n" << endl;
                cout << "7. Se déconnecter." << endl;
                cout << "================================================================\n\n" << endl;

}



void Systeme::afficherDossierMedical(long iddossiermedicale){

}

void Systeme::afficherMedecinMenu(){
    cout << "==============================MENU MEDECIN==========================" << endl;
    cout << "1. Voir un dossier médical." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "2. Modifier un dossier médical." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "3. Voir les statistiques du système." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "4. Voir son planning." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "5. Voir les consultations qui lui sont programmer." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "6. Se déconnecter." << endl;
    cout << "================================================================\n\n" << endl;
}

void Systeme::afficherInfirmierMenu(){
    cout << "==============================MENU INFIRMIER==========================" << endl;
    cout << "1. Voir les disponibilités d'un médecin." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "2. Programmer un dossier médical." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "3. Créer un dossier médical." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "4. Voir les statistiques du système." << endl;
    cout << "================================================================\n\n" << endl;
    cout << "5. Se déconnecter." << endl;
    cout << "================================================================\n\n" << endl;
}
