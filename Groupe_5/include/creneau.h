#ifndef CRENEAU_H
#define CRENEAU_H

#include <iostream>
#include <string>
using namespace std;


class creneau
{
    public:
        creneau();
        creneau(int i, int j, const string& iddos, const string& motif, const string& idplan);
        ~creneau();
        creneau(const creneau& other);
        std::string getIdDossierPatient() const;
        std::string getIdCreneau() const;
        std::string getIdPlanning() const;
        int getJour() const;
        int getHeureIndex() const;
        std::string getMotif() const;
        std::string getDate() const;
        std::string getHeureDebut() const { return heureDebut; }
        std::string getHeureFin() const { return heureFin; }

        void setIdDossierPatient(const std::string& id);
        void setIdCreneau(const std::string& id);
        void setIdPlanning(const std::string& id);
        void setJour(int j);
        void setHeureIndex(int index);
        void setMotif(const std::string& m);
        void setDate(const std::string& d);

        void genererHoraire();
        string generer_id();
        void create_date();
        static int compteurcreneaux;

    protected:

    private:
        string iddossierpatient;
        string idCreneau;
        string idPlanning;
        int jour;
        int heureIndex;
        string motif;
        string date;
        string heureDebut;
        string heureFin;

};

#endif // CRENEAU_H

