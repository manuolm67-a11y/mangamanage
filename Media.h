#pragma once
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>

// N'accepte qu'un lien https sans caractere dangereux pour la commande
inline bool lienSur(const std::string& lien) {
    if (lien.compare(0, 8, "https://") != 0) return false;
    return lien.find_first_of("\"'<>|^% ") == std::string::npos;
}

// Recherche YouTube : on ne garde que les lettres et les chiffres du titre
inline std::string lienRecherche(const std::string& titre) {
    std::string mots;
    for (unsigned char c : titre) mots += std::isalnum(c) ? static_cast<char>(c) : '+';
    return "https://www.youtube.com/results?search_query=" + mots + "+trailer";
}

// Utilise le lien du JSON s'il existe, sinon cherche sur YouTube (Windows)
inline void ouvrirBandeAnnonce(const std::string& titre, const std::string& trailer) {
    const std::string url = lienSur(trailer) ? trailer : lienRecherche(titre);
    std::cout << "Ouverture de : " << url << '\n';
    const std::string commande = "start \"\" \"" + url + "\"";
    if (std::system(commande.c_str()) != 0)
        std::cout << "Impossible d'ouvrir le navigateur.\n";
}