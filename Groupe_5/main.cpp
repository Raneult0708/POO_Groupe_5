#include <iostream>
#include <limits>
#include <algorithm> // Nécessaire pour std::all_of
#include "./include/user.h"
#include "./include/admin.h"
#include "./include/Database.h"
#include "./include/Statistiques.h"
#include "./include/Systeme.h"
using namespace std;

int main()
{


bool continuer_main = true;
while (continuer_main)
{
    //Database::getInstance().saveUser(admin1);
    admin admin1("Pierre", "Dossou", "admin", "admin@bj.com", "0140050505");
    Systeme systeme;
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
                        cout << "Fonctionnalité à implémenter : Voir un dossier médical." << endl;
                    }
                    break;
                case 5:
                    {
                        Statistiques stats;
                        stats.importerCSV("data.csv");
                        cout << stats.afficher() << "\n" << endl ;
                    }
                    break;
                case 6:
                    {
                        cout << "Fonctionnalité à implémenter : Exporter les statistiques au format CSV." << endl;
                    }
                    break;
                case 7:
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
            Healthcareprof h;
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

                    break;
                }else{
                    cout << "Le mot de passe n'a pas été bien changé, reprenez, il vous reste " << 3 - i << " tentatives." << endl;
                }
                i++;
                }
                }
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
                            /* code */
                            break;

                        case 2:
                            /* code */
                            break;

                        case 3:
                            /* code */
                            break;

                        case 4:
                        {

                            Statistiques stats;
                            stats.importerCSV("data.csv");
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
                            if (choix_to_use_medecin < 1 || choix_to_use_medecin > 6) {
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
                            /* code */
                            break;

                        case 2:
                            /* code */
                            break;

                        case 3:
                            {
                                Statistiques stats;
                                stats.importerCSV("data.csv");
                                cout << stats.afficher() << "\n" << endl;
                            }
                            /* code */
                            break;

                        case 4:


                            break;
                        case 5:
                            break;

                        case 6:
                            {
                                continuer_medecin = false;
                                cout << "Vous venez de vous déconnecter. Bye." << endl;
                            }

                        default:
                            break;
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


