#ifndef USER_H
#define USER_H

#include <iostream>
using namespace std;

class user
{
    public:
        // CONSTRUCTOR
        user();
        user(string username, string password);
        user(string nom, string prenom, string role="admin", string email="", string telephone="");
        user(const user& other);

         // DESTRUCTOR
        ~user();


        // Getters and Setters
        string Getid() const;
        void Setid(string val);
        string Getnom() const;
        void Setnom(string val) ;
        string Getprenom() const;
        void Setprenom(string val) ;
        string Getrole() const;
        void Setrole(string val) ;
        string Getusername() const;
        void Setusername(string val) ;
        string Getpasswordhash() const;
        void Setpasswordhash(string val) ;
        string Getpassword() const;
        void Setpassword(string val) ;
        string Getemail() const;
        void Setemail(string val) ;
        string Gettelephone() const;
        void Settelephone(string val) ;
        string Getdate_creation_compte() const;
        void Setdate_creation_compte(const std::string& date_creation_compte_par);
        string Getdernier_login() const;
        void Setdernier_login(const std::string& dernier_login_par) ;
        bool Getifpasswordischanged() const;
        void Setifpasswordischanged(const bool ifp);

        //Others methods

        bool authentifier(string username, string password);
        bool modifier_password(string oldPwd, string newPwd);


        static int compteurUtilisateurs;
        static int compteurUtilisateursMedecin;
        static int compteurUtilisateursInfirmier;
    protected:

    private:
        string id;
        string role;
        string nom;
        string prenom;
        string username;
        string passwordhash;
        string password;
        string email;
        string telephone;
        string date_creation_compte;
        string dernier_login;
        bool ifpasswordischanged;
        bool verifier_permission(string permission);
        void creer_username(string nom, string prenom);
        void creer_passwordhash(string password);
        string generer_password();
        string generer_id();
};

#endif // USER_H
