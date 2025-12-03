#include "../include/user.h"
#include <algorithm> // Nécessaire pour std::transform et pour ::shuffle
#include <cctype>   // Nécessaire pour ::toupper
#include <iostream>
#include <string>
#include <thread>
#include <random>
#include <ctime>
#include "../include/Database.h"
#include "../include/sha256.h"
#include "../include/Planning.h"


using namespace std;

int user::compteurUtilisateurs = Database::getInstance().getUserCount();
int user::compteurUtilisateursMedecin = Database::getInstance().getUserMedecinCount();
int user::compteurUtilisateursInfirmier = Database::getInstance().getUserInfirmierCount();

// CONSTRUCTOR
user::user(){

}
user::user(string username, string password){
    authentifier(username, password);
}
user::user(string nom, string prenom, string role, string email, string telephone){
    user::compteurUtilisateurs++;
    this->id = generer_id();
    this->nom = nom;
    this->prenom = prenom;
    this->password = generer_password();
    this->passwordhash = sha256(this->password);
    this->role = role;
    this->email = email;
    this->telephone = telephone;
    Setdate_creation_compte("eer");
    Setdernier_login("ert");
    creer_username(nom, prenom);
    //creer_passwordhash(this->password);
    if(this->role == "medecin"){
        Planning nouveauPlanning(this->id);
        Database::getInstance().creerPlanningComplet(nouveauPlanning);
    }
};
user::user(const user& other){
    this->id = other.id;
    this->nom = other.nom;
    this->prenom = other.prenom;
    this->username = other.username;
    this->passwordhash = other.passwordhash;
    this->password = other.password;
    this->email = other.email;
    this->telephone = other.telephone;
    this->date_creation_compte = other.date_creation_compte;
    this->dernier_login = other.dernier_login;
};
 // DESTRUCTOR
user::~user(){

};


// Getters and Setters
string user::Getid() const{ return id; }
void user::Setid(string val) { id = val; }
string user::Getnom() const{ return nom; }
void user::Setnom(string val) { nom = val; }
string user::Getprenom() const{ return prenom; }
void user::Setprenom(string val) { prenom = val; }
string user::Getusername() const{ return username; }
void user::Setusername(string val) { username = val; }
string user::Getpasswordhash() const{ return passwordhash; }
void user::Setpasswordhash(string val) { passwordhash = val; }
string user::Getpassword() const{ return password; }
void user::Setpassword(string val) { password = val; }
string user::Getrole() const{ return role; }
void user::Setrole(string val) { role = val; }
string user::Getemail() const{ return email; }
void user::Setemail(string val) { email = val; }
string user::Gettelephone() const{ return telephone; }
void user::Settelephone(string val) { telephone = val; }
string user::Getdate_creation_compte() const{ return date_creation_compte; }
void user::Setdate_creation_compte(const std::string& date_creation_compte_par) {
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    date_creation_compte = std::to_string(tm.tm_year + 1900) + "-" +
                    (tm.tm_mon + 1 < 10 ? "0" : "") + std::to_string(tm.tm_mon + 1) + "-" +
                    (tm.tm_mday < 10 ? "0" : "") + std::to_string(tm.tm_mday) + " " +
                    (tm.tm_hour < 10 ? "0" : "") + std::to_string(tm.tm_hour) + ":" +
                    (tm.tm_min < 10 ? "0" : "") + std::to_string(tm.tm_min) + ":" +
                    (tm.tm_sec < 10 ? "0" : "") + std::to_string(tm.tm_sec); ;
}
string user::Getdernier_login() const{ return dernier_login; }
void user::Setdernier_login(const std::string& dernier_login_par) {
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);


    dernier_login = std::to_string(tm.tm_year + 1900) + "-" +
                    (tm.tm_mon + 1 < 10 ? "0" : "") + std::to_string(tm.tm_mon + 1) + "-" +
                    (tm.tm_mday < 10 ? "0" : "") + std::to_string(tm.tm_mday) + " " +
                    (tm.tm_hour < 10 ? "0" : "") + std::to_string(tm.tm_hour) + ":" +
                    (tm.tm_min < 10 ? "0" : "") + std::to_string(tm.tm_min) + ":" +
                    (tm.tm_sec < 10 ? "0" : "") + std::to_string(tm.tm_sec);
}
bool user::Getifpasswordischanged() const{
    return ifpasswordischanged;
}
void user::Setifpasswordischanged(const bool ifp){
    ifpasswordischanged = ifp;
}

