
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>

#include <algorithm>
#include <cctype>

using namespace std;

#include "Bibliotheque.h"
#include "Manga.h"
#include "nlohmann/json.hpp"






string en_minuscul(string texte) {

    for (int i = 0; i < texte.length(); i++) {

        texte[i] = tolower(static_cast<unsigned char>(texte[i]));

    }

    return texte;
}




void Bibliotheque::chargermanga() {

    std::ifstream fichier("mangas.json");

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir mangas.json"
                  << std::endl;
        return;
    }

    try {

        // Lecture du fichier avec parse()
        nlohmann::json document = nlohmann::json::parse(fichier);

        // Verifier si le tableau data est present
        if (!document.contains("data") || !document["data"].is_array()) {
            std::cerr << "Erreur : tableau data introuvable."
                      << std::endl;
            return;
        }

        // Lecture des mangas
        for (const auto& obj : document["data"]) {

            try {

                int id = obj.at("mal_id").get<int>();

                std::string titre = obj.at("title").get<std::string>();

                int chapitres;

                if (obj.at("chapters").is_null()) {
                    chapitres = -1;
                }
                else {
                    chapitres = obj.at("chapters").get<int>();
                }

                double score = obj.at("score").get<double>();

                Manga m(id, titre, chapitres, score);
                liste.push_back(m);

                

            }
            catch (const std::exception& e) {

                std::cerr << "Erreur de lecture d'un manga : "
                          << e.what() << std::endl;
            }
        }

    }
    catch (const std::exception& e) {

        std::cerr << "Erreur lors de la lecture du JSON : "
                  << e.what() << std::endl;
    }

    fichier.close();
}

void Bibliotheque::afficher_all_Mangas() {
    for (const auto& manga : liste) {
        cout << "Identifiant : " << manga.getID() << endl;
        cout << "Titre : " << manga.getTitre() << endl;
        cout << "Chapitres : " << manga.getChapitres() << endl;
        cout << "Score : " << manga.getScore() << endl;
        cout << "-------------------------" << endl;
    }
}

void Bibliotheque::ajouterManga() {
    int id;
    string titre;
    int chapitres;
    double score;

    cout << "Entrez l'ID du manga : ";
    cin >> id;
    cin.ignore(); // Ignore le caractère du retour a la ligne

    cout << "Entrez le titre du manga : ";
    getline(cin, titre);

    cout << "Entrez le nombre de chapitres (ou -1 si inconnu) : ";
    cin >> chapitres;

    cout << "Entrez le score du manga : ";
    cin >> score;

    Manga m(id, titre, chapitres, score);
    liste.push_back(m);

    cout<< "Manga ajouté avec succès !" << endl;
    cout<< "Nombre des manga " << liste.size() << endl;

    
}

void Bibliotheque::rechercher_par_titre(string title) {

    bool trouve = false;

    for (int i = 0; i < liste.size(); i++) {
        if (en_minuscul(liste[i].getTitre()) == en_minuscul(title)) {
            trouve = true;

            cout << "Manga trouve !" << endl;
            cout << "Titre : " << liste[i].getTitre() << endl;
            cout << "Score : " << liste[i].getScore() << endl;
        }
    }

    if (trouve == false) {
        cout << "Manga introuvable !" << endl;
    }
}


void Bibliotheque::trier_par_score() {

    for (int i = 0; i < liste.size(); i++) {

        for (int j = i + 1; j < liste.size(); j++) {

            if (liste[i].getScore() > liste[j].getScore()) {
                swap(liste[i], liste[j]);
            }
        }
    }
}
    
    



