
#ifndef MANGA_H
#define MANGA_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Structure pour les medias
struct Media {
    string cover;
    string trailer;
    string audio;
};

// Structure pour les personnages
struct Personnage {
    int id;
    string nom;
    string role;
};

class Manga {
private:
    // Anciennes informations
    int id;
    string titre;
    int chapitres;
    double score;

    // Nouvelles informations
    string titreOriginal;
    vector<string> titresAlternatifs;
    string synopsis;
    vector<string> genres;
    string auteur;
    string datePublication;
    string statut;

    Media media;
    vector<Personnage> personnages;

public:
    // Constructeur
    Manga(int i, string t, int c, double s);

    // Getters existants
    int getID() const;
    string getTitre() const;

    int getChapitres() const;

    double getScore() const;

    // Setters existants
    void setTitre(string t);

    void setChapitres(int c);

    void setScore(double s);

    string getTitreOriginal() const;

    vector<string> getTitresAlternatifs() const;

    string getSynopsis() const;

    vector<string> getGenres() const;

    string getAuteur() const;

    string getDatePublication() const;

    string getStatut() const;
    
    Media getMedia() const;

    vector<Personnage> getPersonnages() const;
    // Nouveaux setters
    void setTitreOriginal(string t);
    void setTitresAlternatifs(vector<string> t);
    void setSynopsis(string s);
    void setGenres(vector<string> g);
    void setAuteur(string a);
    void setDatePublication(string d);
    void setStatut(string s);
    void setMedia(Media m);
    void setPersonnages(vector<Personnage> p);
        };

#endif
