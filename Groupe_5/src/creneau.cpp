#include "../include/creneau.h"

//constructors
creneau::creneau()
{
    //ctor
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
string creneau::Getdate() { return date; }
void creneau::Setdate(string val) { date = val; }
string creneau::Getheure_debut() { return heure_debut; }
void creneau::Setheure_debut(string val) { heure_debut = val; }
string creneau::Getheure_fin() { return heure_fin; }
void creneau::Setheure_fin(string val) { heure_fin = val; }
bool creneau::Getstatut() { return statut; }
void creneau::Setstatut(bool val) { statut = val; }
