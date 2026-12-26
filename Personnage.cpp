
#include <iostream>
#include <iomanip>
#include <string>



using namespace std;

#include "Personnage.h"

#include "nlohmann/json.hpp"






void menuPersonnage(const nlohmann::json& data) {
    int idManga;
    std::cout << "ID du manga : ";
    if (!(std::cin >> idManga)) { std::cin.clear(); std::cin.ignore(10000, '\n'); return; }

    for (const auto& manga : data) {
        if (manga.value("mal_id", 0) != idManga) continue;
        if (!manga.contains("characters") || manga.at("characters").empty()) {
            std::cout << "Aucun personnage.\n";
            return;
        }
        for (const auto& c : manga.at("characters")) {
            if (c.contains("character") && c.at("character").is_object()) {
                const auto& character = c.at("character");
                std::cout << "Nom : " << character.value("name", "Inconnu") << '\n';
                std::cout << "Role : " << c.value("role", "Inconnu") << '\n';
            } else {
                std::cout << "Nom : " << c.value("name", c.value("nom", "Inconnu")) << '\n';
                std::cout << "Role : " << c.value("role", "Inconnu") << '\n';
            }
        }
        return;
    }
    std::cout << "Manga introuvable.\n";
}