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
#include "Media.h"
#include "nlohmann/json.hpp"







string en_minuscul(string texte) {

    for (int i = 0; i < texte.length(); i++) {

        texte[i] = tolower(static_cast<unsigned char>(texte[i]));

    }

    return texte;
}



int lireId(const std::string& question);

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

                // Creation du manga avec les anciennes informations
                Manga m(id, titre, chapitres, score);

                // Ces informations supplementaires n'ont pas de methode de modification

                // Recuperation du titre original
                if (obj.contains("title_original") && obj["title_original"].is_string()) {
                    m.setTitreOriginal(obj["title_original"].get<string>());
                }

                // Recuperation des titres alternatifs
                if (obj.contains("title_alternatives") && obj["title_alternatives"].is_array()) {
                    m.setTitresAlternatifs(obj["title_alternatives"].get<vector<string>>());
                }

                // Recuperation du synopsis
                if (obj.contains("synopsis") && obj["synopsis"].is_string()) {
                    m.setSynopsis(obj["synopsis"].get<string>());
                }

                // Recuperation des genres
                if (obj.contains("genres") && obj["genres"].is_array()) {
                    m.setGenres(obj["genres"].get<vector<string>>());
                }

                // Recuperation de l'auteur
                if (obj.contains("author") && obj["author"].is_string()) {
                    m.setAuteur(obj["author"].get<string>());
                }

                // Recuperation de la date de publication
                if (obj.contains("date") && obj["date"].is_string()) {
                    m.setDatePublication(obj["date"].get<string>());
                }

                // Recuperation du statut
                if (obj.contains("status") && obj["status"].is_string()) {
                    m.setStatut(obj["status"].get<string>());
                }

                // Recuperation des medias
                if (obj.contains("media") && obj["media"].is_object()) {

                    Media media;

                    if (obj["media"].contains("cover") && obj["media"]["cover"].is_string()) {
                        media.cover = obj["media"]["cover"].get<string>();
                    }

                    if (obj["media"].contains("trailer") && obj["media"]["trailer"].is_string()) {
                        media.trailer = obj["media"]["trailer"].get<string>();
                    }

                    if (obj["media"].contains("audio") && obj["media"]["audio"].is_string()) {
                        media.audio = obj["media"]["audio"].get<string>();
                    }

                    m.setMedia(media);
                }

                // Recuperation des personnages
                if (obj.contains("characters") && obj["characters"].is_array()) {

                    vector<Personnage> personnages;

                    for (const auto& personnageJSON : obj["characters"]) {

                        Personnage p;

                        if (personnageJSON.contains("id") && personnageJSON["id"].is_number_integer()) {
                            p.id = personnageJSON["id"].get<int>();
                        }

                        if (personnageJSON.contains("name") && personnageJSON["name"].is_string()) {
                            p.nom = personnageJSON["name"].get<string>();
                        }

                        if (personnageJSON.contains("role") && personnageJSON["role"].is_string()) {
                            p.role = personnageJSON["role"].get<string>();
                        }

                        personnages.push_back(p);
                    }

                    m.setPersonnages(personnages);
                }

                
                // dans Manga. Elles ne peuvent donc pas etre affectees ici.
                

                // Ajout du manga dans la liste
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
    cout << "Nombre de mangas charges : " << liste.size() << endl;

    fichier.close();
}


void Bibliotheque::afficher_all_Mangas() {
   

    

    for (const auto& manga : liste) {

        cout << "\nIdentifiant : " << manga.getID() << endl;
        cout << "Titre : " << manga.getTitre() << endl;
        cout << "Chapitres : " << manga.getChapitres() << endl;
        cout << "Score : " << manga.getScore() << endl;
        cout << "Titre original : " << manga.getTitreOriginal() << endl;
        std::cout << "Synopsis : " << manga.getSynopsis() << std::endl;
        cout << "Auteur : " << manga.getAuteur() << endl;
        cout << "Statut : " << manga.getStatut() << endl;
        cout << "Date de publication : " << manga.getDatePublication() << endl;

        cout << "Genres : ";
        for (const auto& genre : manga.getGenres()) {
            cout << genre << " ";
        }
        cout << endl;

        cout << "Titres alternatifs : ";
        for (const auto& titre : manga.getTitresAlternatifs()) {
            cout << titre << " ";
        }
        cout << endl;

        Media media = manga.getMedia();
        cout << "Couverture : " << media.cover << endl;
        cout << "Trailer : " << media.trailer << endl;
        cout << "Audio : " << media.audio << endl;

        cout << "Personnages :" << endl;
        for (const auto& p : manga.getPersonnages()) {
            cout << "ID : " << p.id << endl;
            cout << "Nom : " << p.nom << endl;
            cout << "Role : " << p.role << endl;
        }

        cout << "-----------------------------------" << endl;

        
    }

    cout << "Nombre de mangas : " << liste.size() << endl;
}
std::string lireTitre(const std::string& question);
double lireScore(const std::string& question);

