#include "../include/Database.h"
#include "../include/user.h"
#include <iostream>
#include "../include/sha256.h"
#include "../include/creneau.h"
#include <ctime>
#include "../include/Couleur.h"
#include <cstring>

Database::Database(const std::string& dbFile) {
    if (sqlite3_open(dbFile.c_str(), &db)) {
        std::cerr << "Erreur ouverture DB" << std::endl;
    } else {
        sqlite3_busy_timeout(db, 3000);
        sqlite3_exec(db, "PRAGMA journal_mode=WAL;", nullptr, nullptr, nullptr);

        createTableUser();
        createTableAntecedent();
        createTableConsultation();
        createTableDossierMedical();
        createTableExamenMedical();
        createTablePatient();
        createTablePrescription();
        createTableCreneaux();
        createTablePlanning();
        createAdmin();
    }
}


Database::~Database() {
    sqlite3_close(db);
}

Database& Database::getInstance() {
    static Database instance("system.db");
    return instance;
}

//toutes les requêtes vers la bdd concernant les users
//====================================================
void Database::createTableUser() {
    const char* sql =
    "CREATE TABLE IF NOT EXISTS users ("
    " id TEXT PRIMARY KEY ,"
    " username TEXT UNIQUE,"
    " passwordhash TEXT,"
    " nom TEXT,"
    " prenom TEXT,"
    " role TEXT,"
    " email TEXT,"
    " telephone TEXT,"
    " date_creation_compte TEXT,"
    " dernier_login TEXT,"
    " ifpasswordischanged TEXT"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr<< "Erreur lors de la création de la table users" << errMsg << std::endl;
        sqlite3_free(errMsg);
    }
}


void Database::saveUser(const user& u) {
    sqlite3_stmt* stmt;
    const char* sql =
    "INSERT INTO users "
    "(id, username, passwordhash, nom, prenom, role, email, telephone, date_creation_compte, dernier_login, ifpasswordischanged) "
    "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, u.Getid().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, u.Getusername().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, u.Getpasswordhash().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, u.Getnom().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, u.Getprenom().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, u.Getrole().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, u.Getemail().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 8, u.Gettelephone().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 9, u.Getdate_creation_compte().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 10, u.Getdernier_login().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 11, 0);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);
}

