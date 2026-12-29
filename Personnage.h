#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include <optional>
#include <string>
#include <vector>
#include "nlohmann/json.hpp"

class Personnage {
public:
    int id = 0;
    std::string nom;
    std::string role;
    std::optional<int> age;       // vide = inconnu
    std::optional<int> taille;    // en cm, vide = inconnue
    std::string description;
    std::vector<std::string> capacites;
    std::string image;

    static Personnage depuisJson(const nlohmann::json& j);
    void afficherFiche() const;
};

#endif