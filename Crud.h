#pragma once
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include "nlohmann/json.hpp"

typedef nlohmann::ordered_json Json;

inline std::string lireLigne(const std::string& question) {
    std::cout << question;
    std::string s;
    while (std::getline(std::cin, s) && s.empty()) {}
    return s;
}

// Redemande tant que la saisie n'est pas un entier positif (-1 si fin de saisie)
inline int lireNombre(const std::string& question) {
    while (std::cin) {
        const std::string s = lireLigne(question);
        if (!s.empty() && s.size() < 10 && s.find_first_not_of("0123456789") == std::string::npos)
            return std::atoi(s.c_str());
        std::cout << "Entrez un nombre positif.\n";
    }
    return -1;
}

// Position de l'element dont le champ vaut id, ou -1
inline int chercher(const Json& tableau, const char* cle, int id) {
    for (std::size_t i = 0; i < tableau.size(); ++i)
        if (tableau[i].value(cle, -1) == id) return static_cast<int>(i);
    return -1;
}

// Fichier temporaire -> verification -> ancienne version gardee en .bak
inline bool sauvegarder(const Json& doc, const std::string& fichier) {
    const std::string tmp = fichier + ".tmp", bak = fichier + ".bak";
    {
        std::ofstream sortie(tmp.c_str());
        sortie << doc.dump(2) << '\n';
        sortie.close();
        if (!sortie) return false;
    }
    std::ifstream verif(tmp.c_str());
    if (!Json::accept(verif)) return false;
    verif.close();
    std::remove(bak.c_str());
    if (std::rename(fichier.c_str(), bak.c_str()) != 0) return false;
    if (std::rename(tmp.c_str(), fichier.c_str()) != 0) {
        std::rename(bak.c_str(), fichier.c_str()); // on remet l'ancien
        return false;
    }
    return true;
}

inline bool confirmer() { return lireLigne("Confirmer la suppression (o/n) : ") == "o"; }

inline void menuCrud(const std::string& fichier) {
    try {
        std::ifstream entree(fichier.c_str());
        if (!entree) { std::cout << "Fichier introuvable.\n"; return; }
        Json doc = Json::parse(entree);
        entree.close();
        Json& mangas = doc.at("data");

        std::cout << "1:Ajouter manga  2:Modifier manga  3:Supprimer manga\n"
                  << "4:Ajouter perso  5:Modifier perso  6:Supprimer perso  0:Retour\n";
        const int choix = lireNombre("Choix : ");
        if (choix < 1 || choix > 6) return;

        const int id = lireNombre("ID du manga : ");
        const int pos = chercher(mangas, "mal_id", id);
        if (choix == 1) {
            if (pos != -1) { std::cout << "Cet ID existe deja.\n"; return; }
            Json m;
            m["mal_id"] = id;
            m["title"] = lireLigne("Titre : ");
            m["chapters"] = nullptr;
            m["score"] = 0.0;
            m["characters"] = Json::array();
            mangas.push_back(m);
        } else {
            if (pos == -1) { std::cout << "Manga introuvable.\n"; return; }
            Json& manga = mangas[pos];
            if (choix == 2) {
                manga["title"] = lireLigne("Nouveau titre : ");
                manga["chapters"] = lireNombre("Chapitres : ");
            } else if (choix == 3) {
                if (!confirmer()) return;
                mangas.erase(static_cast<std::size_t>(pos));
            } else {
                if (!manga.contains("characters")) manga["characters"] = Json::array();
                Json& persos = manga["characters"];
                const int idP = lireNombre("ID du personnage : ");
                const int posP = chercher(persos, "id", idP);
                if (choix == 4) {
                    // L'ID d'un personnage doit etre unique dans toute la bibliotheque
                    for (const auto& autre : mangas)
                        if (autre.contains("characters") && chercher(autre["characters"], "id", idP) != -1) {
                            std::cout << "Cet ID existe deja.\n";
                            return;
                        }
                    Json p;
                    p["id"] = idP;
                    p["name"] = lireLigne("Nom : ");
                    p["role"] = lireLigne("Role : ");
                    persos.push_back(p);
                } else if (posP == -1) {
                    std::cout << "Personnage introuvable.\n";
                    return;
                } else if (choix == 5) {
                    persos[posP]["name"] = lireLigne("Nouveau nom : ");
                    persos[posP]["role"] = lireLigne("Nouveau role : ");
                } else {
                    if (!confirmer()) return;
                    persos.erase(static_cast<std::size_t>(posP));
                }
            }
        }
        std::cout << (sauvegarder(doc, fichier) ? "Sauvegarde reussie.\n" : "Echec de la sauvegarde.\n");
    } catch (const std::exception& e) {
        std::cout << "Erreur : " << e.what() << '\n';
    }
}