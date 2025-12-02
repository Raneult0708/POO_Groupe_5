// Fichier: src/Couleur.cpp
#include "../include/Couleur.h"

// ============== DÉFINITIONS DES VARIABLES STATIQUES ==============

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

// Couleurs spéciales RGB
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


// ============== IMPLÉMENTATION DES MÉTHODES ==============

#ifdef _WIN32
void Couleur::initConsole() {
    if (!consoleInitialized) {
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        consoleInitialized = true;
    }
}
#endif

void Couleur::appliquer(const std::string& couleur) {
    #ifdef _WIN32
        initConsole();
        if (couleur == ROUGE || couleur == ROUGE_CLAIR) 
            SetConsoleTextAttribute(hConsole, 12);
        else if (couleur == VERT || couleur == VERT_CLAIR) 
            SetConsoleTextAttribute(hConsole, 10);
        else if (couleur == JAUNE || couleur == JAUNE_CLAIR) 
            SetConsoleTextAttribute(hConsole, 14);
        else if (couleur == BLEU || couleur == BLEU_CLAIR) 
            SetConsoleTextAttribute(hConsole, 11);
        else if (couleur == MAGENTA || couleur == MAGENTA_CLAIR) 
            SetConsoleTextAttribute(hConsole, 13);
        else if (couleur == CYAN || couleur == CYAN_CLAIR) 
            SetConsoleTextAttribute(hConsole, 11);
        else if (couleur == BLANC || couleur == BLANC_CLAIR) 
            SetConsoleTextAttribute(hConsole, 15);
        else if (couleur == GRIS) 
            SetConsoleTextAttribute(hConsole, 8);
        else if (couleur == RESET) 
            SetConsoleTextAttribute(hConsole, 7);
        else 
            std::cout << couleur;
    #else
        std::cout << couleur;
    #endif
}

void Couleur::reinitialiser() {
    appliquer(RESET);
}

void Couleur::texte(const std::string& couleur, const std::string& message) {
    appliquer(couleur);
    std::cout << message;
    reinitialiser();
}

std::string Couleur::rgb(int r, int g, int b) {
    return "\033[38;2;" + std::to_string(r) + ";" + 
           std::to_string(g) + ";" + std::to_string(b) + "m";
}

std::string Couleur::rgbFond(int r, int g, int b) {
    return "\033[48;2;" + std::to_string(r) + ";" + 
           std::to_string(g) + ";" + std::to_string(b) + "m";
}