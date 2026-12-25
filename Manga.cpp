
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