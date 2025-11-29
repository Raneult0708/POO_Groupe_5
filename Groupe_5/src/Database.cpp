#include "../include/Database.h"
#include "../include/user.h"
#include <iostream>
#include "../include/sha256.h"
#include <ctime>

Database::Database(const std::string& dbFile) {
    if (sqlite3_open(dbFile.c_str(), &db)) {
        std::cerr << "Erreur ouverture DB" << std::endl;
    } else {
        createTableUser();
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
    " dernier_login TEXT"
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
    "(id, username, passwordhash, nom, prenom, role, email, telephone, date_creation_compte, dernier_login) "
    "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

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

    sqlite3_step(stmt);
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
    "SELECT id, username, passwordhash, nom, prenom, role, email, telephone, date_creation_compte, dernier_login "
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
    }



    sqlite3_finalize(stmt);
    return u;
}

user Database::getUserById(const std::string& id) {
    sqlite3_stmt* stmt;
    const char* sql =
    "SELECT id, username, passwordhash, nom, prenom, role, email, telephone, date_creation_compte, dernier_login "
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

    sqlite3_step(stmt);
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

    sqlite3_step(stmt);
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
    "ajoutePar TEXT"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table antecedent: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}
Antecedent Database::getAntecedentByIdDossier(const string& id){
    sqlite3_stmt* stmt;
    const char* sql =
        "SELECT id, type, description, date, ajoutePar "
        "FROM antecedents WHERE iddossiermedical = ?;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);

    Antecedent a;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        a.setIdAntecedent((const char*)sqlite3_column_text(stmt, 0));
        a.setType((const char*)sqlite3_column_text(stmt, 1));
        a.setDescription((const char*)sqlite3_column_text(stmt, 2));
        a.setDate((const char*)sqlite3_column_text(stmt, 3));
        const char* prof_id_cstr = (const char*)sqlite3_column_text(stmt, 4);
        std::string prof_id = prof_id_cstr ? prof_id_cstr : "";
        user added_by_user = getUserById(prof_id);

        //a.setAjoutePar();
    }

    sqlite3_finalize(stmt);
    return a;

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
    sqlite3_bind_text(stmt, 6, a.getAjoutePar().Getid().c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);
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
    " FOREIGN KEY (iddossiermedical) REFERENCES dossiermedicals(id) ON DELETE CASCADE"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table prescriptions: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}
Prescription Database::getPrescriptionByIdDossier(const string& id){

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
    sqlite3_bind_text(stmt, 7, p.Getprescripteur().Getid().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 8, p.GetestValidee() ? 1 : 0);

    sqlite3_step(stmt);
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
    " FOREIGN KEY (iddossiermedical) REFERENCES dossiermedicals(id) ON DELETE CASCADE"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table consultations: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

}
Consultation Database::getConsultationByIdDossier(const string& id){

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
    sqlite3_bind_text(stmt, 3, c.Getprofessionnel().Getid().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, c.GetdateConsultation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, c.GetheureConsultation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, c.Getmotif().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, c.Getobservations().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 8, c.Getdiagnostic().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 9, (int)c.Getstatut());

    sqlite3_step(stmt);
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
    " FOREIGN KEY (iddossiermedical) REFERENCES dossiermedicals(id) ON DELETE CASCADE"
    ");";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if(errMsg) {
        std::cerr << "Erreur lors de la création de la table examenmediacals: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }
}
Examenmedical Database::getExamenmedicalByIdDossier(const string& id){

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
    sqlite3_bind_text(stmt, 6, e.getRealisePar().Getid().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, e.getFichierJoint().c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);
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
    const char* sqlCheck = "SELECT COUNT(*) FROM users WHERE username = 'admin';";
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

    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::cerr << "Erreur INSERT admin: " << sqlite3_errmsg(db) << std::endl;
    }

    sqlite3_finalize(stmt);

}

