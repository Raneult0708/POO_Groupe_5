#include <iostream>
#include <limits>
#include <algorithm> // N�cessaire pour std::all_of
#include "./include/user.h"
#include "./include/admin.h"
#include "./include/Database.h"
#include "./include/Statistiques.h"
#include "./include/Systeme.h"
#include "./include/Couleur.h"
using namespace std;

int main()
{

    Systeme systeme;

bool continuer_main = true;
while (continuer_main)
{
    admin admin1("Pierre", "Dossou", "admin", "admin@bj.com", "0140050505");
    systeme.afficherMainMenu();
    string choix;
    int choix_to_use = 0;

    try
    {
        cout << "Quel est votre choix ?" << endl;
        // Tentative de lecture de l'entr�e
        if (!(std::cin >> choix)) {
            // Si la lecture �choue imm�diatement (c'est ce qui manquait  avant)
            throw std::runtime_error("Erreur de lecture de l'entr�e.\n\n");
        }

        // La fonction std::all_of v�rifie si tous les caract�res sont des chiffres.
        if (!std::all_of(choix.begin(), choix.end(), ::isdigit)) {
            // L'entr�e n'est pas un nombre (ex: "p", "a1", "choix")
            throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, 2 ou 3), non une lettre ou un mot.\n\n");
        }

        // convertis un entier
        choix_to_use = stoi(choix);

        // V�rification de la plage de valeurs (Le menu principal a 3 options : 1, 2, 3)
        if (choix_to_use < 1 || choix_to_use > 3) {
            throw invalid_argument("Choix invalide. Veuillez s�lectionner 1, 2 ou 3.\n\n");
        }

    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        std::cin.clear(); // R�initialise l'�tat d'erreur (failbit) de cin
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'� la fin de la ligne
        continue;
    }

    switch (choix_to_use)
    {
    case 1:
        {
            cout << "Vous avez choisi de vous connecter en tant qu'administrateur." << endl;
            string username_input;
            cout << "Entrez votre nom d'utilisateur : ";
            std::getline(std::cin >> std::ws, username_input);
            string password_input;
            cout << "Entrez votre mot de passe : ";
            std::getline(std::cin >> std::ws, password_input);
            if (admin1.authentifier(username_input, password_input)){
                cout << "Authentification r�ussie !" << endl;
                cout << "================================================================\n\n" << endl;
                cout << "Vous �tes maintenant connect� en tant qu'administrateur." << endl;
                bool continuer_admin = true;
                while(continuer_admin){
                systeme.afficherAdminMenu();
                string admin_choix;
                int choix_to_use_admin = 0;
                try {
                    cout << "Quel est v�tre choix ?" << endl;
                    // Tentative de lecture de l'entr�e
                    if (!(std::cin >> admin_choix)) {
                        // Si la lecture �choue imm�diatement (c'est ce qui manquait  avant)
                        throw std::runtime_error("Erreur de lecture de l'entr�e.\n\n");
                    }

                    // La fonction std::all_of v�rifie si tous les caract�res sont des chiffres.
                    if (!std::all_of(admin_choix.begin(), admin_choix.end(), ::isdigit)) {
                        // L'entr�e n'est pas un nombre (ex: "p", "a1", "choix")
                        throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 7), non une lettre ou un mot.\n\n");
                    }

                    // fais la conversion
                    choix_to_use_admin = stoi(admin_choix);

                    // V�rification de la plage de valeurs (Le menu principal a 3 options : 1, 2, 3)
                    if (choix_to_use_admin < 1 || choix_to_use_admin > 7) {
                        throw invalid_argument("Choix invalide. Veuillez s�lectionner un chiffre entre 1 et 7.\n\n");
                    }

                }
                catch(const std::exception& e)
                {
                    std::cerr << e.what() << '\n';
                    std::cin.clear(); // R�initialise l'�tat d'erreur (failbit) de cin
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'� la fin de la ligne
                    continue;
                }
                // ici on continue selon le choix de l'admin
                switch (choix_to_use_admin)
                {
                case 1:
                    admin1.creer_compte();
                    break;
                case 2:
                    {
                        cout << "Entrer l'id de l'utilisateur � supprimer :" << endl;
                        long user_id;
                        cin >> user_id;
                        if (admin1.supprimer_compte(user_id)){
                            cout << "Utilisateur supprim� avec succ�s." << endl;
                        }
                        else {
                            cout << "�chec de la suppression de l'utilisateur." << endl;
                        }
                    }
                    break;
                case 3:
                    {
                        cout << "Entrer l'id de l'utilisateur dont le r�le sera modifier :" << endl;
                        long user_id;
                        cin >> user_id;
                        cout << "Entrer le nouveau r�le :" << endl;
                        string new_role;
                        cin >> new_role;
                        if (admin1.modifier_role(user_id, new_role)){
                            cout << "R�le modifi� avec succ�s." << endl;
                        }
                        else {
                            cout << "�chec de la modification du r�le." << endl;
                        }
                    }
                    break;
                case 4:
                    {
                        cout << "Quel est l'ID du dossier m�dical � consulter ?" << endl;
                        string id;
                        cin >> id;
                        if (Database::getInstance().getDossierById(id).GetauthforAdminByMed() == true){
                            cout << "Vous avez l'autorisation pour consulter ce dossier." << endl;
                            systeme.afficherDossierMedical(id);
                        }else{
                            cout << Couleur::ROUGE << "Vous n'avez pas acc�s � ce dossier" << Couleur::RESET << endl;
                        }
                        break;
                    }

                case 5:
                    {
                        Statistiques stats;
                        stats.importerCSV("data.csv");
                        cout << stats.afficher() << "\n" << endl ;
                    }
                    break;
                case 6:
                    {
                        continuer_admin = false;
                        cout << "\n\nD�connexion r�ussie. Au revoir !\n\n" << endl;
                    }
                    break;



                default:
                    break;
                }

                }

            }
            else {
                cout << "�chec de l'authentification." << endl;
            }
            break;
        }
    case 2:
        {

            cout << "Vous avez choisi de vous connecter en tant que professionnel de sant�." << endl;
            string username_input;
            cout << "Entrez votre nom d'utilisateur : ";
            std::getline(std::cin >> std::ws, username_input);
            string password_input;
            cout << "Entrez votre mot de passe : ";
            std::getline(std::cin >> std::ws, password_input);
            user h = Database::getInstance().getUserByUsername(username_input);
            cout << "DEBUG: ifpasswordischanged = " << h.Getifpasswordischanged() << endl;
            if(h.authentifier(username_input, password_input)){
                cout << "Authentification r�ussie !" << endl;
                cout << "================================================================\n\n" << endl;
                cout << "Vous �tes maintenant connect� en tant que professionnel de sant�." << endl;
                if(!h.Getifpasswordischanged()){
                cout << "Vous devez maintenant changer votre password" << endl;
                int i = 0;
                while( i < 3){
                string old_pwd;
                cout << "Quel �tait l'ancien password ?" << endl;
                cin >> old_pwd;
                string new_pwd;
                cout << "Quel est le nouveau password ?" << endl;
                cin >> new_pwd;
                if(h.modifier_password(old_pwd, new_pwd)){
                    cout << "Le mot de passse a �t� bien chang�" << endl;
                    h.Setifpasswordischanged(true);
                    Database::getInstance().modifierUserfirstconnection(h);
                    break;
                }else{
                    cout << "Le mot de passe n'a pas �t� bien chang�, reprenez, il vous reste " << 3 - i + 1 << " tentatives." << endl;
                }
                i++;
                }
                }
                if (h.Getifpasswordischanged()){
                if (h.Getrole() == "infirmier"){
                    bool continuer_infirmier = true;
                    while(continuer_infirmier){
                        systeme.afficherInfirmierMenu();
                        string infirmier_choix;
                        int choix_to_use_infirmier = 0;
                        try {
                            cout << "Quel est v�tre choix ?" << endl;
                            if (!(std::cin >> infirmier_choix)) {
                                throw std::runtime_error("Erreur de lecture de l'entr�e.\n\n");
                            }
                            if (!std::all_of(infirmier_choix.begin(), infirmier_choix.end(), ::isdigit)) {
                                throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 5), non une lettre ou un mot.\n\n");
                            }
                            choix_to_use_infirmier = stoi(infirmier_choix);
                            if (choix_to_use_infirmier < 1 || choix_to_use_infirmier > 5) {
                                throw invalid_argument("Choix invalide. Veuillez s�lectionner un chiffre entre 1 et 5.\n\n");
                            }
                        }
                        catch(const std::exception& e)
                        {
                            std::cerr << e.what() << '\n';
                            std::cin.clear(); // R�initialise l'�tat d'erreur (failbit) de cin
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'� la fin de la ligne
                            continue;
                        }
                        switch (choix_to_use_infirmier)
                        {
                        case 1:
                            {
                                cout << "Quel est l'ID du m�decin dont le planning veut �tre consult� ? " << endl;
                                string id;
                                cin >> id;
                                Planning planning = Database::getInstance().chargerPlanningComplet(id);
                                planning.afficherPlanning();
                                break;

                            }

                        case 2:
                            {

                                cout << "Quel est l'ID du m�decin qui effectuera la consultation ? " << endl;
                                string id;
                                cin >> id;
                                Planning planning = Database::getInstance().chargerPlanningComplet(id);

                               // V�rifier que le planning existe
                                if (planning.getIdPlanning().empty()) {
                                    cout << Couleur::ROUGE << "Aucun planning trouv� pour ce m�decin" << Couleur::RESET << endl;
                                    break;
                                }
                                cout << "Quel sera le jour de la consultation ?" << endl;
                                systeme.afficherlesjours();
                                string jour;
                                cin >> jour;
                                if (!std::all_of(jour.begin(), jour.end(), ::isdigit)) {
                                    cout << Couleur::ROUGE << "Erreur: Veuillez entrer un chiffre" << Couleur::RESET << endl;
                                    break;
                                }
                                int veryjour = stoi(jour);
                                if (veryjour < 0 || veryjour >= 5) {
                                    cout << Couleur::ROUGE << "Jour invalide (0-4)" << Couleur::RESET << endl;
                                    break;
                                }
                                cout << "Quel sera l'heure de la consultation ?" << endl;
                                systeme.afficherleshoraires();
                                string horaire;
                                cin >> horaire;
                                if (!std::all_of(horaire.begin(), horaire.end(), ::isdigit)) {
                                    cout << Couleur::ROUGE << "Erreur: Veuillez entrer un chiffre" << Couleur::RESET << endl;
                                    break;
                                }
                                int veryhoraire = stoi(horaire);
                                if (veryhoraire < 0 || veryhoraire >= 16) {
                                    cout << Couleur::ROUGE << "Horaire invalide (0-15)" << Couleur::RESET << endl;
                                    break;
                                }
                                cout << "Quel est l'ID du dossier du patient qui veut subir une consultation ? " << endl;
                                string iddos;
                                cin >> iddos;
                                Dossiermedical dossier = Database::getInstance().getDossierById(iddos);
                                if (dossier.GetIddossiermedicale().empty()) {
                                    cout << Couleur::ROUGE << "Dossier m�dical inexistant" << Couleur::RESET << endl;
                                    break;
                                }
                                bool success = Database::getInstance().reserverCreneau(
                                    planning.getIdPlanning(),
                                    veryjour,
                                    veryhoraire,
                                    iddos,
                                    "Consultation g�n�rale"
                                );
                                if (success) {
                                    cout << Couleur::VERT << "Consultation programm�e avec succ�s!" << Couleur::RESET << endl;
                                    cout << "Jour: " << veryjour << " | Horaire: " << veryhoraire << endl;
                                    Planning planningMisAJour = Database::getInstance().chargerPlanningComplet(id);
                                } else {
                                    cout << Couleur::ROUGE << "�chec de la r�servation (cr�neau d�j� occup� ?)" << Couleur::RESET << endl;
                                }
                                break;
                            }

                        case 3:
                            {
                                Dossiermedical dosm;
                                Database::getInstance().saveDossier(dosm);
                                systeme.saisir_patient(dosm.GetIddossiermedicale());
                                cout << Couleur::VERT << "Dossier N�" << dosm.GetIddossiermedicale() << "  cr�e avec succ�s."  << Couleur::RESET << endl;
                                break;

                            }

                        case 4:
                        {

                            Statistiques stats;
                            cout << stats.afficher() << "\n" << endl;
                        }


                            break;
                        case 5:
                        {

                            continuer_infirmier = false;
                            cout << "Vous venez de vous d�connecter" << endl;
                        }
                        break;

                        default:
                            break;
                        }
                    }
                }else if (h.Getrole() == "medecin"){
                    bool continuer_medecin = true;
                    while(continuer_medecin){
                        systeme.afficherMedecinMenu();
                        string medecin_choix;
                        int choix_to_use_medecin = 0;
                        try {
                            cout << "Quel est v�tre choix ?" << endl;
                            if (!(std::cin >> medecin_choix)) {
                                throw std::runtime_error("Erreur de lecture de l'entr�e.\n\n");
                            }
                            if (!std::all_of(medecin_choix.begin(), medecin_choix.end(), ::isdigit)) {
                                throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 6), non une lettre ou un mot.\n\n");
                            }
                            choix_to_use_medecin = stoi(medecin_choix);
                            if (choix_to_use_medecin < 1 || choix_to_use_medecin > 7) {
                                throw invalid_argument("Choix invalide. Veuillez s�lectionner un chiffre entre 1 et 6.\n\n");
                            }
                        }
                        catch(const std::exception& e)
                        {
                            std::cerr << e.what() << '\n';
                            std::cin.clear(); // R�initialise l'�tat d'erreur (failbit) de cin
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'� la fin de la ligne
                            continue;
                        }
                        switch (choix_to_use_medecin)
                        {
                        case 1:
                            {

                                cout << "Quel est l'ID du dossier que vous voulez visualiser ? : " << endl;
                                string id;
                                cin >> id;
                                systeme.afficherDossierMedical(id);
                                break;
                            }

                        case 2:
                            {
                                bool continuer_ajout = true;
                                while (continuer_ajout){
                                systeme.afficheroptionajoutdossiermediacl();
                                string ajout_choix;
                                int choix_to_use_ajout = 0;
                                try
                                {
                                    cout << "Quel est v�tre choix ?" << endl;
                                    if (!(std::cin >> ajout_choix)) {
                                        throw std::runtime_error("Erreur de lecture de l'entr�e.\n\n");
                                    }
                                    if (!std::all_of(ajout_choix.begin(), ajout_choix.end(), ::isdigit)) {
                                        throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 5), non une lettre ou un mot.\n\n");
                                    }
                                    choix_to_use_ajout = stoi(ajout_choix);
                                    if (choix_to_use_ajout < 1 || choix_to_use_ajout > 5) {
                                        throw invalid_argument("Choix invalide. Veuillez s�lectionner un chiffre entre 1 et 5.\n\n");
                                    }

                                }
                                catch(const std::exception& e)
                                {
                                    std::cerr << e.what() << '\n';
                                    std::cin.clear(); // R�initialise l'�tat d'erreur (failbit) de cin
                                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'� la fin de la ligne
                                    continue;
                                }
                                switch (choix_to_use_ajout)
                                {
                                case 1:
                                    {
                                        cout << "Quel est l'id du dossier m�dical concern� ?" << endl ;
                                        string iddos;
                                        cin >> iddos;
                                        cout << "Quel est le type d'ant�c�dent ?" << endl ;
                                        string type;
                                        std::getline(std::cin >> std::ws, type);
                                        cout << "Donnez toute la description de l'ant�c�dent (ne toucher la touche entr�e que si vous avez totalement fini de mettre toute la description)" << endl ;
                                        string description;
                                        getline(std::cin >> std::ws, description);
                                        string idpro = h.Getid();
                                        Antecedent ant(type, description, idpro, iddos);
                                        Database::getInstance().saveAntecedent(ant);
                                        break;
                                    }
                                case 2:
                                    {
                                        cout << "Quel est l'id du dossier m�dical concern� ?" << endl ;
                                        string iddos;
                                        cin >> iddos;
                                        cout << "La date o� la consutation a commenc� sous forme 25-12-02 : " << endl;
                                        string date;
                                        std::getline(std::cin >> std::ws, date);
                                        cout << "L'heure o� la consutation a commenc� sous forme 15:24:00 : " << endl;
                                        string heure;
                                        std::getline(std::cin >> std::ws, heure);
                                        cout << "Quel est le motif de la consultation ?" << endl;
                                        string motif;
                                        std::getline(std::cin >> std::ws, motif);
                                        cout << "Observations faites " << endl;
                                        string observation;
                                        std::getline(std::cin >> std::ws, observation);
                                        cout << "Diagnostic :" << endl;
                                        string diagnostic;
                                        std::getline(std::cin >> std::ws, diagnostic);
                                        string idpro = h.Getid();
                                        Consultation cons(idpro, date, heure, motif, observation, diagnostic, iddos, StatutConsultation::Validee);
                                        Database::getInstance().saveConsultation(cons);
                                        break;
                                    }
                                case 3:
                                    {
                                        cout << "Quel est l'id du dossier m�dical concern� ?" << endl ;
                                        string iddos;
                                        cin >> iddos;
                                        cout << "Type de l'examen : " << endl;
                                        string type;
                                        std::getline(std::cin >> std::ws, type);
                                        cout << "R�sultat de l'examen : " << endl;
                                        string resultat;
                                        std::getline(std::cin >> std::ws, resultat);
                                        string idpro = h.Getid();
                                        Examenmedical exam(type, resultat, idpro, iddos);
                                        Database::getInstance().saveExamenmedical(exam);
                                        break;


                                        break;
                                    }
                                case 4:
                                    {
                                        cout << "Quel est l'id du dossier m�dical concern� ?" << endl ;
                                        string iddos;
                                        cin >> iddos;
                                        cout << "De quel m�dicament s'agit il ? : " << endl;
                                        string meds;
                                        std::getline(std::cin >> std::ws, meds);
                                        cout << "Quelle est la posologie : " << endl;
                                        string poso;
                                        std::getline(std::cin >> std::ws, poso);
                                        cout << "Donnez la date de d�but sous forme (2025-11-25) : " << endl;
                                        string datedebut;
                                        std::getline(std::cin >> std::ws, datedebut);
                                        cout << "Donnez la date de fin sous forme (2025-11-25) : " << endl;
                                        string datefin;
                                        std::getline(std::cin >> std::ws, datefin);
                                        string iddoc = h.Getid();
                                        Prescription pres(iddos, meds, poso, datedebut, datefin, iddoc);
                                        Database::getInstance().savePrescription(pres);

                                        break;
                                    }
                                case 5:
                                    {
                                        continuer_ajout = false;
                                        break;
                                    }

                                default:
                                    break;
                                }

                                }
                                break;
                            }

                        case 3:
                            {

                                bool continuer_suppression = true;
                                while (continuer_suppression){
                                systeme.afficheroptionsuppressiondossiermediacl();
                                string suppression_choix;
                                int choix_to_use_suppression = 0;
                                try
                                {
                                    cout << "Quel est v�tre choix ?" << endl;
                                    if (!(std::cin >> suppression_choix)) {
                                        throw std::runtime_error("Erreur de lecture de l'entr�e.\n\n");
                                    }
                                    if (!std::all_of(suppression_choix.begin(), suppression_choix.end(), ::isdigit)) {
                                        throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 5), non une lettre ou un mot.\n\n");
                                    }
                                    choix_to_use_suppression = stoi(suppression_choix);
                                    if (choix_to_use_suppression < 1 || choix_to_use_suppression > 5) {
                                        throw invalid_argument("Choix invalide. Veuillez s�lectionner un chiffre entre 1 et 5.\n\n");
                                    }

                                }
                                catch(const std::exception& e)
                                {
                                    std::cerr << e.what() << '\n';
                                    std::cin.clear(); // R�initialise l'�tat d'erreur (failbit) de cin
                                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'� la fin de la ligne
                                    continue;
                                }
                                switch (choix_to_use_suppression)
                                {
                                case 1:
                                    {
                                        cout << "Quel est l'id de l'ant�c�dent � supprimer ?" << endl ;
                                        string idant;
                                        cin >> idant;
                                        Antecedent ant = Database::getInstance().getAntecedentById(idant);
                                        Database::getInstance().deleteAntecedent(ant);
                                        break;
                                    }
                                case 2:
                                    {
                                        cout << "Quel est l'id de la consultation � supprimer ?" << endl ;
                                        string idcons;
                                        cin >> idcons;
                                        Consultation cons = Database::getInstance().getConsultationById(idcons);
                                        Database::getInstance().deleteConsultation(cons);
                                        break;
                                    }
                                case 3:
                                    {
                                        cout << "Quel est l'id de l'examen m�dical � supprimer ?" << endl ;
                                        string idexm;
                                        cin >> idexm;
                                        Examenmedical exm = Database::getInstance().getExamenById(idexm);
                                        Database::getInstance().deleteExamenmedical(exm);
                                        break;
                                    }
                                case 4:
                                    {
                                        cout << "Quel est l'id de la prescription � supprimer ?" << endl ;
                                        string idpres;
                                        cin >> idpres;
                                        Prescription pres = Database::getInstance().getPrescriptionById(idpres);
                                        Database::getInstance().deletePrescription(pres);
                                        break;
                                    }
                                case 5:
                                    {
                                        continuer_suppression = false;
                                        break;
                                    }

                                default:
                                    break;
                                }

                                }

                                break;
                            }

                        case 4:
                            {
                                Statistiques stats;
                                cout << stats.afficher() << "\n" << endl;
                            }
                            /* code */
                            break;

                        case 5:
                            {
                                Planning planning = Database::getInstance().chargerPlanningComplet(h.Getid());
                                planning.afficherPlanning();
                                break;
                            }
                        case 6:
                            {
                                cout << "Quel est l'id du dossier m�dical � supprimer ? " << endl;
                                string iddos;
                                cin >> iddos;
                                Dossiermedical dos = Database::getInstance().getDossierById(iddos);
                                Database::getInstance().deleteDossier(dos);
                                break;
                            }
                        case 7:
                            {
                                continuer_medecin = false;
                                cout << "Vous venez de vous d�connecter. Bye." << endl;
                            }

                        default:
                            break;
                        }
                    }

                }
                }


            }else{
                cout << "�chec de l'authentification." << endl;

            }
            break;
        }
    case 3:
        {
            continuer_main = false;
            cout << "Bye. � la prochaine. Les donn�es du syt�me ont �t� sauvegard�es " << endl;
        }
    default:
        break;
    }
}





    return 0;
}
