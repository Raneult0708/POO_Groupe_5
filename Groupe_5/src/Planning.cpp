#include "../include/Planning.h"

#include <vector>
#include <iostream>
#include <string>
#include "../include/creneau.h"
#include "../include/Database.h"
#include <ctime>
using namespace std;

int Planning::compteurplanning = Database::getInstance().getPlanningCount();
Planning::Planning()
{
    //ctor
    initialiserGrille();
}
Planning::Planning(const string& idMed) {
        this->idplanning = generer_id();
        create_date();
        this->idproprietaire = idMed;
        this->actif = 1;

        initialiserGrille();
    }
Planning::Planning(const Planning& other)
{
    //copy ctor
}

Planning::~Planning()
{
    //dtor
}
// 


string Planning::getIdPlanning() const {
    return idplanning; // Utilise la variable membre
}

string Planning::getIdProprietaire() const {
    return idproprietaire; // Utilise la variable membre
}

const vector<vector<creneau>>& Planning::getGrilles() const {
    return grilles; // Utilise la variable membre
}

string Planning::getDateCreation() const {
    return date_creation; // Utilise la variable membre
}

bool Planning::getActif() const {
    return actif; // Utilise la variable membre
}


// ### Définitions des SETTERS ###

void Planning::setIdPlanning(const string& id) {
    idplanning = id; // Assigne le paramètre 'id' à la variable membre 'idplanning'
}

void Planning::setIdProprietaire(const string& id) {
    idproprietaire = id; // Assigne le paramètre 'id' à 'idproprietaire'
}

void Planning::setGrilles(const vector<vector<creneau>>& g) {
    grilles = g; // Assigne le paramètre 'g' à 'grilles'
}

void Planning::setDateCreation(const string& date) {
    date_creation = date; // Assigne le paramètre 'date' à 'sate_creation'
}

void Planning::setActif(bool a) {
    actif = a; // Assigne le paramètre 'a' à 'actif'
}

void Planning::initialiserGrille() {
    grilles.resize(NB_JOURS);
    for (int i = 0; i < NB_JOURS; i++) {
        grilles[i].resize(NB_CRENEAUX);
        for (int j = 0; j < NB_CRENEAUX; j++) {
            // Créer un créneau vide avec ses positions
            grilles[i][j] = creneau();
            grilles[i][j].setJour(i);
            grilles[i][j].setHeureIndex(j);
            grilles[i][j].setIdPlanning(this->idplanning);
            grilles[i][j].genererHoraire();
        }
    }
}

void Planning::afficherPlanning() const {
    cout << "\n╔════════════════════════════════════════════════╗\n";
    cout << "║  PLANNING ID: " << idplanning << "  Médecin: " << idproprietaire << "  ║\n";
    cout << "╚════════════════════════════════════════════════╝\n\n";
    
    const string jours[] = {"Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi"};
    
    for (int i = 0; i < NB_JOURS; i++) {
        cout << "\n--- " << jours[i] << " ---\n";
        for (int j = 0; j < NB_CRENEAUX; j++) {
            const creneau& c = grilles[i][j];
            cout << "[" << i << "," << j << "] " 
                 << c.getHeureDebut() << "-" << c.getHeureFin();
            
            if (!c.getIdDossierPatient().empty()) {
                cout << " ✓ Réservé - Patient: " << c.getIdDossierPatient()
                     << " | Motif: " << c.getMotif();
            } else {
                cout << " [ Disponible ]";
            }
            cout << "\n";
        }
    }
}

creneau& Planning::getCreneau(int jour, int heure) { return grilles[jour][heure]; }

string Planning::generer_id(){

    const string id_base = "PLAN";
    Planning::compteurplanning++;
    int id_pre = Planning::compteurplanning;
    if (id_pre < 10){
        return id_base + "00" + to_string(id_pre);
    }else if (id_pre < 100 && id_pre >= 10){
        return id_base + "0" + to_string(id_pre);
    }else {
        return id_base + to_string(id_pre);
    }
};

void Planning::create_date(){
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);


    this->date_creation = std::to_string(tm.tm_year + 1900) + "-" +
                    (tm.tm_mon + 1 < 10 ? "0" : "") + std::to_string(tm.tm_mon + 1) + "-" +
                    (tm.tm_mday < 10 ? "0" : "") + std::to_string(tm.tm_mday) + " " +
                    (tm.tm_hour < 10 ? "0" : "") + std::to_string(tm.tm_hour) + ":" +
                    (tm.tm_min < 10 ? "0" : "") + std::to_string(tm.tm_min) + ":" +
                    (tm.tm_sec < 10 ? "0" : "") + std::to_string(tm.tm_sec);

}

