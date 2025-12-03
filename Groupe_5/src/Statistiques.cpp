#include "../include/Statistiques.h"
#include "../include/Consultation.h"
#include "../include/Dossiermedicale.h"
#include "../include/user.h"
#include "../include/Patient.h"
#include "../include/Database.h"
#include <sstream>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <exception> // Inclus pour gérer les exceptions standards

using namespace std;

// Constructeur par d�faut
Statistiques::Statistiques()
{
    this->nombreConsultations = Database::getInstance().getConsultationCount();
    this->nombreDossiermedicaux = Database::getInstance().getDossierCount();
    this->nombreInfirmiers = Database::getInstance().getUserInfirmierCount();
    this->nombreMedecins = Database::getInstance().getUserMedecinCount();
    this->nombrePatients = Database::getInstance().getPatientCount();
    this->nombreUtilisateurs = Database::getInstance().getUserCount();
}



// Constructeur de copie
Statistiques::Statistiques(Statistiques const& other) :
    nombreUtilisateurs(other.nombreUtilisateurs),
    nombrePatients(other.nombrePatients),
    nombreMedecins(other.nombreMedecins),
    nombreInfirmiers(other.nombreInfirmiers),
    nombreDossiermedicaux(other.nombreDossiermedicaux),
    nombreConsultations(other.nombreConsultations)
{
}

// Destructeur
Statistiques::~Statistiques()
{
}

// Getters
int Statistiques::getNombreUtilisateurs() const {
    return nombreUtilisateurs;
}

int Statistiques::getNombrePatients() const {
    return nombrePatients;
}

int Statistiques::getNombreMedecins() const {
    return nombreMedecins;
}

int Statistiques::getNombreInfirmiers() const {
    return nombreInfirmiers;
}

int Statistiques::getNombreDossiermedicaux() const {
    return nombreDossiermedicaux;
}

int Statistiques::getNombreConsultations() const {
    return nombreConsultations;
}

// Setters
void Statistiques::setNombreUtilisateurs(int value) {
    nombreUtilisateurs = value;
}

void Statistiques::setNombrePatients(int value) {
    nombrePatients = value;
}

void Statistiques::setNombreMedecins(int value) {
    nombreMedecins = value;
}

void Statistiques::setNombreInfirmiers(int value) {
    nombreInfirmiers = value;
}

void Statistiques::setNombreDossiermedicaux(int value) {
    nombreDossiermedicaux = value;
}

void Statistiques::setNombreConsultations(int value) {
    nombreConsultations = value;
}

// Autres methodes
std::string Statistiques::afficher() const {
    std::stringstream ss;
    ss << "=== STATISTIQUES DU SYSTEME ===" << std::endl
       << "Nombre d'utilisateurs: " << nombreUtilisateurs << std::endl
       << "Nombre de patients: " << nombrePatients << std::endl
       << "Nombre de médecins: " << nombreMedecins << std::endl
       << "Nombre d'infirmiers: " << nombreInfirmiers << std::endl
       << "Nombre de dossiers médicaux: " << nombreDossiermedicaux << std::endl
       << "Nombre de consultations: " << nombreConsultations << std::endl
       << "=================================";
    return ss.str();
}

// Surcharge de l'op�rateur d'affectation
      Statistiques& Statistiques::operator=(const Statistiques& other) {
          if (this != &other) {
        nombreUtilisateurs = other.nombreUtilisateurs;
        nombrePatients = other.nombrePatients;
        nombreMedecins = other.nombreMedecins;
        nombreInfirmiers = other.nombreInfirmiers;
        nombreDossiermedicaux = other.nombreDossiermedicaux;
        nombreConsultations = other.nombreConsultations;
    }
    return *this;
}

void Statistiques::importerCSV(const std::string& filename) {
    try {
        // exception dans le try
        std::ifstream fichier(filename);

        if (!fichier.is_open()) {
            throw std::runtime_error("Impossible d'ouvrir le fichier : " + filename);
        }

        std::string ligne;
        vector<std::vector<std::string>> donnees;
        while (std::getline(fichier, ligne)) {
            std::stringstream ss(ligne);
            std::string cellule;
            std::vector<std::string> row;

            while (std::getline(ss, cellule, ',')) {
                row.push_back(cellule);
            }
            donnees.push_back(row);
        }/*
        for(const auto& row : donnees) {
            for (const auto& cell : row) {
                std::cout << cell << " ";
            }
            std::cout << std::endl;
        }*/
        for(int i = 0; i < (int)donnees.size(); i++) {
            if(donnees[i][0] == "nombreUtilisateurs") {
                nombreUtilisateurs = std::stoi(donnees[i][1]);
            } else if(donnees[i][0] == "nombrePatients") {
                nombrePatients = std::stoi(donnees[i][1]);
            } else if(donnees[i][0] == "nombreMedecins") {
                nombreMedecins = std::stoi(donnees[i][1]);
            } else if(donnees[i][0] == "nombreInfirmiers") {
                nombreInfirmiers = std::stoi(donnees[i][1]);
            } else if(donnees[i][0] == "nombreDossiermedicaux") {
                nombreDossiermedicaux = std::stoi(donnees[i][1]);
            } else if(donnees[i][0] == "nombreConsultations") {
                nombreConsultations = std::stoi(donnees[i][1]);
            }
        }


        fichier.close();
        std::cout << "Importation des statistiques du système terminee avec succes." << std::endl;

    } catch (const std::exception& e) {
        //seconde manière
        std::cerr << "Une erreur est survenue : " << e.what() << std::endl;
        std::cerr << "Imposible d\'effectuer l'importation." << std::endl;
    }


}


