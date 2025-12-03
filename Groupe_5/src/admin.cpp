#include "../include/admin.h"
#include "../include/Database.h"

using namespace std;

admin::admin()
{

}

admin::admin(string nom, string prenom, string role, string email, string telephone) : user(nom, prenom, role, email, telephone)
{

}

admin::~admin()
{
    //dtor
}

admin::admin(const admin& other):user(other)
{

}

//others methods
user admin::creer_compte(){
    cout << "==========*** Vous devez entrer les infos usuelles du professionnel à qui appartindra le compte ***==========" << endl;
    cout << "Quel est le nom ? :" << endl;
    string nom;
    cin >> nom;
    cout << "Quel est le prénom ? :" << endl;
    string prenom;
    cin >> prenom;
    string role;
    int valid_role;
    cout << "Quel est le rôle ? : (0 pour médecin et 1 pour infirmier)" << endl;
    cin >> valid_role;
    if (valid_role == 0){
        role = "medecin";
        cout << "Quel est l'email ? :" << endl;
        string email;
        cin >> email;
        cout << "Quel est le numero de telephone ? :" << endl;
        string telephone;
        cin >> telephone;
        user utilisateur(nom, prenom, role, email, telephone);
        cout << "==========*** Utilisateur créé avec succès ! Il s'agit d'un " + utilisateur.Getrole() + " ***==========" << endl;
        cout << "Nom d'utilisateur : " << utilisateur.Getusername() << endl;
        cout << "Mot de passe généré : " << utilisateur.Getpassword() << endl;
        cout << "Id du user : " << utilisateur.Getid() << endl;
        cout << "Date de création du compte : " << utilisateur.Getdate_creation_compte() << endl;
        Database::getInstance().saveUser(utilisateur);
        return utilisateur;
    }else if (valid_role == 1){
        role = "infirmier";
        cout << "Quel est l'email ? :" << endl;
        string email;
        cin >> email;
        cout << "Quel est le numero de telephone ? :" << endl;
        string telephone;
        cin >> telephone;
        user utilisateur(nom, prenom, role, email, telephone);
        cout << "==========*** Utilisateur créé avec succès ! Il s'agit d'un " + utilisateur.Getrole() + " ***==========" << endl;
        cout << "Nom d'utilisateur : " << utilisateur.Getusername() << endl;
        cout << "Mot de passe généré : " << utilisateur.Getpassword() << endl;
        cout << "Id du user : " << utilisateur.Getid() << endl;
        cout << "Date de création du compte : " << utilisateur.Getdate_creation_compte() << endl;
        Database::getInstance().saveUser(utilisateur);
        return utilisateur;
    }else {
        cout << "Rôle invalide. Compte non créé." << endl;
        return user();
    }

};
bool admin::supprimer_compte(long user_id){
    string id = to_string(user_id);
    Database& db = Database::getInstance();
    user u = db.getUserById(id);
    if (u.Getid() == ""){
        return false;
    }else{

        db.deleteUser(u);
        if(db.getUserById(id).Getid() == ""){
            return true;
        }
        else {
            return false;
        }
    }
    //bdd
};
bool admin::modifier_role(long user_id, string new_role){
    string id = to_string(user_id);
    Database& db = Database::getInstance();
    user u = db.getUserById(id);
    if (u.Getrole() == ""){
        return false;
    }else{

        string old_role = u.Getrole();
        u.Setrole(new_role);
        db.modifierUserrole(u);
        if(db.getUserById(id).Getrole() != old_role){
            if(db.getUserById(id).Getrole() == "medecin"){
                Planning nouveauPlanning(db.getUserById(id).Getid());
                Database::getInstance().creerPlanningComplet(nouveauPlanning);
            }
            return true;
        }
        else {
            return false;
        }
    }
    //bdd
};
