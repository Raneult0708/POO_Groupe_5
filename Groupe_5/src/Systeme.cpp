#include "../include/Systeme.h"
#include "../include/Statistiques.h"
#include "../include/user.h"
#include "../include/Database.h"
#include "../include/Couleur.h"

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

    cout << "2. Connectez-vous en tant que professinnel de santé avec les identifiants qui vous ont été fournis lors de la création de votre compte.\n" << endl;
    cout << "3. Quitter le système." << endl;
    cout << "================================================================\n\n" << endl;

}

void Systeme::afficherAdminMenu(){
                cout << "=============================MENU ADMIN=========================\n\n" << endl;
                cout << "1. Créer le compte d'un nouveau professionnel de santé.\n" << endl;
                cout << "2. Supprimer le compte d'un professionnel de santé.\n" << endl;
                cout << "3. Modifier le rôle d'un professionnel de santé.\n" << endl;
                cout << "4. Voir un dossier médical (avec autorisations du médecin traitant).\n" << endl;
                cout << "5. Voir les statistiques sur l'utilisation du système.\n" << endl;
                cout << "6. Archiver un dossier médical\n" << endl;
                cout << "7. Se déconnecter." << endl;
                cout << "================================================================\n\n" << endl;

}




void Systeme::afficherMedecinMenu(){
    cout << "==============================MENU MEDECIN==========================" << endl;
    cout << "1. Voir un dossier médical." << endl; //fait
    cout << "2. Modifier un dossier médical." << endl;
    cout << "3. Faire des ajouts dans un dossier médical." << endl; //fait
    cout << "4. Faire des suppressions dans un dossier médical." << endl; //fait
    cout << "5. Voir les statistiques du système." << endl; //fait
    cout << "6. Voir son planning." << endl;
    cout << "7. Voir les consultations qui lui sont programmer." << endl;
    cout << "8. Supprimer un dossier médical." << endl; //fait
    cout << "9. Se déconnecter." << endl; //fait
    cout << "================================================================\n\n" << endl;
}

void Systeme::afficherInfirmierMenu(){
    cout << "==============================MENU INFIRMIER==========================" << endl;
    cout << "1. Voir les disponibilités d'un médecin.\n" << endl;
    cout << "2. Programmer un dossier médical.\n" << endl;
    cout << "3. Créer un dossier médical.\n" << endl;
    cout << "4. Voir les statistiques du système.\n" << endl;
    cout << "5. Se déconnecter." << endl;
    cout << "================================================================\n\n" << endl;
}

Dossiermedical Systeme::dossiermedicalrecover(const string& id_dossier){

    Database& db = Database::getInstance();

    Dossiermedical d = db.getDossierById(id_dossier);
    d.SetPatient(db.getPatientByIdDossier(id_dossier));
    d.SetAntecedents(db.getAllAntecedentsByIdDossier(id_dossier));
    d.SetConsultations(db.getAllConsultationsByIdDossier(id_dossier));
    d.Setexamens(db.getAllExamensByIdDossier(id_dossier));
    d.SetPrescriptions(db.getAllPrescriptionsByIdDossier(id_dossier));

    return d;

}

void Systeme::afficherDossierMedical(const string& id_dossier){
    Dossiermedical dos = dossiermedicalrecover(id_dossier);
    cout << "========================================" << endl;
    cout << "---- Informations du patient -------" << endl;
    cout << dos.GetPatient() << endl;
    cout << "------------------------------------" << endl;
    cout << "--- Historique des Consultations ---" << endl;

    // dos.GetConsulations() retourne le std::vector<Consultation>
    for (const auto& consultation : dos.GetConsulations()) {
    // L'opérateur que vous venez de créer est utilisé ici :
        cout << "-" << consultation << endl;
    }
    cout << "------------------------------------" << endl;
    cout << "---- Historique des Antécédents ----" << endl;

    for (const auto& antecedent : dos.GetAntecedents()) {
        cout << "-" << antecedent << endl;
    }
    cout << "------------------------------------" << endl;
    cout << "-- Historique des Examens médicaux --" << endl;

    for (const auto& examenmedical : dos.GetExamens()) {
        cout << "-" << examenmedical << endl;
    }
    cout << "------------------------------------" << endl;
    cout << "--- Historique des Prescriptions ---" << endl;

    for (const auto& prescription : dos.GetPrescriptions()) {
        cout << "-" << prescription << endl;
    }
    cout << "------------------------------------" << endl;



}

void Systeme::afficheroptionajoutdossiermediacl(){
    cout << "==============================OPTIONS D'AJOUTS==========================" << endl;
    cout << "1. Ajout d'un antécédent.\n" << endl;
    cout << "2. Ajout d'une consultation.\n" << endl;
    cout << "3. Ajout d'un examen médical.\n" << endl;
    cout << "4. Ajout d'une prescription.\n" << endl;
    cout << "5. Retour." << endl;
    cout << "================================================================\n\n" << endl;

}

void Systeme::afficheroptionsuppressiondossiermediacl(){
    cout << "===========================OPTIONS DE SUPPRESSION======================" << endl;
    cout << "1. Suppresion d'un antécédent.\n" << endl;
    cout << "2. Suppresion d'une consultation.\n" << endl;
    cout << "3. Suppresion d'un examen médical.\n" << endl;
    cout << "4. Suppresion d'une prescription.\n" << endl;
    cout << "5. Retour." << endl;
    cout << "================================================================\n\n" << endl;

}


void Systeme::afficherAsciiArt() {
    std::cout << Couleur::CYAN_CLAIR << "\n";
    std::cout << "  ███╗   ███╗███████╗██████╗ ██╗██████╗  █████╗ ███████╗███████╗\n";
    std::cout << "  ████╗ ████║██╔════╝██╔══██╗██║██╔══██╗██╔══██╗██╔════╝██╔════╝\n";
    std::cout << "  ██╔████╔██║█████╗  ██║  ██║██║██████╔╝███████║███████╗███████╗\n";
    std::cout << "  ██║╚██╔╝██║██╔══╝  ██║  ██║██║██╔═══╝ ██╔══██║╚════██║╚════██║\n";
    std::cout << "  ██║ ╚═╝ ██║███████╗██████╔╝██║██║     ██║  ██║███████║███████║\n";
    std::cout << "  ╚═╝     ╚═╝╚══════╝╚═════╝ ╚═╝╚═╝     ╚═╝  ╚═╝╚══════╝╚══════╝\n";
    std::cout << Couleur::RESET;
    std::cout << Couleur::OR << "\n        Système de Gestion Médicale - Version 1.0\n" << Couleur::RESET;
    std::cout << Couleur::ARGENT << "        ========================================\n\n" << Couleur::RESET;

}