void Bibliotheque::ajouterManga() {


    int id= lireId("Entrez l'identifiant du manga : ");

    string titre= lireTitre("Entrez le titre du manga : ");
    int chapitres= lireId("Entrez le nombre de chapitres du manga : ");

    double score= lireScore("Entrez le score du manga : ");

    Manga m(id, titre, chapitres, score);
    liste.push_back(m);

    cout<< "Manga ajouté avec succès !" << endl;
    cout<< "Nombre des manga " << liste.size() << endl;

    
}

string en_minuscul(string texte);

void Bibliotheque::rechercher_par_titre(string title) {

    bool trouve = false;

    for (int 
        i = 0; i < liste.size(); i++) {
        if ( en_minuscul(liste[i].getTitre()).find(en_minuscul(title)) != string::npos) {
            trouve = true;

            cout << "Manga trouve !" << endl;
            cout << "Titre : " << liste[i].getTitre() << endl;
            cout << "Score : " << liste[i].getScore() << endl;
            cout << "Chapitres : " << liste[i].getChapitres() << endl;

        }
    }

    if (trouve == false) {
        cout << "Manga introuvable !" << endl;
    }
}
void Bibliotheque::rechercher_par_id(int id) {

    bool trouve = false;

    for (int i = 0; i < liste.size(); i++) {
        if (liste[i].getID() == id) {
            trouve = true;

            cout << "Manga trouve !" << endl;
            cout << "Titre : " << liste[i].getTitre() << endl;
            cout << "Score : " << liste[i].getScore() << endl;
            cout << "Chapitres : " << liste[i].getChapitres() << endl;
            cout << "ID : " << liste[i].getID() << endl;
        }
    }

    if (trouve == false) {
        cout << "Manga introuvable !" << endl;
    }
}

void Bibliotheque::trier_par_score() {

    vector<Manga> copie = liste;

    sort(copie.begin(), copie.end(),
    [](const Manga& a, const Manga& b) {
        return a.getScore() > b.getScore();
    });

    cout << "\n--- MANGAS TRIES PAR SCORE ---" << endl;

    for (int i = 0; i < copie.size(); i++) {
        cout << copie[i].getTitre() << " : "
             << copie[i].getScore() << endl;
    }
}
void Bibliotheque::trier_par_id() {

    vector<Manga> copie = liste;

    sort(copie.begin(), copie.end(),
    [](const Manga& a, const Manga& b) {
        return a.getID() > b.getID();
    });

    cout << "\n--- MANGAS TRIES PAR IDENTIFIANT ---" << endl;

    for (int i = 0; i < copie.size(); i++) {
        cout << "ID : " << copie[i].getID()
             << " | Titre : " << copie[i].getTitre() << endl;
    }
}

void Bibliotheque::trier_par_chapitres() {

    vector<Manga> copie = liste;

    sort(copie.begin(), copie.end(),
    [](const Manga& a, const Manga& b) {

        if (a.getChapitres() == -1) {
            return false;
        }

        if (b.getChapitres() == -1) {
            return true;
        }

        return a.getChapitres() > b.getChapitres();
    });

    cout << "\n--- MANGAS TRIES PAR CHAPITRES ---" << endl;

    for (int i = 0; i < copie.size(); i++) {

        cout << "Titre : " << copie[i].getTitre() << endl;

        if (copie[i].getChapitres() == -1) {
            cout << "Chapitres : Inconnu" << endl;
        }
        else {
            cout << "Chapitres : " << copie[i].getChapitres() << endl;
        }
    }
}
    
void Bibliotheque::trier_par_titre() {

    vector<Manga> copie = liste;

    sort(copie.begin(), copie.end(),
    [](const Manga& a, const Manga& b) {
        return a.getTitre()> b.getTitre();
    });

    cout << "\n--- MANGAS TRIES PAR TITRE ---" << endl;

    for (int i = 0; i < copie.size(); i++) {
        cout << copie[i].getTitre() << endl;
    }
}
void Bibliotheque::afficher_top5() {

    vector<Manga> copie = liste;

    // Trier du meilleur score au moins bon
    for (int i = 0; i < copie.size(); i++) {

        for (int j = i + 1; j < copie.size(); j++) {

            if (copie[i].getScore() < copie[j].getScore()) {

                swap(copie[i], copie[j]);

            }

        }

    }

    int limite = 5;

    if (copie.size() < 5) {
        limite = copie.size();
    }

    cout << "===== TOP 5 DES MANGAS =====" << endl;

    for (int i = 0; i < limite; i++) {

        cout << i + 1 << ". "
             << copie[i].getTitre()
             << " | Score : "
             << copie[i].getScore() << endl;

    }

}

