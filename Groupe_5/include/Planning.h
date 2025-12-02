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
        virtual ~Planning();
        Planning(const Planning& other);

        string Getproprietaire();
        void Setproprietaire(string val);
        vector<creneau> GetcreneauxDisponibles();
        void SetcreneauxDisponibles(vector<creneau> val);

    protected:

    private:
        string proprietaire;
        vector<vector<creneau>> creneaux;
};

#endif // PLANNING_H
