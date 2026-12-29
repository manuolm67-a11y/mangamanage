#include "Personnage.h"
#include <iostream>

using std::cout;
using std::string;

// Champ absent, null ou de mauvais type : valeur vide
static std::optional<int> lireEntier(const nlohmann::json& j, const char* cle) {
    if (j.contains(cle) && j.at(cle).is_number_integer()) return j.at(cle).get<int>();
    return std::nullopt;
}

static string lireTexte(const nlohmann::json& j, const char* cle) {
    if (j.contains(cle) && j.at(cle).is_string()) return j.at(cle).get<string>();
    return "";
}

static string ouInconnu(const string& s) { return s.empty() ? "inconnu" : s; }

Personnage Personnage::depuisJson(const nlohmann::json& j) {
    Personnage p;
    p.id = lireEntier(j, "id").value_or(0);
    p.nom = lireTexte(j, "name");
    p.role = lireTexte(j, "role");
    p.age = lireEntier(j, "age");
    p.taille = lireEntier(j, "height_cm");
    p.description = lireTexte(j, "description");
    p.image = lireTexte(j, "image");
    if (j.contains("abilities") && j.at("abilities").is_array())
        for (const auto& c : j.at("abilities"))
            if (c.is_string()) p.capacites.push_back(c.get<string>());
    return p;
}

void Personnage::afficherFiche() const {
    cout << "\n===== FICHE DU PERSONNAGE =====\n"
         << "ID          : " << id << '\n'
         << "Nom         : " << ouInconnu(nom) << '\n'
         << "Age         : " << (age ? std::to_string(*age) : "inconnu") << '\n'
         << "Taille      : " << (taille ? std::to_string(*taille) + " cm" : "inconnue") << '\n'
         << "Role        : " << ouInconnu(role) << '\n'
         << "Description : " << ouInconnu(description) << '\n'
         << "Capacites   : ";
    if (capacites.empty()) cout << "inconnues";
    for (std::size_t i = 0; i < capacites.size(); ++i)
        cout << (i ? ", " : "") << capacites[i];
    cout << "\nImage       : " << ouInconnu(image) << '\n';
}