void Bibliotheque::consulter_details(GestionAudio& audio) {

    int id = lireId("Entrez l'ID du manga : ");

    for (const auto& manga : liste) {
        if (manga.getID() != id) continue;

        cout << "\n===== DETAILS DU MANGA =====" << endl;
        cout << "ID : " << manga.getID() << endl;
        cout << "Titre : " << manga.getTitre() << endl;
        if (manga.getChapitres() == -1) cout << "Chapitres : Inconnu" << endl;
        else cout << "Chapitres : " << manga.getChapitres() << endl;
        cout << "Score : " << manga.getScore() << endl;
        cout << "Synopsis : " << manga.getSynopsis() << endl;

        // Chemin du JSON, sinon assets/audio/<id>.mp3
        string piste = manga.getMedia().audio;
        if (piste.empty()) piste = "assets/audio/" + to_string(id) + ".mp3";

        int choix;
        do {
            cout << "\n------ AUDIO ------" << endl;
            cout << "1:Lecture  2:Pause  3:Reprise  4:Arret" << endl;
            cout << "5:Volume de la piste  6:Activer  7:Desactiver  0:Retour" << endl;
            choix = lireId("Votre choix : ");
            switch (choix) {
                case 1: audio.lire(piste); break;
                case 2: audio.mettreEnPause(); break;
                case 3: audio.reprendre(); break;
                case 4: audio.arreter(); break;
                case 5: audio.reglerVolume(lireId("Volume (0 a 100) : ")); break;
                case 6: audio.activerAudio(true); break;
                case 7: audio.activerAudio(false); break;
                case 0: case -1: break;
                default: cout << "Choix invalide" << endl;
            }
        } while (choix > 0);
        return;
    }
    cout << "Manga introuvable !" << endl;
}


void Bibliotheque::modifierManga() {

    bool trouve = false;
    
    int id = lireId(" Entrez l'ID du manga : ");

    for (int i = 0; i < liste.size(); i++) {

        if (liste[i].getID() == id) {

            trouve = true;

            string titre= lireTitre("Entrez le nouveau titre du manga : ");
            int chapitres= lireId("Entrez le nouveau nombre de chapitres du manga : ");
            double score= lireScore("Entrez le nouveau score du manga : ");

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            liste[i].setTitre(titre);

            liste[i].setChapitres(chapitres);

            liste[i].setScore(score);

            cout << "Manga modifie avec succes !" << endl;

            break;
        }
    }

    if (trouve == false) {
        cout << "Manga introuvable !" << endl;
    }

}

void Bibliotheque::supprimerManga() {

   
    bool trouve = false;
    int id = lireId("Entrez l'ID du manga à supprimer : ") ;

    for (int i = 0; i < liste.size(); i++) {

        if (liste[i].getID() == id) {

            trouve = true;

            liste.erase(liste.begin() + i);

            cout << "Manga supprime avec succes !" << endl;

            break;
        }
    }

    if (trouve == false) {
        cout << "Manga introuvable !" << endl;
    }

}
void Bibliotheque::afficher_sans_score() {

    cout << "\n------ LISTE DES MANGAS SANS SCORES ------" << endl;

    for (int i = 0; i < liste.size(); i++) {

        cout << "ID : " << liste[i].getID() << endl;
        cout << "Titre : " << liste[i].getTitre() << endl;
        cout << "Chapitres : " << liste[i].getChapitres() << endl;

        cout << "-----------------------------" << endl;
    }
}


void Bibliotheque::filtrer_par_score(double scoreMin) {

    bool trouve = false;

    cout << "\n------ MANGAS AVEC UN SCORE MINIMAL DE "
         << scoreMin << " ------" << endl;

    for (int i = 0; i < liste.size(); i++) {

        if (liste[i].getScore() >= scoreMin) {

            cout << "Titre : " << liste[i].getTitre() << endl;
            cout << "Score : " << liste[i].getScore() << endl;
            cout << "------------------------" << endl;

            trouve = true;
        }
    }

    if (trouve == false) {
        cout << "Aucun manga ne correspond a ce score." << endl;
    }
}


void Bibliotheque::voir_couverture() {

    int id = lireId(" Entrez l'ID du manga : ");

    for (const auto& manga : getListe()) {
        if (manga.getID() != id) continue;

        std::string chemin = manga.getMedia().cover;
        std::ifstream image(chemin);
        if (!image) {
            std::cout << "Couverture indisponible.\n";
            return;
        }
        std::replace(chemin.begin(), chemin.end(), '/', '\\');
        const std::string commande = "start \"\" \"" + chemin + "\"";
        if (std::system(commande.c_str()) != 0)
            std::cout << "Impossible d'ouvrir l'image.\n";
        return;
    }
    std::cout << "Manga introuvable.\n";
}

void Bibliotheque::voir_bande_annonce() {
    int id;
    std::cout << "ID du manga : ";
    if (!(std::cin >> id)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return;
    }
    for (const auto& manga : getListe()) {
        if (manga.getID() == id) {
            std::string video = manga.getMedia().trailer;
            std::ifstream fichier(video);
            if (fichier) {
                // Video locale, ex : assets/videos/berserk.mp4
                std::replace(video.begin(), video.end(), '/', '\\');
                const std::string commande = "start \"\" \"" + video + "\"";
                if (std::system(commande.c_str()) != 0)
                    std::cout << "Impossible d'ouvrir la video.\n";
            } else {
                // Lien internet, ou recherche si absent
                ouvrirBandeAnnonce(manga.getTitre(), video);
            }
            return;
        }
    }
    std::cout << "Manga introuvable.\n";
}
const std::vector<Manga>& Bibliotheque::getListe() const {
    return liste;
}






























