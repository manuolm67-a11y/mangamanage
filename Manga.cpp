
#include "Manga.h"

// Constructeur
Manga::Manga(int i, string t, int c, double s)
    : id(i), titre(t), chapitres(c), score(s) {
}


int Manga::getID() const { // retourne  l'id
    return id;
}


string Manga::getTitre() const {  // retourne  le titre 
    return titre;
}


int Manga::getChapitres() const {  // retourne  les chapitres 
    return chapitres;
}


double Manga::getScore() const {  // retourne  le score
    return score;
}
void Manga::setTitre(string t) {
    titre = t;
}

void Manga::setChapitres(int c) {
    chapitres = c;
}

void Manga::setScore(double s) {
    score = s;
}
// Nouveaux getters

string Manga::getTitreOriginal() const {
    return titreOriginal;
}

vector<string> Manga::getTitresAlternatifs() const {
    return titresAlternatifs;
}

string Manga::getSynopsis() const {
    return synopsis;
}

vector<string> Manga::getGenres() const {
    return genres;
}

string Manga::getAuteur() const {
    return auteur;
}

string Manga::getDatePublication() const {
    return datePublication;
}

string Manga::getStatut() const {
    return statut;
}

Media Manga::getMedia() const {
    return media;
}

vector<Personnage> Manga::getPersonnages() const {
    return personnages;
}
void Manga::setTitreOriginal(string t) {
    titreOriginal = t;
}

void Manga::setTitresAlternatifs(vector<string> t) {
    titresAlternatifs = t;
}

void Manga::setSynopsis(string s) {
    synopsis = s;
}

void Manga::setGenres(vector<string> g) {
    genres = g;
}

void Manga::setAuteur(string a) {
    auteur = a;
}

void Manga::setDatePublication(string d) {
    datePublication = d;
}

void Manga::setStatut(string s) {
    statut = s;
}

void Manga::setMedia(Media m) {
    media = m;
}

void Manga::setPersonnages(vector<Personnage> p) {
    personnages = p;
}