void Database::deleteUser(const user& u) {
    sqlite3_stmt* stmt;
    const char* sql =
    "DELETE FROM users WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, u.Getid().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}
user Database::getUserByUsername(const std::string& username) {
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT id, username, passwordhash, nom, prenom, role, email, telephone, date_creation_compte, dernier_login, ifpasswordischanged "
    "FROM users WHERE username = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

    user u;

    if(sqlite3_step(stmt) == SQLITE_ROW) {
        u.Setid(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        u.Setusername(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        u.Setpasswordhash(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        u.Setnom(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        u.Setprenom(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
        u.Setrole(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        u.Setemail(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
        u.Settelephone(reinterpret_cast<const char*>(sqlite3_column_text(stmt,7)));
        u.Setdate_creation_compte(reinterpret_cast<const char*>(sqlite3_column_text(stmt,8)));
        u.Setdernier_login(reinterpret_cast<const char*>(sqlite3_column_text(stmt,9)));
        u.Setifpasswordischanged(sqlite3_column_int(stmt, 10));
    }



    sqlite3_finalize(stmt);
    return u;
}

user Database::getUserById(const std::string& id) {
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT id, username, passwordhash, nom, prenom, role, email, telephone, date_creation_compte, dernier_login, ifpasswordischanged "
    "FROM users WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    user u;

    if(sqlite3_step(stmt) == SQLITE_ROW) {
        u.Setid(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        u.Setusername(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        u.Setpasswordhash(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        u.Setnom(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        u.Setprenom(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
        u.Setrole(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        u.Setemail(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
        u.Settelephone(reinterpret_cast<const char*>(sqlite3_column_text(stmt,7)));
        u.Setdate_creation_compte(reinterpret_cast<const char*>(sqlite3_column_text(stmt,8)));
        u.Setdernier_login(reinterpret_cast<const char*>(sqlite3_column_text(stmt,9)));
        u.Setifpasswordischanged(sqlite3_column_int(stmt, 10));
    }

    sqlite3_finalize(stmt);
    return u;
}

user Database::modifierUserrole(const user& u) {
    sqlite3_stmt* stmt;
    const char* sql =
    "UPDATE users SET role = ? WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, u.Getrole().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, u.Getid().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return getUserById(u.Getid());
}
void Database::modifierUserfirstconnection(const user& u) {
    sqlite3_stmt* stmt;
    const char* sql =
    "UPDATE users SET ifpasswordischanged = ? WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, u.Getifpasswordischanged());
    sqlite3_bind_text(stmt, 2, u.Getid().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

user Database::modifierUserpassword(const user& u) {
    sqlite3_stmt* stmt;
    const char* sql =
    "UPDATE users SET passwordhash = ? WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, u.Getpasswordhash().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, u.Getid().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return getUserById(u.Getid());
}


int Database::getUserCount() {
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT COUNT(*) FROM users;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return count;
}


int Database::getUserMedecinCount() {
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT COUNT(*) FROM users"
    "WHERE role = 'medecin';";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return count;
}

int Database::getUserInfirmierCount() {
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT COUNT(*) FROM users"
    "WHERE role = 'infirmier';";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return count;
}


//toutes les requêtes vers la bdd concernant les dossiers médicaux
//================================================================
void Database::createTableDossierMedical(){
    const char* sql =
    "CREATE TABLE IF NOT EXISTS dossiersmedicals ("
    " id TEXT PRIMARY KEY ,"
    " statut TEXT,"
    " authforAdminByMed TEXT,"
    " date_creation TEXT,"
    " derniere_modif TEXT"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table dossiersmedicals" << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}

Dossiermedical Database::getDossierById(const string& id){
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT id, statut, authforAdminByMed, date_creation, derniere_modif "
    "FROM dossiersmedicals WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    Dossiermedical d;

    if(sqlite3_step(stmt) == SQLITE_ROW) {
        d.SetIddossiermedicale(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        d.SetStatut(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        d.SetauthforAdminByMed(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        d.SetDateCreation(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        d.SetDateDerniereModif(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
    }

    sqlite3_finalize(stmt);
    return d;

}
int Database::getDossierCount(){
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT COUNT(*) FROM dossiersmedicals;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return count;

}
void Database::saveDossier(const Dossiermedical& d){
    sqlite3_stmt* stmt;
    const char* sql =
    "INSERT INTO dossiersmedicals "
    "(id, statut, authforAdminByMed, date_creation, derniere_modif) "
    "VALUES (?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, d.GetIddossiermedicale().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, d.GetStatut());
    sqlite3_bind_int(stmt, 3, d.GetauthforAdminByMed());
    sqlite3_bind_text(stmt, 4, d.GetDateCreation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, d.GetDateDerniereModif().c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);

}
void Database::deleteDossier(const Dossiermedical& d){
    sqlite3_stmt* stmt;
    const char* sql =
    "DELETE FROM dossiersmedicals WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, d.GetIddossiermedicale().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

}


//toutes les requêtes vers la bdd concernant les patients
//=======================================================
void Database::createTablePatient(){
    const char* sql =
    "CREATE TABLE IF NOT EXISTS patients ("
    " id TEXT PRIMARY KEY,"
    " iddossiermedical TEXT,"
    " nom TEXT,"
    " prenom TEXT,"
    " age INTEGER,"
    " taille REAL,"
    " poids REAL,"
    " residence TEXT,"
    " profession TEXT,"
    " telephone TEXT,"
    " courriel TEXT,"
    " situationMatrimoniale TEXT,"
    " FOREIGN KEY (iddossiermedical) REFERENCES dossiersmedicals(id) ON DELETE CASCADE"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table patients: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}
Patient Database::getPatientByIdDossier(const string& id){
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT id, iddossiermedical, nom, prenom, age, taille, poids, residence, profession, telephone, courriel, situationMatrimoniale "
    "FROM patients WHERE iddossiermedical = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    Patient pat;

    if(sqlite3_step(stmt) == SQLITE_ROW) {
        pat.SetIdpatient(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        pat.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        pat.Setnom(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        pat.Setprenom(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        pat.Setage(sqlite3_column_int(stmt,4));
        pat.Settaille(sqlite3_column_double(stmt,5));
        pat.Setpoids(sqlite3_column_double(stmt,6));
        pat.Setresidence(reinterpret_cast<const char*>(sqlite3_column_text(stmt,7)));
        pat.Setprofession(reinterpret_cast<const char*>(sqlite3_column_text(stmt,8)));
        pat.Settelephone(reinterpret_cast<const char*>(sqlite3_column_text(stmt,9)));
        pat.Setcourriel(reinterpret_cast<const char*>(sqlite3_column_text(stmt,10)));
        pat.SetsituationMatrimoniale(reinterpret_cast<const char*>(sqlite3_column_text(stmt,11)));
    }

    sqlite3_finalize(stmt);
    return pat;


}
int Database::getPatientCount(){
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT COUNT(*) FROM patients;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return count;

}
void Database::savePatient(const Patient& pat){
    sqlite3_stmt* stmt;
    const char* sql =
        "INSERT INTO patients "
        "(id, iddossiermedical, nom, prenom, age, taille, poids, residence, profession, telephone, courriel, situationMatrimoniale) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, pat.GetIdpatient().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, pat.getIdDossierMedical().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, pat.Getnom().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, pat.Getprenom().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, pat.Getage());
    sqlite3_bind_double(stmt, 6, pat.Gettaille());
    sqlite3_bind_double(stmt, 7, pat.Getpoids());
    sqlite3_bind_text(stmt, 8, pat.Getresidence().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 9, pat.Getprofession().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 10, pat.Gettelephone().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 11, pat.Getcourriel().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 12, pat.GetsituationMatrimoniale().c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);

}
void Database::deletePatient(const Patient& pat){
    sqlite3_stmt* stmt;
    const char* sql =
        "DELETE FROM patients WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, pat.GetIdpatient().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

}


//toutes les requêtes vers la bdd concernant les antécédents
//==========================================================
void Database::createTableAntecedent(){
    const char* sql =
    "CREATE TABLE IF NOT EXISTS antecedents ("
    "id TEXT PRIMARY KEY,"
    "iddossiermedical TEXT,"
    "type TEXT,"
    "description TEXT,"
    "date TEXT,"
    "ajoutePar TEXT,"
    " FOREIGN KEY (iddossiermedical) REFERENCES dossiersmedicals(id) ON DELETE CASCADE"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table antecedent: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}
Antecedent Database::getAntecedentById(const string& id) {
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, type, description, date, ajoutePar, iddossiermedical "
        "FROM antecedents WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    Antecedent ant;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        ant.setIdAntecedent(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        ant.setType(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        ant.setDescription(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        ant.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        ant.setAjoutePar(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        ant.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));


    }

    sqlite3_finalize(stmt);
    return ant;
}
vector<Antecedent> Database::getAllAntecedentsByIdDossier(const string& idDossier) {
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, type, description, date, ajoutePar, iddossiermedical "
        "FROM antecedents WHERE iddossiermedical = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, idDossier.c_str(), -1, SQLITE_TRANSIENT);

    vector<Antecedent> list;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Antecedent ant;
        ant.setIdAntecedent(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        ant.setType(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        ant.setDescription(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        ant.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        ant.setAjoutePar(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        ant.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
        list.push_back(ant);
    }

    sqlite3_finalize(stmt);
    return list;
}
int Database::getAntecedentCount(){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM antecedents;", -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW)
        count = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return count;

}
void Database::saveAntecedent(const Antecedent& a){
    sqlite3_stmt* stmt;
    const char* sql =
        "INSERT INTO antecedents "
        "(id, iddossiermedical, type, description, date, ajoutePar) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, a.getIdAntecedent().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, a.getIdDossierMedical().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, a.getType().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, a.getDescription().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, a.getDate().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, a.getAjoutePar().c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);

}
void Database::deleteAntecedent(const Antecedent& a){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,
        "DELETE FROM antecedents WHERE id = ?;",
        -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, a.getIdAntecedent().c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

}


//toutes les requêtes vers la bdd concernant les prescriptions
//============================================================
void Database::createTablePrescription(){
    const char* sql =
    "CREATE TABLE IF NOT EXISTS prescriptions ("
    " id TEXT PRIMARY KEY,"
    " iddossiermedical TEXT,"
    " medicament TEXT,"
    " posologie TEXT,"
    " dateDebut TEXT,"
    " dateFin TEXT,"
    " prescripteur TEXT,"
    " estValidee INTEGER,"
    " FOREIGN KEY (iddossiermedical) REFERENCES dossiersmedicals(id) ON DELETE CASCADE"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table prescriptions: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}
Prescription Database::getPrescriptionById(const string& id) {
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, medicament, posologie, dateDebut, dateFin, prescripteur, estValidee, iddossiermedical "
        "FROM prescriptions WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    Prescription p;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        p.SetidPrescription(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        p.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        p.Setmedicament(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        p.Setposologie(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        p.SetdateDebut(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
        p.SetdateFin(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        p.Setprescripteur(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
        p.SetestValidee(sqlite3_column_int(stmt,7));
        p.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,8)));
    }

    sqlite3_finalize(stmt);
    return p;
}
vector<Prescription> Database::getAllPrescriptionsByIdDossier(const string& idDossier) {
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, medicament, posologie, dateDebut, dateFin, prescripteur, estValidee, IdDossierMedical "
        "FROM prescriptions WHERE iddossiermedical = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, idDossier.c_str(), -1, SQLITE_TRANSIENT);

    vector<Prescription> list;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Prescription p;
        p.SetidPrescription(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        p.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        p.Setmedicament(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        p.Setposologie(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        p.SetdateDebut(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
        p.SetdateFin(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        p.Setprescripteur(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
        p.SetestValidee(sqlite3_column_int(stmt,7));
        p.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,9)));
        list.push_back(p);
    }

    sqlite3_finalize(stmt);
    return list;
}
int Database::getPrescriptionCount(){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM prescriptions;", -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW)
        count = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return count;

}
void Database::savePrescription(const Prescription& p){
    sqlite3_stmt* stmt;
    const char* sql =
        "INSERT INTO prescriptions "
        "(id, iddossiermedical, medicament, posologie, dateDebut, dateFin, prescripteur, estValidee) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, p.GetidPrescription().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, p.getIdDossierMedical().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, p.Getmedicament().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, p.Getposologie().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, p.GetdateDebut().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, p.GetdateFin().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, p.Getprescripteur().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 8, p.GetestValidee() ? 1 : 0);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);

}
void Database::deletePrescription(const Prescription& p){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,
        "DELETE FROM prescriptions WHERE id = ?;",
        -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, p.GetidPrescription().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

}


//toutes les requêtes vers la bdd concernant les consultations
//============================================================
void Database::createTableConsultation(){
    const char* sql =
    "CREATE TABLE IF NOT EXISTS consultations ("
    " id TEXT PRIMARY KEY,"
    " iddossiermedical TEXT,"
    " professionnel TEXT,"
    " dateConsultation TEXT,"
    " heureConsultation TEXT,"
    " motif TEXT,"
    " observations TEXT,"
    " diagnostic TEXT,"
    " statut INTEGER,"
    " FOREIGN KEY (iddossiermedical) REFERENCES dossiersmedicals(id) ON DELETE CASCADE"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table consultations: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}
Consultation Database::getConsultationById(const string& id) {
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, professionnel, dateConsultation, heureConsultation, motif, observations, diagnostic, statut, IdDossierMedical "
        "FROM consultations WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    Consultation c;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        c.SetidConsultation(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        c.Setprofessionnel(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        c.SetdateConsultation(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        c.SetheureConsultation(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        c.Setmotif(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
        c.Setobservations(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        c.Setdiagnostic(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
        c.Setstatut( static_cast<StatutConsultation>(sqlite3_column_int(stmt,7)) );
        c.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,8)));
    }

    sqlite3_finalize(stmt);
    return c;
}
vector<Consultation> Database::getAllConsultationsByIdDossier(const string& idDossier) {
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, professionnel, dateConsultation, heureConsultation, motif, observations, diagnostic, statut, iddossiermedical "
        "FROM consultations WHERE iddossiermedical = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, idDossier.c_str(), -1, SQLITE_TRANSIENT);

    vector<Consultation> list;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Consultation c;
        c.SetidConsultation(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        c.Setprofessionnel(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        c.SetdateConsultation(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        c.SetheureConsultation(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        c.Setmotif(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
        c.Setobservations(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        c.Setdiagnostic(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
        c.Setstatut( static_cast<StatutConsultation>(sqlite3_column_int(stmt,7)) );
        c.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,8)));
        list.push_back(c);
    }

    sqlite3_finalize(stmt);
    return list;
}
int Database::getConsultationCount(){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM consultations;", -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW)
        count = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return count;


}
void Database::saveConsultation(const Consultation& c){
    sqlite3_stmt* stmt;
    const char* sql =
        "INSERT INTO consultations "
        "(id, iddossiermedical, professionnel, dateConsultation, heureConsultation, "
        "motif, observations, diagnostic, statut) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, c.GetidConsultation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, c.getIdDossierMedical().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, c.Getprofessionnel().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, c.GetdateConsultation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, c.GetheureConsultation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, c.Getmotif().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, c.Getobservations().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 8, c.Getdiagnostic().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 9, (int)c.Getstatut());

    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);

}
void Database::deleteConsultation(const Consultation& c){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,
        "DELETE FROM consultations WHERE id = ?;",
        -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, c.GetidConsultation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

}


//toutes les requêtes vers la bdd concernant les examens médicaux
//===============================================================
void Database::createTableExamenMedical(){
    const char* sql =
    "CREATE TABLE IF NOT EXISTS examenmedicals ("
    " id TEXT PRIMARY KEY,"
    " iddossiermedical TEXT,"
    " typeExamen TEXT,"
    " dateExamen TEXT,"
    " resultat TEXT,"
    " realisePar TEXT,"
    " fichierJoint TEXT,"
    " FOREIGN KEY (iddossiermedical) REFERENCES dossiersmedicals(id) ON DELETE CASCADE"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table examenmediacals: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }
}
Examenmedical Database::getExamenById(const string& id) {
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, iddossiermedical, typeExamen, dateExamen, resultat, realisePar, fichierJoint "
        "FROM examens WHERE id = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    Examenmedical e;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        e.setIdExamen(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        e.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        e.setTypeExamen(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        e.setDateExamen(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        e.setResultat(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
        e.setRealisePar(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        e.setFichierJoint(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
    }

    sqlite3_finalize(stmt);
    return e;
}
vector<Examenmedical> Database::getAllExamensByIdDossier(const string& idDossier) {
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, iddossiermedical, typeExamen, dateExamen, resultat, realisePar, fichierJoint "
        "FROM examens WHERE iddossiermedical = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, idDossier.c_str(), -1, SQLITE_TRANSIENT);

    vector<Examenmedical> list;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Examenmedical e;
        e.setIdExamen(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        e.setIdDossierMedical(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        e.setTypeExamen(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        e.setDateExamen(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
        e.setResultat(reinterpret_cast<const char*>(sqlite3_column_text(stmt,4)));
        e.setRealisePar(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        e.setFichierJoint(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
        list.push_back(e);
    }

    sqlite3_finalize(stmt);
    return list;
}

int Database::getExamenmedicalCount(){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM examenmedicals;", -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW)
        count = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return count;

}
void Database::saveExamenmedical(const Examenmedical& e){
    sqlite3_stmt* stmt;
    const char* sql =
        "INSERT INTO examens "
        "(id, iddossiermedical, typeExamen, dateExamen, resultat, realisePar, fichierJoint) "
        "VALUES (?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, e.getIdExamen().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, e.getIdDossierMedical().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, e.getTypeExamen().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, e.getDateExamen().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, e.getResultat().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, e.getRealisePar().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, e.getFichierJoint().c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);

}
void Database::deleteExamenmedical(const Examenmedical& e){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,
        "DELETE FROM examens WHERE id = ?;",
        -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, e.getIdExamen().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

}



//toutes les requêtes vers la bdd concernant l'admin
//====================================================
void Database::createAdmin(){


    // Vérifier si admin existe déjà
    sqlite3_stmt* check;
    const char* sqlCheck = "SELECT COUNT(*) FROM users WHERE role = 'Admin';";
    sqlite3_prepare_v2(db, sqlCheck, -1, &check, nullptr);

    int count = 0;
    if (sqlite3_step(check) == SQLITE_ROW) {
        count = sqlite3_column_int(check, 0);
    }
    sqlite3_finalize(check);

    if (count > 0) {
        return; // admin existe déjà → ne rien faire
    }

    // Insérer admin
    const char* sql =
        "INSERT INTO users "
        "(id, username, passwordhash, nom, prenom, role, email, telephone, date_creation_compte, dernier_login) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    std::string password = "admin123";
    std::string password_hashed = sha256(password);

    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);

    char date_buf[20];
    std::strftime(date_buf, sizeof(date_buf), "%Y-%m-%d %H:%M:%S", &tm);


    sqlite3_bind_text(stmt, 1, "174859665001", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, "MediAdmin", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, password_hashed.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, "Dossou", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, "Pierre", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, "Admin", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, "admin@medi.com", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 8, "0140505050", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 9, date_buf, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 10, date_buf, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 11, "OUI", -1, SQLITE_TRANSIENT);

    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::cerr << "Erreur INSERT admin: " << sqlite3_errmsg(db) << std::endl;
    }

    sqlite3_finalize(stmt);

}



//concernant les planning
void Database::createTablePlanning(){
    const char* sql =
    "CREATE TABLE IF NOT EXISTS Planning ("
    " id TEXT PRIMARY KEY,"
    " id_medecin TEXT,"
    " date_creation TEXT,"
    " actif BOOLEAN DEFAULT 1,"
    " FOREIGN KEY (id_medecin) REFERENCES users(id) ON DELETE CASCADE,"
    " UNIQUE(id_medecin)"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table Planning: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}
void Database::savePlanning(const Planning& plan){
    sqlite3_stmt* stmt;
    const char* sql =
        "INSERT INTO Planning "
        "(id, id_medecin, date_creation, actif) "
        "VALUES (?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, plan.getIdPlanning().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, plan.getIdProprietaire().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, plan.getDateCreation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, plan.getActif());

    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);

}
Planning Database::getPlanningByIdMedecin(const string& idMedecin){
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, id_medecin, date_creation, actif "
        "FROM Planning WHERE id_medecin = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, idMedecin.c_str(), -1, SQLITE_TRANSIENT);

    Planning p;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        p.setIdPlanning(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        p.setIdProprietaire(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        p.setDateCreation(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        p.setActif(reinterpret_cast<const char*>(sqlite3_column_text(stmt,3)));
    }

    sqlite3_finalize(stmt);
    return p;

}
int Database::getPlanningCount(){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM Planning;", -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW)
        count = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return count;

}
void Database::creerPlanningComplet(const Planning& plan) {
    // Vérifier si existe déjà
    Planning existant = getPlanningByIdMedecin(plan.getIdProprietaire());
    if (!existant.getIdPlanning().empty()) {
        std::cout << Couleur::JAUNE << "Planning déjà existant!" << Couleur::RESET << std::endl;
        return;
    }
    creneau::compteurcreneaux = getCreneauCount();
    // 1. Sauvegarder le planning
    savePlanning(plan);

    // 2. Créer les 80 créneaux vides
    for (int jour = 0; jour < 5; jour++) {
        for (int heure = 0; heure < 16; heure++) {
            creneau c;
            c.setIdPlanning(plan.getIdPlanning());
            c.setJour(jour);
            c.setHeureIndex(heure);
            c.genererHoraire();
            c.create_date();

            saveCreneau(c);
        }
    }
}

Planning Database::chargerPlanningComplet(const string& idMedecin) {
    // 1. Récupérer le planning
    Planning plan = getPlanningByIdMedecin(idMedecin);

    if (plan.getIdPlanning().empty()) {
        cerr << Couleur::ROUGE << "Aucun planning trouvé pour ce médecin" << Couleur::RESET << endl;
        return plan;
    }

    // 2. Récupérer TOUS les créneaux
    vector<creneau> creneaux = getAllCreneauxByIdPlanning(plan.getIdPlanning());

    // 3. Remplir la grille
    plan.initialiserGrille();

    for (const creneau& c : creneaux) {
        int jour = c.getJour();
        int heure = c.getHeureIndex();

        if (jour >= 0 && jour < 5 && heure >= 0 && heure < 16) {
            plan.getCreneau(jour, heure) = c;
        }
    }

    return plan;
}
bool Database::reserverCreneau(const string& idPlanning, int jour, int heureIndex,
                               const string& idDossierPatient, const string& motif) {
                                
    sqlite3_stmt* stmt;
    const char* sql =
        "UPDATE Creneau "
        "SET iddossierpatient = ?, motif = ?, date_reservation = datetime('now') "
        "WHERE id_planning = ? AND jour = ? AND heure_index = ? "
        ";";  // Vérifier que c'est libre

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (rc != SQLITE_OK) {
        cerr << Couleur::ROUGE << "Erreur prepare: " << sqlite3_errmsg(db) << Couleur::RESET << endl;
        return false;
    }
    sqlite3_bind_text(stmt, 1, idDossierPatient.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, motif.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, idPlanning.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, jour);
    sqlite3_bind_int(stmt, 5, heureIndex);

    int result = sqlite3_step(stmt);

    int changes = sqlite3_changes(db);
    sqlite3_finalize(stmt);/*

    cout << "Résultat SQL: " << result << " (SQLITE_DONE=" << SQLITE_DONE << ")" << endl;
    cout << "Lignes modifiées: " << changes << endl;


    if (changes == 0) {
        // Vérifier si le créneau existe
        sqlite3_stmt* check;
        const char* sqlCheck = "SELECT id, iddossierpatient FROM Creneau WHERE id_planning = ? AND jour = ? AND heure_index = ?";
        sqlite3_prepare_v2(db, sqlCheck, -1, &check, nullptr);
        sqlite3_bind_text(check, 1, idPlanning.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(check, 2, jour);
        sqlite3_bind_int(check, 3, heureIndex);

        if (sqlite3_step(check) == SQLITE_ROW) {
            //string idCren = reinterpret_cast<const char*>(sqlite3_column_text(check, 0));
           /* const char* idPatient = reinterpret_cast<const char*>(sqlite3_column_text(check, 1));
            cout << Couleur::JAUNE << "Créneau trouvé (id=" << idCren << ")" << Couleur::RESET << endl;
            if (idPatient != nullptr && strlen(idPatient) > 0) {
                cout << Couleur::ROUGE << "→ Déjà occupé par patient: " << idPatient << Couleur::RESET << endl;
            }
        } else {
            cout << Couleur::ROUGE << "→ Créneau inexistant dans la BD!" << Couleur::RESET << endl;
        }
            const char* idPatient = reinterpret_cast<const char*>(sqlite3_column_text(check, 1));
            if (idPatient != nullptr) cout << "→ Déjà occupé par " << idPatient << endl;
            else cout << "→ Créneau trouvé mais non modifié (problème dans WHERE?)\n";
        } else {
            cout << "→ Créneau inexistant !" << endl;
        }
        sqlite3_finalize(check);
    }*/


    return (result == SQLITE_DONE && sqlite3_changes(db) > 0);
}
bool Database::libererCreneau(const string& idPlanning, int jour, int heureIndex) {
    sqlite3_stmt* stmt;
    const char* sql =
        "UPDATE Creneau "
        "SET iddossierpatient = NULL, motif = NULL, date_reservation = NULL "
        "WHERE id_planning = ? AND jour = ? AND heure_index = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, idPlanning.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, jour);
    sqlite3_bind_int(stmt, 3, heureIndex);

    int result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (result == SQLITE_DONE);
}


//concernant les créneaux
void Database::createTableCreneaux(){
    const char* sql =
    "CREATE TABLE IF NOT EXISTS Creneau ("
    " id TEXT PRIMARY KEY,"
    " id_planning TEXT,"
    " iddossierpatient TEXT,"
    " jour INTEGER NOT NULL,"
    " heure_index INTEGER NOT NULL,"
    " motif TEXT,"
    " date_reservation TEXT,"
    " FOREIGN KEY (id_planning) REFERENCES Planning(id) ON DELETE CASCADE,"
    " FOREIGN KEY (iddossierpatient) REFERENCES dossiersmedicals(id),"
    " UNIQUE(id_planning, jour, heure_index)"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table creneau: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}


void Database::saveCreneau(const creneau& cren){
    sqlite3_stmt* stmt;
    const char* sql =
        "INSERT INTO Creneau "
        "(id, id_planning, iddossierpatient, jour, heure_index, motif, date_reservation) "
        "VALUES (?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, cren.getIdCreneau().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, cren.getIdPlanning().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, cren.getIdDossierPatient().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, cren.getJour());
    sqlite3_bind_int(stmt, 5, cren.getHeureIndex());
    sqlite3_bind_text(stmt, 6, cren.getMotif().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, cren.getDate().c_str(), -1, SQLITE_TRANSIENT);


    if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Erreur INSERT : " << sqlite3_errmsg(db) << std::endl;
}
    sqlite3_finalize(stmt);

}
vector<creneau> Database::getAllCreneauxByIdPlanning(const string& idPlanning){
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, id_planning, iddossierpatient, jour, heure_index, motif, date_reservation "
        "FROM Creneau WHERE id_planning = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, idPlanning.c_str(), -1, SQLITE_TRANSIENT);

    vector<creneau> list;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        creneau cren;
        cren.setIdCreneau(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        cren.setIdPlanning(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        cren.setIdDossierPatient(reinterpret_cast<const char*>(sqlite3_column_text(stmt,2)));
        cren.setJour(sqlite3_column_int(stmt,3));
        cren.setHeureIndex(sqlite3_column_int(stmt,4));
        cren.setMotif(reinterpret_cast<const char*>(sqlite3_column_text(stmt,5)));
        cren.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt,6)));
        list.push_back(cren);
    }

    sqlite3_finalize(stmt);
    return list;

}
void Database::deleteCreneau(const creneau& cren){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,
        "DELETE FROM creneau WHERE id = ?;",
        -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, cren.getIdCreneau().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

}

int Database::getCreneauCount(){
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM Creneau;", -1, &stmt, nullptr);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW)
        count = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return count;

}

