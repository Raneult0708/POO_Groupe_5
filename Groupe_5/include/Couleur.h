// Fichier: Couleur.h
#ifndef COULEUR_H
#define COULEUR_H

#include <iostream>
#include <string>

#ifdef _WIN32
    #include <windows.h>
#endif

class Couleur {
private:
    #ifdef _WIN32
        static HANDLE hConsole;
        static bool consoleInitialized;
        
        static void initConsole();
    #endif

public:
    // ============== DÉCLARATIONS SEULEMENT ==============
    // Couleurs de base
    static const std::string NOIR;
    static const std::string ROUGE;
    static const std::string VERT;
    static const std::string JAUNE;
    static const std::string BLEU;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string BLANC;
    
    // Couleurs claires
    static const std::string ROUGE_CLAIR;
    static const std::string VERT_CLAIR;
    static const std::string JAUNE_CLAIR;
    static const std::string BLEU_CLAIR;
    static const std::string MAGENTA_CLAIR;
    static const std::string CYAN_CLAIR;
    static const std::string BLANC_CLAIR;
    
    // Couleurs foncées/grises
    static const std::string GRIS_FONCE;
    static const std::string GRIS;
    static const std::string GRIS_CLAIR;
    
    // Couleurs spéciales RGB
    static const std::string ORANGE;
    static const std::string ROSE;
    static const std::string VIOLET;
    static const std::string INDIGO;
    static const std::string TURQUOISE;
    static const std::string VERT_LIME;
    static const std::string VERT_OLIVE;
    static const std::string MARRON;
    static const std::string BEIGE;
    static const std::string CORAIL;
    static const std::string SAUMON;
    static const std::string OR;
    static const std::string ARGENT;
    static const std::string LAVANDE;
    static const std::string PECHE;
    
    // Styles
    static const std::string GRAS;
    static const std::string SOULIGNE;
    static const std::string INVERSE;
    static const std::string CLIGNOTANT;
    
    // Couleurs de fond
    static const std::string FOND_NOIR;
    static const std::string FOND_ROUGE;
    static const std::string FOND_VERT;
    static const std::string FOND_JAUNE;
    static const std::string FOND_BLEU;
    static const std::string FOND_MAGENTA;
    static const std::string FOND_CYAN;
    static const std::string FOND_BLANC;
    
    // Réinitialisation
    static const std::string RESET;
    
    // ============== MÉTHODES ==============
    static void appliquer(const std::string& couleur);
    static void reinitialiser();
    static void texte(const std::string& couleur, const std::string& message);
    static std::string rgb(int r, int g, int b);
    static std::string rgbFond(int r, int g, int b);
};

#endif // COULEUR_H


// ============== EXEMPLES D'UTILISATION ==============

