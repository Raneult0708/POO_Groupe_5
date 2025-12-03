#include "../include/Systeme.h"
#include "../include/Statistiques.h"
#include "../include/user.h"
#include "../include/Database.h"
#include "../include/Couleur.h"
#include <limits> //pour std::numeric_limits


#include <string>

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

using namespace std;

Systeme::Systeme()
{

}

Systeme::~Systeme()
{
    //dtor
}



void Systeme::afficherMainMenu(){
    cout << "================================================================" << endl;
    cout << "******** Bienvenue dans le système de gestion médicales ********" << endl;
    cout << "================================================================" << endl;
    cout << "1. Connectez-vous en tant qu'administrateur" << endl; //fait //testé

    cout << "2. Connectez-vous en tant que professinnel de santé avec les identifiants qui vous ont été fournis lors de la création de votre compte.\n" << endl; //fait
    cout << "3. Quitter le système." << endl; //fait
    cout << "================================================================\n\n" << endl;

}

void Systeme::afficherAdminMenu(){
                cout << "=============================MENU ADMIN=========================\n\n" << endl;
                cout << "1. Créer le compte d'un nouveau professionnel de santé.\n" << endl; //fait //testé
                cout << "2. Supprimer le compte d'un professionnel de santé.\n" << endl; //fait //testé
                cout << "3. Modifier le rôle d'un professionnel de santé.\n" << endl; //fait
                cout << "4. Voir un dossier médical (avec autorisations du médecin traitant).\n" << endl; //fait //testé
                cout << "5. Voir les statistiques sur l'utilisation du système.\n" << endl; //fait //testé
                cout << "6. Se déconnecter." << endl; //fait
                cout << "================================================================\n\n" << endl;

}




void Systeme::afficherMedecinMenu(){
    cout << "==============================MENU MEDECIN==========================" << endl;
    cout << "1. Voir un dossier médical." << endl; //fait
    cout << "2. Faire des ajouts dans un dossier médical." << endl; //fait
    cout << "3. Faire des suppressions dans un dossier médical." << endl; //fait
    cout << "4. Voir les statistiques du système." << endl; //fait
    cout << "5. Voir son planning." << endl; //fait
    cout << "6. Supprimer un dossier médical." << endl; //fait
    cout << "7. Se déconnecter." << endl; //fait
    cout << "================================================================\n\n" << endl;
}

void Systeme::afficherInfirmierMenu(){
    cout << "==============================MENU INFIRMIER==========================" << endl;
    cout << "1. Voir les disponibilités d'un médecin.\n" << endl; //fait
    cout << "2. Programmer une consultation.\n" << endl; //fait
    cout << "3. Créer un dossier médical.\n" << endl; //fait
    cout << "4. Voir les statistiques du système.\n" << endl; //fait
    cout << "5. Se déconnecter." << endl; //fait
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

void Systeme::afficheroptionmodificationdossiermediacl(){
    cout << "===========================OPTIONS DE SUPPRESSION======================" << endl;
    cout << "1. Modification d'un antécédent.\n" << endl;
    cout << "2. Modification d'une consultation.\n" << endl;
    cout << "3. Modification d'un examen médical.\n" << endl;
    cout << "4. Modification d'une prescription.\n" << endl;
    cout << "5. Retour." << endl;
    cout << "================================================================\n\n" << endl;

}


void Systeme::afficherAsciiArt() {
    // Activer le support ANSI sur Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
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

void Systeme::afficherleshoraires(){

        const std::string horaires[][2] = {
            {"08h00", "08h30"}, {"08h30", "09h00"}, {"09h00", "09h30"}, {"09h30", "10h00"},
            {"10h00", "10h30"}, {"10h30", "11h00"}, {"11h00", "11h30"}, {"11h30", "12h00"},
            {"14h00", "14h30"}, {"14h30", "15h00"}, {"15h00", "15h30"}, {"15h30", "16h00"},
            {"16h00", "16h30"}, {"16h30", "17h00"}, {"17h00", "17h30"}, {"17h30", "18h00"}
        };
    for(int i = 0; i < 16; i++){

        cout << Couleur::FOND_JAUNE << "---- " << i + 1 << ".  De " << horaires[i][0] << " à " << horaires[i][1] << "." << Couleur::RESET << endl;
    }
}

void Systeme::afficherlesjours(){
    const string jours[5] = {"Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi"};
    for (int i = 0; i < 5; i++){

        cout << Couleur::FOND_JAUNE << "---- " << i + 1 << ". " << jours[i] << "." << Couleur::RESET << endl;
    }
}

void Systeme::saisir_patient(string iddos) {
    std::string nom, prenom, residence, profession, telephone, courriel, situationMatrimoniale, idDossier;
    int age;
    float taille;
    double poids;

    std::cout << "------------------------------------------" << std::endl;
    std::cout << "Formulaire pour receuillir les infos usuelles d'un Nouveau Patient" << std::endl;
    std::cout << "------------------------------------------" << std::endl;

    std::cout << "1. Nom du patient : ";
    std::getline(std::cin >> std::ws, nom);

    std::cout << "2. Prénom du patient : ";
    std::getline(std::cin >> std::ws, prenom);

    std::cout << "3. Résidence  : ";
    std::getline(std::cin >> std::ws, residence);

    std::cout << "4. Profession  : ";
    std::getline(std::cin >> std::ws, profession);

    std::cout << "5. Téléphone : ";
    std::getline(std::cin >> std::ws, telephone);

    std::cout << "6. Courriel : ";
    std::getline(std::cin >> std::ws, courriel);

    std::cout << "7. Situation Matrimoniale  : ";
    std::getline(std::cin >> std::ws, situationMatrimoniale);

    std::cout << "9. Âge : ";
    while (!(std::cin >> age) || age < 0) {
        std::cout << "Valeur invalide. Veuillez entrer un nombre entier positif pour l'âge : ";
        std::cin.clear(); // Réinitialise l'état d'erreur de cin
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore l'ancienne entrée
    }

    std::cout << "10. Taille (en mètres, ex: 1.75) : ";
    while (!(std::cin >> taille) || taille <= 0.0) {
        std::cout << "Valeur invalide. Veuillez entrer un nombre positif pour la taille : ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "11. Poids (en kg, ex: 75.5) : ";
    while (!(std::cin >> poids) || poids <= 0.0) {
        std::cout << "Valeur invalide. Veuillez entrer un nombre positif pour le poids : ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    Patient nouveauPatient(nom, prenom, age, taille, poids, residence, profession, telephone, courriel, situationMatrimoniale, idDossier);
    Database::getInstance().savePatient(nouveauPatient);
}

void Systeme::setWindowsColor(short color) {
    #ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
    #endif
}
