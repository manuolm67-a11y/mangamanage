
#pragma once
#include <iostream>
#include <string>
 
// Efface l'affichage seulement : les donnees restent en memoire
inline void effacerEcran() {
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
}
 
// horizontal = true : options cote a cote ; false : une option par ligne
inline void afficherMenu(bool horizontal) {
   const char* options[] = {
    "1:Afficher", "2:Rechercher", "3:Top 5", "4:Trier", "5:Details",
    "6:Modifier", "7:Parametres", "8:Filtrer", "9:Personnages",
    "10:Couverture", "11:Bande-annonce", "0:Quitter"
};
    const std::size_t largeur = 60;
    const std::string trait(largeur, '-');
 
    std::cout << trait << "\n MANGA MANAGER\n" << trait << '\n';
    std::size_t colonne = 0;
    for (const std::string option : options) {
        if (!horizontal) {
            std::cout << "  " << option << '\n';
            continue;
        }
        // Passe a la ligne avant de depasser la largeur
        if (colonne + option.size() + 3 > largeur) {
            std::cout << '\n';
            colonne = 0;
        }
        std::cout << option << " | ";
        colonne += option.size() + 3;
    }
    if (horizontal) std::cout << '\n';
    std::cout << trait << '\n';
}
 
// Laisse le temps de lire le resultat avant d'effacer
inline void pause() {
    char m;
    std::cout << "\nTapez m puis Entree pour continuer : ";
    std::cin >> m;
}