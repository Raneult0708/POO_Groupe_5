#include "../include/Couleur.h"


#ifdef _WIN32
    #include <windows.h>
#endif


// === Couleurs de base ===
const std::string Couleur::NOIR   = "\033[30m";
const std::string Couleur::ROUGE  = "\033[31m";
const std::string Couleur::VERT   = "\033[32m";
const std::string Couleur::JAUNE  = "\033[33m";
const std::string Couleur::BLEU   = "\033[34m";
const std::string Couleur::MAGENTA= "\033[35m";
const std::string Couleur::CYAN   = "\033[36m";
const std::string Couleur::BLANC  = "\033[37m";
const std::string Couleur::OR = "\033[38;5;220m";      // jaune doré
const std::string Couleur::ARGENT = "\033[38;5;250m";  // gris argent


// === Variantes claires ===
const std::string Couleur::ROUGE_CLAIR   = "\033[91m";
const std::string Couleur::VERT_CLAIR    = "\033[92m";
const std::string Couleur::JAUNE_CLAIR   = "\033[93m";
const std::string Couleur::BLEU_CLAIR    = "\033[94m";
const std::string Couleur::MAGENTA_CLAIR = "\033[95m";
const std::string Couleur::CYAN_CLAIR    = "\033[96m";
const std::string Couleur::BLANC_CLAIR   = "\033[97m";

// === Gris ===
const std::string Couleur::GRIS_FONCE = "\033[90m";
const std::string Couleur::GRIS_CLAIR = "\033[37;1m";

// === Styles ===
const std::string Couleur::GRAS       = "\033[1m";
const std::string Couleur::SOULIGNE   = "\033[4m";
const std::string Couleur::INVERSE    = "\033[7m";
const std::string Couleur::CLIGNOTANT = "\033[5m";

// === Fonds ===
const std::string Couleur::FOND_NOIR    = "\033[40m";
const std::string Couleur::FOND_ROUGE   = "\033[41m";
const std::string Couleur::FOND_VERT    = "\033[42m";
const std::string Couleur::FOND_JAUNE   = "\033[43m";
const std::string Couleur::FOND_BLEU    = "\033[44m";
const std::string Couleur::FOND_MAGENTA = "\033[45m";
const std::string Couleur::FOND_CYAN    = "\033[46m";
const std::string Couleur::FOND_BLANC   = "\033[47m";

const std::string Couleur::RESET = "\033[0m";

// ================= MÉTHODES =================

void Couleur::appliquer(const std::string& couleur) {
#ifdef _WIN32
    // Mappage ANSI -> couleurs Windows
    if (couleur == ROUGE || couleur == ROUGE_CLAIR)
        return setWindowsColor(FOREGROUND_RED | FOREGROUND_INTENSITY);

    if (couleur == VERT || couleur == VERT_CLAIR)
        return setWindowsColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    if (couleur == JAUNE || couleur == JAUNE_CLAIR)
        return setWindowsColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    if (couleur == BLEU || couleur == BLEU_CLAIR)
        return setWindowsColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);

    if (couleur == BLANC || couleur == BLANC_CLAIR)
        return setWindowsColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    if (couleur == GRIS_FONCE)
        return setWindowsColor(FOREGROUND_INTENSITY);

    if (couleur == RESET)
        return setWindowsColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    // Les autres séquences seront affichées telles quelles
    std::cout << couleur;
#else
    std::cout << couleur;
#endif
}
void Couleur::setWindowsColor(short color) {
    #ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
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
