#include "../include/creneau.h"
#include "../include/Database.h"
#include <ctime>

int creneau::compteurcreneaux = Database::getInstance().getCreneauCount();
//constructors
creneau::creneau(){
    this->idCreneau = generer_id();

}
creneau::creneau(int j, int h, const string& iddos, const string& motif, const string& idplan)  {
    this->idCreneau = generer_id();
    create_date();
    this->iddossierpatient = iddos;
    this->idPlanning = idplan;
    this->jour = j;
    this->heureIndex = h;
    this->motif = motif;
    genererHoraire();
}
     
creneau::creneau(const creneau& other)
{
    //copy ctor
}

creneau::~creneau()
{
    //dtor
}



// Getters and Setters
std::string creneau::getIdDossierPatient() const {
    return iddossierpatient;
}

std::string creneau::getIdCreneau() const {
    return idCreneau;
}

std::string creneau::getIdPlanning() const {
    return idPlanning;
}

int creneau::getJour() const {
    return jour;
}

int creneau::getHeureIndex() const {
    return heureIndex;
}

std::string creneau::getMotif() const {
    return motif;
}

std::string creneau::getDate() const {
    return date;
}


void creneau::setIdDossierPatient(const std::string& id) {
    iddossierpatient = id;
}

void creneau::setIdCreneau(const std::string& id) {
    idCreneau = id;
}

void creneau::setIdPlanning(const std::string& id) {
    idPlanning = id;
}

void creneau::setJour(int j) {
    jour = j;
    // Note : Vous pourriez ajouter de la validation ici
    // if (j > 0 && j <= 31) { m_jour = j; }
}

void creneau::setHeureIndex(int index) {
    heureIndex = index;
}

void creneau::setMotif(const std::string& m) {
    motif = m;
}

void creneau::setDate(const std::string& d) {
    date = d;
}

void creneau::genererHoraire() {
        const std::string horaires[][2] = {
            {"08h00", "08h30"}, {"08h30", "09h00"}, {"09h00", "09h30"}, {"09h30", "10h00"},
            {"10h00", "10h30"}, {"10h30", "11h00"}, {"11h00", "11h30"}, {"11h30", "12h00"},
            {"14h00", "14h30"}, {"14h30", "15h00"}, {"15h00", "15h30"}, {"15h30", "16h00"},
            {"16h00", "16h30"}, {"16h30", "17h00"}, {"17h00", "17h30"}, {"17h30", "18h00"}
        };
        if (heureIndex >= 0 && heureIndex < 16) {
            heureDebut = horaires[heureIndex][0];
            heureFin = horaires[heureIndex][1];
        }
    }


string creneau::generer_id(){

    const string id_base = "CREN";
    creneau::compteurcreneaux++;
    int id_pre = creneau::compteurcreneaux;
    if (id_pre < 10){
        return id_base + "00" + to_string(id_pre);
    }else if (id_pre < 100 && id_pre >= 10){
        return id_base + "0" + to_string(id_pre);
    }else {
        return id_base + to_string(id_pre);
    }
};

void creneau::create_date(){
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);


    this->date = std::to_string(tm.tm_year + 1900) + "-" +
                    (tm.tm_mon + 1 < 10 ? "0" : "") + std::to_string(tm.tm_mon + 1) + "-" +
                    (tm.tm_mday < 10 ? "0" : "") + std::to_string(tm.tm_mday) + " " +
                    (tm.tm_hour < 10 ? "0" : "") + std::to_string(tm.tm_hour) + ":" +
                    (tm.tm_min < 10 ? "0" : "") + std::to_string(tm.tm_min) + ":" +
                    (tm.tm_sec < 10 ? "0" : "") + std::to_string(tm.tm_sec);

}
