#ifndef HEALTHCAREPROF_H
#define HEALTHCAREPROF_H

#include "../include/user.h"
#include <vector>
#include <iostream>
#include <string>
#include "../include/Planning.h"
using namespace std;


class Healthcareprof : public user
{
    public:
        Healthcareprof();
        virtual ~Healthcareprof();
        Healthcareprof(const Healthcareprof& other);

        string Getmatricule() { return matricule; }
        void Setmatricule(string val) { matricule = val; }
        Planning Getplanning() { return planning; }
        void Setplanning(Planning val) { planning = val; }
        vector<string> Gethabilitations() { return habilitations; }
        void Sethabilitations(vector<string> val) { habilitations = val; }

    protected:

    private:
        string matricule;
        Planning planning;
        vector<string> habilitations;
};

#endif // HEALTHCAREPROF_H
