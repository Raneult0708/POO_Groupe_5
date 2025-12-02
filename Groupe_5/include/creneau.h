#ifndef CRENEAU_H
#define CRENEAU_H

#include <iostream>
#include <string>
using namespace std;


class creneau
{
    public:
        creneau();
        ~creneau();
        creneau(const creneau& other);

        string Getdate();
        void Setdate(string val);
        string Getheure_debut();
        void Setheure_debut(string val);
        string Getheure_fin();
        void Setheure_fin(string val);
        bool Getstatut();
        void Setstatut(bool val);

    protected:

    private:
        string iddossierpatient;
        int position_x;
        int position_y;
        bool statut;
};

#endif // CRENEAU_H