//Others methods
void user::creer_username(string nom, string prenom){
    // il faut que le nom dépasse 2 caractères
    string part1_of_username;
    try {
        part1_of_username = nom.substr(0,2);

    }
    catch (const std::out_of_range& e) {
        cerr << "Le nom est trop court veuiller en entrer un autre" << endl;
    }
    std::transform(part1_of_username.begin(), part1_of_username.end(), part1_of_username.begin(), ::toupper);
    std::transform(prenom.begin(), prenom.end(), prenom.begin(), ::tolower);
    string username = part1_of_username + "." + prenom + to_string(time(NULL)).substr(5, 4);
    Setusername(username);
};
/*
void user::creer_passwordhash(string password){
    std::hash<std::string> hasher;
    size_t hash = hasher(password);
    Setpasswordhash(std::to_string(hash));
};*/
bool user::authentifier(string username, string password){
    user u = Database::getInstance().getUserByUsername(username);
    /*
    std::hash<std::string> hasher;
    size_t hash = hasher(password);
    string password_hashed = std::to_string(hash);*/
    string password_hashed = sha256(password);
    if (u.Getusername() == username && u.Getpasswordhash() == password_hashed){
        this->id = u.Getid();
        this->nom = u.Getnom();
        this->prenom = u.Getprenom();
        this->username = u.Getusername();
        this->passwordhash = u.Getpasswordhash();
        this->password = u.Getpassword();
        this->email = u.Getemail();
        this->telephone = u.Gettelephone();
        return true;

    }
    else {
        return false;
    }
};
bool user::modifier_password(string oldPwd, string newPwd){
    if (authentifier(Getusername(), oldPwd)){
        Setpassword(newPwd);
        //creer_passwordhash(newPwd);
        this->passwordhash = sha256(newPwd);
        Database& db = Database::getInstance();
        user u = db.getUserById(this->id);
        u.Setpasswordhash(this->passwordhash);
        db.modifierUserpassword(u);
        ifpasswordischanged = true;
        return true;
    }
    else {
        return false;
    }
};
bool user::verifier_permission(string permission){
    if (Getrole() == permission){
        return true;
    }
    else {
        return false;
    }
};
string user::generer_password(){
    const std::string alphabet_minuscules = "abcdefghijklmnopqrstuvwxyz";
    const std::string alphabet_majuscules = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string chiffres = "0123456789";
    const std::string caracteres_speciaux = "!@#$%^&*()_+";
    std::string caracteres_possibles = alphabet_minuscules + alphabet_majuscules + chiffres + caracteres_speciaux;
    std::string password;
    std::mt19937 generator(static_cast<unsigned int>(std::time(nullptr)));
    std::shuffle(caracteres_possibles.begin(), caracteres_possibles.end(), generator);
    std::uniform_int_distribution<> distribution(0, caracteres_possibles.size() - 1);
    for (int i = 0; i < 6; ++i) {
        password += caracteres_possibles[distribution(generator)];
    }
    return password;

};
string user::generer_id(){

    const string id_base = "174859665";
    int id_pre = user::compteurUtilisateurs - 1;
    if (id_pre < 10){
        return id_base + "00" + to_string(id_pre);
    }else if (id_pre < 100 &&  id_pre >= 10){
        return id_base + "0" + to_string(id_pre);
    }else {
        return id_base + to_string(id_pre);
    }
};
