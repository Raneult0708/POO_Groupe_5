#include "../include/Planning.h"

#include <vector>
#include <iostream>
#include <string>
#include "../include/creneau.h"
using namespace std;

Planning::Planning()
{
    //ctor
}
Planning::Planning(const Planning& other)
{
    //copy ctor
}

Planning::~Planning()
{
    //dtor
}
// Getters and Setters
string Planning::Getproprietaire() { return proprietaire; }
void Planning::Setproprietaire(string val) { proprietaire = val; }
vector<creneau> Planning::GetcreneauxDisponibles() { return creneauxDisponibles; }
void Planning::SetcreneauxDisponibles(vector<creneau> val) {

 }
//vector<Consultation>  Planning::GetrendezVous() { return rendezVous; }
//void Planning::SetrendezVous(vector<Consultation>  val) { proprietaire = val; }

