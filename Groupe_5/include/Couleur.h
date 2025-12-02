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
        
        static void initConsole() {
            if (!consoleInitialized) {
                hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
                consoleInitialized = true;
            }
        }
    #endif

public:
    // ============== COULEURS DE BASE ==============
    static const std::string NOIR;
    static const std::string ROUGE;
    static const std::string VERT;
    static const std::string JAUNE;
    static const std::string BLEU;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string BLANC;
    
    // ============== COULEURS CLAIRES ==============
    static const std::string ROUGE_CLAIR;
    static const std::string VERT_CLAIR;
    static const std::string JAUNE_CLAIR;
    static const std::string BLEU_CLAIR;
    static const std::string MAGENTA_CLAIR;
    static const std::string CYAN_CLAIR;
    static const std::string BLANC_CLAIR;
    
    // ============== COULEURS FONCÉES ==============
    static const std::string GRIS_FONCE;
    static const std::string GRIS;
    static const std::string GRIS_CLAIR;
    
    // ============== COULEURS SPÉCIALES (RGB 256 couleurs) ==============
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
    
    // ============== STYLES DE TEXTE ==============
    static const std::string GRAS;
    static const std::string SOULIGNE;
    static const std::string INVERSE;
    static const std::string CLIGNOTANT;
    
    // ============== COULEURS DE FOND ==============
    static const std::string FOND_NOIR;
    static const std::string FOND_ROUGE;
    static const std::string FOND_VERT;
    static const std::string FOND_JAUNE;
    static const std::string FOND_BLEU;
    static const std::string FOND_MAGENTA;
    static const std::string FOND_CYAN;
    static const std::string FOND_BLANC;
    
    // ============== RÉINITIALISATION ==============
    static const std::string RESET;
    
    // ============== MÉTHODES UTILITAIRES ==============
    
    // Applique une couleur (cross-platform)
    static void appliquer(const std::string& couleur) {
        #ifdef _WIN32
            initConsole();
            // Conversion simplifiée pour Windows
            if (couleur == ROUGE || couleur == ROUGE_CLAIR) SetConsoleTextAttribute(hConsole, 12);
            else if (couleur == VERT || couleur == VERT_CLAIR) SetConsoleTextAttribute(hConsole, 10);
            else if (couleur == JAUNE || couleur == JAUNE_CLAIR) SetConsoleTextAttribute(hConsole, 14);
            else if (couleur == BLEU || couleur == BLEU_CLAIR) SetConsoleTextAttribute(hConsole, 11);
            else if (couleur == MAGENTA || couleur == MAGENTA_CLAIR) SetConsoleTextAttribute(hConsole, 13);
            else if (couleur == CYAN || couleur == CYAN_CLAIR) SetConsoleTextAttribute(hConsole, 11);
            else if (couleur == BLANC || couleur == BLANC_CLAIR) SetConsoleTextAttribute(hConsole, 15);
            else if (couleur == GRIS) SetConsoleTextAttribute(hConsole, 8);
            else if (couleur == RESET) SetConsoleTextAttribute(hConsole, 7);
            else std::cout << couleur; // Fallback sur ANSI
        #else
            std::cout << couleur;
        #endif
    }
    
    // Réinitialise la couleur
    static void reinitialiser() {
        appliquer(RESET);
    }
    
    // Affiche du texte coloré puis réinitialise
    static void texte(const std::string& couleur, const std::string& message) {
        appliquer(couleur);
        std::cout << message;
        reinitialiser();
    }
    
    // Crée une couleur RGB personnalisée (256 couleurs)
    static std::string rgb(int r, int g, int b) {
        return "\033[38;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
    }
    
    // Crée une couleur de fond RGB personnalisée
    static std::string rgbFond(int r, int g, int b) {
        return "\033[48;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
    }
};

// ============== INITIALISATION DES VARIABLES STATIQUES ==============
#ifdef _WIN32
    HANDLE Couleur::hConsole = nullptr;
    bool Couleur::consoleInitialized = false;
#endif

// Couleurs de base
const std::string Couleur::NOIR = "\033[30m";
const std::string Couleur::ROUGE = "\033[31m";
const std::string Couleur::VERT = "\033[32m";
const std::string Couleur::JAUNE = "\033[33m";
const std::string Couleur::BLEU = "\033[34m";
const std::string Couleur::MAGENTA = "\033[35m";
const std::string Couleur::CYAN = "\033[36m";
const std::string Couleur::BLANC = "\033[37m";

// Couleurs claires
const std::string Couleur::ROUGE_CLAIR = "\033[91m";
const std::string Couleur::VERT_CLAIR = "\033[92m";
const std::string Couleur::JAUNE_CLAIR = "\033[93m";
const std::string Couleur::BLEU_CLAIR = "\033[94m";
const std::string Couleur::MAGENTA_CLAIR = "\033[95m";
const std::string Couleur::CYAN_CLAIR = "\033[96m";
const std::string Couleur::BLANC_CLAIR = "\033[97m";

// Couleurs foncées/grises
const std::string Couleur::GRIS_FONCE = "\033[90m";
const std::string Couleur::GRIS = "\033[37m";
const std::string Couleur::GRIS_CLAIR = "\033[37;1m";

// Couleurs spéciales RGB (256 couleurs)
const std::string Couleur::ORANGE = "\033[38;5;208m";
const std::string Couleur::ROSE = "\033[38;5;205m";
const std::string Couleur::VIOLET = "\033[38;5;141m";
const std::string Couleur::INDIGO = "\033[38;5;54m";
const std::string Couleur::TURQUOISE = "\033[38;5;80m";
const std::string Couleur::VERT_LIME = "\033[38;5;118m";
const std::string Couleur::VERT_OLIVE = "\033[38;5;100m";
const std::string Couleur::MARRON = "\033[38;5;130m";
const std::string Couleur::BEIGE = "\033[38;5;223m";
const std::string Couleur::CORAIL = "\033[38;5;209m";
const std::string Couleur::SAUMON = "\033[38;5;210m";
const std::string Couleur::OR = "\033[38;5;220m";
const std::string Couleur::ARGENT = "\033[38;5;250m";
const std::string Couleur::LAVANDE = "\033[38;5;183m";
const std::string Couleur::PECHE = "\033[38;5;217m";

// Styles
const std::string Couleur::GRAS = "\033[1m";
const std::string Couleur::SOULIGNE = "\033[4m";
const std::string Couleur::INVERSE = "\033[7m";
const std::string Couleur::CLIGNOTANT = "\033[5m";

// Couleurs de fond
const std::string Couleur::FOND_NOIR = "\033[40m";
const std::string Couleur::FOND_ROUGE = "\033[41m";
const std::string Couleur::FOND_VERT = "\033[42m";
const std::string Couleur::FOND_JAUNE = "\033[43m";
const std::string Couleur::FOND_BLEU = "\033[44m";
const std::string Couleur::FOND_MAGENTA = "\033[45m";
const std::string Couleur::FOND_CYAN = "\033[46m";
const std::string Couleur::FOND_BLANC = "\033[47m";

// Réinitialisation
const std::string Couleur::RESET = "\033[0m";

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