#ifndef MANGA_H
#define MANGA_H
#include <iostream>
#include <string>
using namespace std;

class Manga {
    private:
        int id;
        string titre;
        int chapitres;
        double score;



    public:

        // Constructeur
        Manga(int i, string t, int c, double s);
    
        // getters 
        int getID() const;

        string getTitre() const;

        int getChapitres() const;

        double getScore() const;

        void setTitre(string t);

        void setChapitres(int c);
        
        void setScore(double s);

};

#endif