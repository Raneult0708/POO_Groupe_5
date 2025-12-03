#include <iostream>
#include <limits>
#include <algorithm> // Nécessaire pour std::all_of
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
    systeme.afficherAsciiArt();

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
        // Tentative de lecture de l'entrée
        if (!(std::cin >> choix)) {
            // Si la lecture échoue immédiatement (c'est ce qui manquait  avant)
            throw std::runtime_error("Erreur de lecture de l'entrée.\n\n");
        }

        // La fonction std::all_of vérifie si tous les caractères sont des chiffres.
        if (!std::all_of(choix.begin(), choix.end(), ::isdigit)) {
            // L'entrée n'est pas un nombre (ex: "p", "a1", "choix")
            throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, 2 ou 3), non une lettre ou un mot.\n\n");
        }

        // convertis un entier
        choix_to_use = stoi(choix);

        // Vérification de la plage de valeurs (Le menu principal a 3 options : 1, 2, 3)
        if (choix_to_use < 1 || choix_to_use > 3) {
            throw invalid_argument("Choix invalide. Veuillez sélectionner 1, 2 ou 3.\n\n");
        }

    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        std::cin.clear(); // Réinitialise l'état d'erreur (failbit) de cin
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'à la fin de la ligne
        continue;
    }

    switch (choix_to_use)
    {
    case 1:
        {
            cout << "Vous avez choisi de vous connecter en tant qu'administrateur." << endl;
            string username_input;
            cout << "Entrez votre nom d'utilisateur : ";
            cin >> username_input;
            string password_input;
            cout << "Entrez votre mot de passe : ";
            cin >> password_input;
            if (admin1.authentifier(username_input, password_input)){
                cout << "Authentification réussie !" << endl;
                cout << "================================================================\n\n" << endl;
                cout << "Vous êtes maintenant connecté en tant qu'administrateur." << endl;
                bool continuer_admin = true;
                while(continuer_admin){
                systeme.afficherAdminMenu();
                string admin_choix;
                int choix_to_use_admin = 0;
                try {
                    cout << "Quel est vôtre choix ?" << endl;
                    // Tentative de lecture de l'entrée
                    if (!(std::cin >> admin_choix)) {
                        // Si la lecture échoue immédiatement (c'est ce qui manquait  avant)
                        throw std::runtime_error("Erreur de lecture de l'entrée.\n\n");
                    }

                    // La fonction std::all_of vérifie si tous les caractères sont des chiffres.
                    if (!std::all_of(admin_choix.begin(), admin_choix.end(), ::isdigit)) {
                        // L'entrée n'est pas un nombre (ex: "p", "a1", "choix")
                        throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 7), non une lettre ou un mot.\n\n");
                    }

                    // fais la conversion
                    choix_to_use_admin = stoi(admin_choix);

                    // Vérification de la plage de valeurs (Le menu principal a 3 options : 1, 2, 3)
                    if (choix_to_use_admin < 1 || choix_to_use_admin > 7) {
                        throw invalid_argument("Choix invalide. Veuillez sélectionner un chiffre entre 1 et 7.\n\n");
                    }

                }
                catch(const std::exception& e)
                {
                    std::cerr << e.what() << '\n';
                    std::cin.clear(); // Réinitialise l'état d'erreur (failbit) de cin
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'à la fin de la ligne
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
                        cout << "Entrer l'id de l'utilisateur à supprimer :" << endl;
                        long user_id;
                        cin >> user_id;
                        if (admin1.supprimer_compte(user_id)){
                            cout << "Utilisateur supprimé avec succès." << endl;
                        }
                        else {
                            cout << "Échec de la suppression de l'utilisateur." << endl;
                        }
                    }
                    break;
                case 3:
                    {
                        cout << "Entrer l'id de l'utilisateur dont le rôle sera modifier :" << endl;
                        long user_id;
                        cin >> user_id;
                        cout << "Entrer le nouveau rôle :" << endl;
                        string new_role;
                        cin >> new_role;
                        if (admin1.modifier_role(user_id, new_role)){
                            cout << "Rôle modifié avec succès." << endl;
                        }
                        else {
                            cout << "Échec de la modification du rôle." << endl;
                        }
                    }
                    break;
                case 4:
                    {
                        cout << "Quel est l'ID du dossier médical à consulter ?" << endl;
                        string id;
                        cin >> id;
                        if (Database::getInstance().getDossierById(id).GetauthforAdminByMed() == true){
                            cout << "Vous avez l'autorisation pour consulter ce dossier." << endl;
                            systeme.afficherDossierMedical(id);
                        }else{
                            cout << Couleur::ROUGE << "Vous n'avez pas accès à ce dossier" << Couleur::RESET << endl;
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
                        cout << "\n\nDéconnexion réussie. Au revoir !\n\n" << endl;
                    }
                    break;



                default:
                    break;
                }

                }

            }
            else {
                cout << "Échec de l'authentification." << endl;
            }
            break;
        }
    case 2:
        {
            
            cout << "Vous avez choisi de vous connecter en tant que professionnel de santé." << endl;
            string username_input;
            cout << "Entrez votre nom d'utilisateur : ";
            cin >> username_input;
            string password_input;
            cout << "Entrez votre mot de passe : ";
            cin >> password_input;
            user h = Database::getInstance().getUserByUsername(username_input);
            cout << "DEBUG: ifpasswordischanged = " << h.Getifpasswordischanged() << endl;
            if(h.authentifier(username_input, password_input)){
                cout << "Authentification réussie !" << endl;
                cout << "================================================================\n\n" << endl;
                cout << "Vous êtes maintenant connecté en tant que professionnel de santé." << endl;
                if(!h.Getifpasswordischanged()){
                cout << "Vous devez maintenant changer votre password" << endl;
                int i = 0;
                while( i < 3){
                string old_pwd;
                cout << "Quel était l'ancien password ?" << endl;
                cin >> old_pwd;
                string new_pwd;
                cout << "Quel est le nouveau password ?" << endl;
                cin >> new_pwd;
                if(h.modifier_password(old_pwd, new_pwd)){
                    cout << "Le mot de passse a été bien changé" << endl;
                    h.Setifpasswordischanged(true);
                    Database::getInstance().modifierUserfirstconnection(h);
                    break;
                }else{
                    cout << "Le mot de passe n'a pas été bien changé, reprenez, il vous reste " << 3 - i + 1 << " tentatives." << endl;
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
                            cout << "Quel est vôtre choix ?" << endl;
                            if (!(std::cin >> infirmier_choix)) {
                                throw std::runtime_error("Erreur de lecture de l'entrée.\n\n");
                            }
                            if (!std::all_of(infirmier_choix.begin(), infirmier_choix.end(), ::isdigit)) {
                                throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 5), non une lettre ou un mot.\n\n");
                            }
                            choix_to_use_infirmier = stoi(infirmier_choix);
                            if (choix_to_use_infirmier < 1 || choix_to_use_infirmier > 5) {
                                throw invalid_argument("Choix invalide. Veuillez sélectionner un chiffre entre 1 et 5.\n\n");
                            }
                        }
                        catch(const std::exception& e)
                        {
                            std::cerr << e.what() << '\n';
                            std::cin.clear(); // Réinitialise l'état d'erreur (failbit) de cin
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'à la fin de la ligne
                            continue;
                        }
                        switch (choix_to_use_infirmier)
                        {
                        case 1:
                            {
                                cout << "Quel est l'ID du médecin dont le planning veut être consulté ? " << endl;
                                string id;
                                cin >> id;
                                Planning planning = Database::getInstance().chargerPlanningComplet(id);
                                planning.afficherPlanning();
                                break;

                            }

                        case 2:
                            {

                                cout << "Quel est l'ID du médecin qui effectuera la consultation ? " << endl;
                                string id;
                                cin >> id;
                                Planning planning = Database::getInstance().chargerPlanningComplet(id);
    
                               // Vérifier que le planning existe
                                if (planning.getIdPlanning().empty()) {
                                    cout << Couleur::ROUGE << "Aucun planning trouvé pour ce médecin" << Couleur::RESET << endl;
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
                                    cout << Couleur::ROUGE << "Dossier médical inexistant" << Couleur::RESET << endl;
                                    break;
                                }
                                bool success = Database::getInstance().reserverCreneau(
                                    planning.getIdPlanning(), 
                                    veryjour, 
                                    veryhoraire, 
                                    iddos, 
                                    "Consultation générale"
                                );
                                if (success) {
                                    cout << Couleur::VERT << "Consultation programmée avec succès!" << Couleur::RESET << endl;
                                    cout << "Jour: " << veryjour << " | Horaire: " << veryhoraire << endl;
                                    Planning planningMisAJour = Database::getInstance().chargerPlanningComplet(id);
                                } else {
                                    cout << Couleur::ROUGE << "Échec de la réservation (créneau déjà occupé ?)" << Couleur::RESET << endl;
                                }
                                break;
                            }

                        case 3:
                            {
                                Dossiermedical dosm;
                                Database::getInstance().saveDossier(dosm);
                                systeme.saisir_patient(dosm.GetIddossiermedicale());
                                cout << Couleur::VERT << "Dossier N°" << dosm.GetIddossiermedicale() << "  crée avec succès."  << Couleur::RESET << endl;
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
                            cout << "Vous venez de vous déconnecter" << endl;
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
                            cout << "Quel est vôtre choix ?" << endl;
                            if (!(std::cin >> medecin_choix)) {
                                throw std::runtime_error("Erreur de lecture de l'entrée.\n\n");
                            }
                            if (!std::all_of(medecin_choix.begin(), medecin_choix.end(), ::isdigit)) {
                                throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 6), non une lettre ou un mot.\n\n");
                            }
                            choix_to_use_medecin = stoi(medecin_choix);
                            if (choix_to_use_medecin < 1 || choix_to_use_medecin > 7) {
                                throw invalid_argument("Choix invalide. Veuillez sélectionner un chiffre entre 1 et 6.\n\n");
                            }
                        }
                        catch(const std::exception& e)
                        {
                            std::cerr << e.what() << '\n';
                            std::cin.clear(); // Réinitialise l'état d'erreur (failbit) de cin
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'à la fin de la ligne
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
                                    cout << "Quel est vôtre choix ?" << endl;
                                    if (!(std::cin >> ajout_choix)) {
                                        throw std::runtime_error("Erreur de lecture de l'entrée.\n\n");
                                    }
                                    if (!std::all_of(ajout_choix.begin(), ajout_choix.end(), ::isdigit)) {
                                        throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 5), non une lettre ou un mot.\n\n");
                                    }
                                    choix_to_use_ajout = stoi(ajout_choix);
                                    if (choix_to_use_ajout < 1 || choix_to_use_ajout > 5) {
                                        throw invalid_argument("Choix invalide. Veuillez sélectionner un chiffre entre 1 et 5.\n\n");
                                    }

                                }
                                catch(const std::exception& e)
                                {
                                    std::cerr << e.what() << '\n';
                                    std::cin.clear(); // Réinitialise l'état d'erreur (failbit) de cin
                                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'à la fin de la ligne
                                    continue;
                                }
                                switch (choix_to_use_ajout)
                                {
                                case 1:
                                    {
                                        cout << "Quel est l'id du dossier médical concerné ?" << endl ;
                                        string iddos;
                                        cin >> iddos;
                                        cout << "Quel est le type d'antécédent ?" << endl ;
                                        string type;
                                        cin >> type;
                                        cout << "Donnez toute la description de l'antécédent (ne toucher la touche entrée que si vous avez totalement fini de mettre toute la description)" << endl ;
                                        string description;
                                        getline(std::cin >> std::ws, description);
                                        string idpro = h.Getid();
                                        Antecedent ant(type, description, idpro, iddos);
                                        Database::getInstance().saveAntecedent(ant);
                                        break;
                                    }
                                case 2:
                                    {
                                        cout << "Quel est l'id du dossier médical concerné ?" << endl ;
                                        string iddos;
                                        cin >> iddos;
                                        cout << "La date où la consutation a commencé sous forme 25-12-02 : " << endl;
                                        string date;
                                        cin >> date;
                                        cout << "L'heure où la consutation a commencé sous forme 15:24:00 : " << endl;
                                        string heure;
                                        cin >> heure;
                                        cout << "Quel est le motif de la consultation ?" << endl;
                                        string motif;
                                        cin >> motif;
                                        cout << "Observations faites " << endl;
                                        string observation;
                                        cin >> observation;
                                        cout << "Diagnostic :" << endl;
                                        string diagnostic;
                                        cin >> diagnostic;
                                        string idpro = h.Getid();
                                        Consultation cons(idpro, date, heure, motif, observation, diagnostic, iddos, StatutConsultation::Validee);
                                        Database::getInstance().saveConsultation(cons);
                                        break;
                                    }
                                case 3:
                                    {
                                        cout << "Quel est l'id du dossier médical concerné ?" << endl ;
                                        string iddos;
                                        cin >> iddos;
                                        cout << "Type de l'examen : " << endl;
                                        string type;
                                        cin >> type;
                                        cout << "Résultat de l'examen : " << endl;
                                        string resultat;
                                        cin >> resultat;
                                        string idpro = h.Getid();
                                        Examenmedical exam(type, resultat, idpro, iddos);
                                        Database::getInstance().saveExamenmedical(exam);
                                        break;


                                        break;
                                    }
                                case 4:
                                    {
                                        cout << "Quel est l'id du dossier médical concerné ?" << endl ;
                                        string iddos;
                                        cin >> iddos;
                                        cout << "De quel médicament s'agit il ? : " << endl;
                                        string meds;
                                        cin >> meds;
                                        cout << "Quelle est la posologie : " << endl;
                                        string poso;
                                        cin >> poso;
                                        cout << "Donnez la date de début sous forme (2025-11-25) : " << endl;
                                        string datedebut;
                                        cin >> datedebut;
                                        cout << "Donnez la date de fin sous forme (2025-11-25) : " << endl;
                                        string datefin;
                                        cin >> datefin;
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
                                    cout << "Quel est vôtre choix ?" << endl;
                                    if (!(std::cin >> suppression_choix)) {
                                        throw std::runtime_error("Erreur de lecture de l'entrée.\n\n");
                                    }
                                    if (!std::all_of(suppression_choix.begin(), suppression_choix.end(), ::isdigit)) {
                                        throw std::invalid_argument("Erreur: Veuillez entrer un chiffre (1, ... , 5), non une lettre ou un mot.\n\n");
                                    }
                                    choix_to_use_suppression = stoi(suppression_choix);
                                    if (choix_to_use_suppression < 1 || choix_to_use_suppression > 5) {
                                        throw invalid_argument("Choix invalide. Veuillez sélectionner un chiffre entre 1 et 5.\n\n");
                                    }

                                }
                                catch(const std::exception& e)
                                {
                                    std::cerr << e.what() << '\n';
                                    std::cin.clear(); // Réinitialise l'état d'erreur (failbit) de cin
                                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le buffer jusqu'à la fin de la ligne
                                    continue;
                                }
                                switch (choix_to_use_suppression)
                                {
                                case 1:
                                    {
                                        cout << "Quel est l'id de l'antécédent à supprimer ?" << endl ;
                                        string idant;
                                        cin >> idant;
                                        Antecedent ant = Database::getInstance().getAntecedentById(idant);
                                        Database::getInstance().deleteAntecedent(ant);
                                        break;
                                    }
                                case 2:
                                    {
                                        cout << "Quel est l'id de la consultation à supprimer ?" << endl ;
                                        string idcons;
                                        cin >> idcons;
                                        Consultation cons = Database::getInstance().getConsultationById(idcons);
                                        Database::getInstance().deleteConsultation(cons);
                                        break;
                                    }
                                case 3:
                                    {
                                        cout << "Quel est l'id de l'examen médical à supprimer ?" << endl ;
                                        string idexm;
                                        cin >> idexm;
                                        Examenmedical exm = Database::getInstance().getExamenById(idexm);
                                        Database::getInstance().deleteExamenmedical(exm);
                                        break;
                                    }
                                case 4:
                                    {
                                        cout << "Quel est l'id de la prescription à supprimer ?" << endl ;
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
                                stats.importerCSV("data.csv");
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
                                cout << "Quel est l'id du dossier médical à supprimer ? " << endl;
                                string iddos;
                                cin >> iddos;
                                Dossiermedical dos = Database::getInstance().getDossierById(iddos);
                                Database::getInstance().deleteDossier(dos);
                                break;
                            }
                        case 7:
                            {
                                continuer_medecin = false;
                                cout << "Vous venez de vous déconnecter. Bye." << endl;
                            }

                        default:
                            break;
                        }
                    }

                }
                }


            }else{
                cout << "Échec de l'authentification." << endl;

            }
            break;
        }
    case 3:
        {
            continuer_main = false;
            cout << "Bye. À la prochaine. Les données du sytème ont été sauvegardées " << endl;
        }
    default:
        break;
    }
}





    return 0;
}
