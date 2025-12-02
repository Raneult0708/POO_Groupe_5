#ifndef PLANNING_H
#define PLANNING_H

#include <vector>
#include <iostream>
#include <string>
#include "../include/creneau.h"
using namespace std;

class Planning
{
    public:
        Planning();
        Planning(const string& idMed);
        virtual ~Planning();
        Planning(const Planning& other);

       string getIdPlanning() const;
       string getIdProprietaire() const;
       const vector<vector<creneau>>& getGrilles() const;
       string getDateCreation() const;
       bool getActif() const;


       void setIdPlanning(const string& id);
       void setIdProprietaire(const string& id);
       void setGrilles(const vector<vector<creneau>>& g);
       void setDateCreation(const string& date);
       void setActif(bool a);
       static int compteurplanning;
       string generer_id();
       void create_date();
       creneau& getCreneau(int jour, int heure);
       void initialiserGrille();
       void afficherPlanning() const;



    protected:

    private:
        string idplanning;
        string idproprietaire;
        vector<vector<creneau>> grilles;
        string date_creation;
        static const int NB_JOURS = 5;
        static const int NB_CRENEAUX = 16;
        bool actif;
};

#endif // PLANNING_H

