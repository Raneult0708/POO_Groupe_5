#ifndef COULEUR_H
#define COULEUR_H

#include <iostream>
#include <string>

class Couleur {
private:
#ifdef _WIN32
    // Déclaration uniquement → windows.h sera dans le .cpp
    static void initConsole();
    static void setWindowsColor(short color);
#endif

public:
    // Couleurs ANSI
    static const std::string NOIR;
    static const std::string ROUGE;
    static const std::string VERT;
    static const std::string JAUNE;
    static const std::string BLEU;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string BLANC;

    // Variantes claires
    static const std::string ROUGE_CLAIR;
    static const std::string VERT_CLAIR;
    static const std::string JAUNE_CLAIR;
    static const std::string BLEU_CLAIR;
    static const std::string MAGENTA_CLAIR;
    static const std::string CYAN_CLAIR;
    static const std::string BLANC_CLAIR;

    // Gris
    static const std::string GRIS_FONCE;
    static const std::string GRIS_CLAIR;

    // RGB
    static std::string rgb(int r, int g, int b);
    static std::string rgbFond(int r, int g, int b);

    // Styles
    static const std::string GRAS;
    static const std::string SOULIGNE;
    static const std::string INVERSE;
    static const std::string CLIGNOTANT;

    // Fond
    static const std::string FOND_NOIR;
    static const std::string FOND_ROUGE;
    static const std::string FOND_VERT;
    static const std::string FOND_JAUNE;
    static const std::string FOND_BLEU;
    static const std::string FOND_MAGENTA;
    static const std::string FOND_CYAN;
    static const std::string FOND_BLANC;
    static const std::string OR;
    static const std::string ARGENT;


    // Reset
    static const std::string RESET;

    // Méthodes
    static void appliquer(const std::string& couleur);
    static void reinitialiser();
    static void texte(const std::string& couleur, const std::string& message);
};

#endif
