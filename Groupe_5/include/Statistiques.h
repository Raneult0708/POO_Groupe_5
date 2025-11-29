#ifndef STATISTIQUES_H
#define STATISTIQUES_H

#include <string>


class Statistiques
{
    public:

        //Constructeurs
        Statistiques();
        Statistiques(int Utilisateurs, int Patients,int Medecins, int Infirmiers,int Dossiermedicaux, int Consultations);
        Statistiques(Statistiques const& other);
        Statistiques& operator=(const Statistiques& other);

        //Destructeur
        ~Statistiques();

        //M�thodes
        std::string afficher() const;
        void importerCSV(const std::string& filename) ;

        //Accesseurs
         int getNombreUtilisateurs() const;
         int getNombrePatients() const;
         int getNombreMedecins() const;
         int getNombreInfirmiers() const;
         int getNombreDossiermedicaux() const;
         int getNombreConsultations() const;

       //Mutateurs
        void setNombreUtilisateurs(int value);
        void setNombrePatients(int value);
        void setNombreMedecins(int value);
        void setNombreInfirmiers(int value);
        void setNombreDossiermedicaux(int value);
        void setNombreConsultations(int value);

    protected:

    private:
        int nombreUtilisateurs;
        int nombrePatients;
        int nombreMedecins;
        int nombreInfirmiers;
        int nombreDossiermedicaux;
        int nombreConsultations;
};

#endif // STATISTIQUES_H