/*
// Exemple 1: Utilisation simple avec cout
#include "Couleur.h"

int main() {
    std::cout << Couleur::ROUGE << "Erreur critique!" << Couleur::RESET << std::endl;
    std::cout << Couleur::VERT << "Opération réussie!" << Couleur::RESET << std::endl;
    std::cout << Couleur::JAUNE << "Attention!" << Couleur::RESET << std::endl;
    
    return 0;
}

// Exemple 2: Utilisation avec la méthode texte()
int main() {
    Couleur::texte(Couleur::ROUGE, "Erreur!\n");
    Couleur::texte(Couleur::VERT_CLAIR, "Succès!\n");
    Couleur::texte(Couleur::CYAN, "Information\n");
    
    return 0;
}

// Exemple 3: Combinaison de styles
int main() {
    std::cout << Couleur::GRAS << Couleur::ROUGE << "IMPORTANT!" << Couleur::RESET << std::endl;
    std::cout << Couleur::SOULIGNE << Couleur::BLEU << "Lien cliquable" << Couleur::RESET << std::endl;
    std::cout << Couleur::FOND_JAUNE << Couleur::NOIR << " Surligné " << Couleur::RESET << std::endl;
    
    return 0;
}

// Exemple 4: Couleurs personnalisées RGB
int main() {
    std::cout << Couleur::rgb(255, 100, 50) << "Couleur personnalisée" << Couleur::RESET << std::endl;
    std::cout << Couleur::rgbFond(50, 50, 255) << " Fond bleu " << Couleur::RESET << std::endl;
    
    return 0;
}

// Exemple 5: Menu coloré
void afficherMenu() {
    std::cout << "\n";
    Couleur::texte(Couleur::CYAN_CLAIR + Couleur::GRAS, "===== MENU PRINCIPAL =====\n");
    std::cout << Couleur::VERT << "1. " << Couleur::RESET << "Ajouter un patient\n";
    std::cout << Couleur::VERT << "2. " << Couleur::RESET << "Consulter un dossier\n";
    std::cout << Couleur::VERT << "3. " << Couleur::RESET << "Statistiques\n";
    std::cout << Couleur::ROUGE << "0. " << Couleur::RESET << "Quitter\n";
    std::cout << Couleur::CYAN_CLAIR + Couleur::GRAS << "=========================\n" << Couleur::RESET;
}

// Exemple 6: Messages avec icônes
void afficherMessage(const std::string& type, const std::string& message) {
    if (type == "erreur") {
        std::cout << Couleur::ROUGE << "❌ ERREUR: " << Couleur::RESET << message << std::endl;
    } else if (type == "succes") {
        std::cout << Couleur::VERT << "✓ SUCCÈS: " << Couleur::RESET << message << std::endl;
    } else if (type == "info") {
        std::cout << Couleur::BLEU << "ℹ INFO: " << Couleur::RESET << message << std::endl;
    } else if (type == "attention") {
        std::cout << Couleur::JAUNE << "⚠ ATTENTION: " << Couleur::RESET << message << std::endl;
    }
}

// Exemple 7: Logo MEDIPASS coloré
void afficherLogo() {
    std::cout << Couleur::CYAN_CLAIR << "\n";
    std::cout << "  ███╗   ███╗███████╗██████╗ ██╗██████╗  █████╗ ███████╗███████╗\n";
    std::cout << "  ████╗ ████║██╔════╝██╔══██╗██║██╔══██╗██╔══██╗██╔════╝██╔════╝\n";
    std::cout << "  ██╔████╔██║█████╗  ██║  ██║██║██████╔╝███████║███████╗███████╗\n";
    std::cout << "  ██║╚██╔╝██║██╔══╝  ██║  ██║██║██╔═══╝ ██╔══██║╚════██║╚════██║\n";
    std::cout << "  ██║ ╚═╝ ██║███████╗██████╔╝██║██║     ██║  ██║███████║███████║\n";
    std::cout << "  ╚═╝     ╚═╝╚══════╝╚═════╝ ╚═╝╚═╝     ╚═╝  ╚═╝╚══════╝╚══════╝\n";
    std::cout << Couleur::RESET;
    std::cout << Couleur::OR << "\n        Système de Gestion Médicale - Version 1.0\n" << Couleur::RESET;
    std::cout << Couleur::ARGENT << "        ========================================\n\n" << Couleur::RESET;
}

// Exemple 8: Tableau de toutes les couleurs disponibles
void afficherPalette() {
    std::cout << "\n===== PALETTE DE COULEURS =====\n\n";
    
    std::cout << "COULEURS DE BASE:\n";
    Couleur::texte(Couleur::ROUGE, "■ ROUGE  ");
    Couleur::texte(Couleur::VERT, "■ VERT  ");
    Couleur::texte(Couleur::JAUNE, "■ JAUNE  ");
    Couleur::texte(Couleur::BLEU, "■ BLEU  ");
    Couleur::texte(Couleur::MAGENTA, "■ MAGENTA  ");
    Couleur::texte(Couleur::CYAN, "■ CYAN\n\n");
    
    std::cout << "COULEURS CLAIRES:\n";
    Couleur::texte(Couleur::ROUGE_CLAIR, "■ ROUGE CLAIR  ");
    Couleur::texte(Couleur::VERT_CLAIR, "■ VERT CLAIR  ");
    Couleur::texte(Couleur::JAUNE_CLAIR, "■ JAUNE CLAIR  ");
    Couleur::texte(Couleur::BLEU_CLAIR, "■ BLEU CLAIR\n\n");
    
    std::cout << "COULEURS SPÉCIALES:\n";
    Couleur::texte(Couleur::ORANGE, "■ ORANGE  ");
    Couleur::texte(Couleur::ROSE, "■ ROSE  ");
    Couleur::texte(Couleur::VIOLET, "■ VIOLET  ");
    Couleur::texte(Couleur::TURQUOISE, "■ TURQUOISE  ");
    Couleur::texte(Couleur::OR, "■ OR  ");
    Couleur::texte(Couleur::ARGENT, "■ ARGENT\n\n");
}
*/