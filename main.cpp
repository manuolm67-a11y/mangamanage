

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <exception>
#include "nlohmann/json.hpp"

using namespace std;
using json = nlohmann::json;

struct Manga {
    int id;
    string titre;
    int chapitres;
    double score;
};

int main() {

    vector<Manga> liste;

    // Ouverture du fichier JSON
    ifstream fichier("mangas.json");

    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir mangas.json"
             << endl;
        return 1;
    }

    // Lecture complète du fichier avec parse()
    json document = json::parse(fichier);

    fichier.close();

    // Lecture des mangas
    for (const auto& obj : document["data"]) {

        try {
            Manga m;

            m.id = obj.at("mal_id").get<int>();
            m.titre = obj.at("title").get<string>();

            if (obj.at("chapters").is_null()) {
                m.chapitres = -1;
            }
            else {
                m.chapitres = obj.at("chapters").get<int>();
            }

            m.score = obj.at("score").get<double>();

            liste.push_back(m);
        }
        catch (const exception& e) {
            cerr << "Erreur de lecture d'un manga : "
                 << e.what() << endl;
        }
    }

    // Trier par ID
    for (int i = 0; i < liste.size(); i++) {
        for (int j = i + 1; j < liste.size(); j++) {
            if (liste[i].id > liste[j].id) {
                swap(liste[i], liste[j]);
            }
        }
    }

    // Affichage du tableau
    cout << left
         << setw(8) << "ID"
         << setw(38) << "Titre"
         << setw(10) << "Chap."
         << "Score\n";

    cout << string(66, '-') << "\n";

    for (const auto& m : liste) {

        string titreAffiche = (m.titre.size() > 35)
                              ? m.titre.substr(0, 32) + "..."
                              : m.titre;

        cout << left
             << setw(8) << m.id
             << setw(38) << titreAffiche
             << setw(10) << (m.chapitres < 0
                             ? string("?")
                             : to_string(m.chapitres))
             << fixed << setprecision(2)
             << m.score << "\n";
    }

    cout << "\nTotal charge : "
         << liste.size()
         << " mangas.\n";

    return 0;
}
